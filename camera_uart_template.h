#ifndef CAMERA_UART_TEMPLATE_H_
#define CAMERA_UART_TEMPLATE_H_

#include <stdint.h>
#include <stdbool.h>

#define CAMERA_FRAME_HEADER0  0x2C
#define CAMERA_FRAME_HEADER1  0x12
#define CAMERA_FRAME_FOOTER   0x5B
#define CAMERA_FRAME_MAX_LEN  25

typedef struct
{
    int16_t x;
    int16_t y;
    int16_t radius[6];
    int16_t target_x;
    int16_t target_y;
    uint8_t raw[CAMERA_FRAME_MAX_LEN];
    uint8_t length;
    uint8_t state;
} CameraFrameBuffer;

void CameraRx_Init(CameraFrameBuffer* frame);
bool CameraRx_PushByte(CameraFrameBuffer* frame, uint8_t byte);
void CameraRx_HandleInterrupt(CameraFrameBuffer* frame, uint8_t byte);

/* Example usage:
 * static CameraFrameBuffer g_camera_frame;
 * void camera_init(void)
 * {
 *     CameraRx_Init(&g_camera_frame);
 *     HAL_UART_Receive_IT(&huart1, &g_rx_byte, 1);
 * }
 * void HAL_UART_RxCpltCallback(UART_HandleTypeDef* huart)
 * {
 *     if (huart->Instance == USART1) {
 *         CameraRx_HandleInterrupt(&g_camera_frame, g_rx_byte);
 *         HAL_UART_Receive_IT(&huart1, &g_rx_byte, 1);
 *     }
 * }
 */

#endif /* CAMERA_UART_TEMPLATE_H_ */
