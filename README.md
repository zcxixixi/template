# 模板文件说明

## 整体概述

该模板收录了巡线、摄像头串口、VOFA 调试以及通用 PID 四个核心模块，方便直接组合到项目中。基本包含了你们做项目的比较困难复杂的代码,不过你得先看懂在调用.看懂其实还是需要下点功夫的.这是我们组之前使用的比较完善的代码,我认为是做你们现在的项目的最优解了.

所有控制环统一基于 `PID_LocTypeDef` 与 `PID_location()`，再按“灰度 → 速度 → 转向”串级堆叠，便于维护和调参。

## pid.c / pid.h

- 提供位置式、增量式 PID 实现，以及 Turn/Velocity 等串级外环的公共结构体。
- `Velocity()`、`Turn()` 现已完全复用 `PID_location()`，左右轮、转向各有独立 `PID_LocTypeDef`，支持随时热调 `Velocity_K*`/`Turn_K*`。
- 对外导出 `speedLPID/speedRPID` 结构体，便于灰度、任务逻辑直接调用速度环并保持状态一致。

## gray_control.c / gray_control.h

- 负责 8 路灰度巡线：`GraySensorPid()` 将传感器位图解码为偏差并驱动公共 PID，`grayControl()` 将结果送入左右速度环。
- 通过 `g_gray_pid_k{p,i,d}` 可热调灰度环增益；示例注释中给出了典型调用方式。

## camera_uart_template.c / camera_uart_template.h

- 封装摄像头串口帧接收状态机，兼容 OpenMV 的帧头 0x2C/0x12 与帧尾 0x5B。
- `CameraRx_Init()`、`CameraRx_PushByte()`、`CameraRx_HandleInterrupt()` 三个接口即可完成中断接收与字段解析，README 中保留 HAL 回调示例。

## vofa.c / vofa.h

- 提供 VOFA+ 浮点发送与串口调参解析，已移除项目私有的外部变量依赖。
- `vodka_JustFloat_send()` 负责上行波形，`Vofa_Receive()` 解析下行命令，可直接在 `HAL_UART_RxCpltCallback` 中调用。

## 使用建议

- 新项目直接复制整个文件夹，按需裁剪模块；调试时优先修改头文件暴露的全局增益变量，保持 PID 状态结构不变。
- 若要扩展更多串级环，建议继续沿用 `PID_LocTypeDef` + `PID_location()` 的模式，避免散落的手写 PID 逻辑。
