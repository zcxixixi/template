#ifndef GRAY_CONTROL_H_
#define GRAY_CONTROL_H_

#include <stdint.h>

extern int g_gray_pid_kp;
extern int g_gray_pid_ki;
extern int g_gray_pid_kd;

/**
 * @brief Compute the steering correction from the 8-channel gray sensor bitmask.
 * @param digital 8-bit gray sensor sampling result, active-low.
 * @return PID correction value limited to the configured output range.
 */
int GraySensorPid(uint8_t digital);

/**
 * @brief Cascade gray sensor correction into the wheel velocity loop.
 * @param baseSpeed Desired forward speed.
 * @param digital   8-bit gray sensor sampling result, active-low.
 * @param encoderLeft  Left encoder feedback value.
 * @param encoderRight Right encoder feedback value.
 * @param motorL Pointer to left motor PWM output.
 * @param motorR Pointer to right motor PWM output.
 * @note Call as `grayControl(base_speed, gray_bits, enc_left, enc_right, &motorL, &motorR);`.
 */
void grayControl(float baseSpeed,
                 uint8_t digital,
                 float encoderLeft,
                 float encoderRight,
                 int* motorL,
                 int* motorR);

#endif /* GRAY_CONTROL_H_ */
