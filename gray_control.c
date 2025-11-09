#include <stddef.h>
#include <stdint.h>

#define GRAY_CONTROL_C_

#include "gray_control.h"
#include "pid.h"

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))
#define GRAY_OUTPUT_LIMIT 150
#define GRAY_INTEGRAL_LIMIT 200

int g_gray_pid_kp = 15;
int g_gray_pid_ki = 0;
int g_gray_pid_kd = 0;

static PID_LocTypeDef g_gray_pid = {0};

static int clamp_int(int value, int min, int max)
{
    if (value < min) {
        return min;
    }
    if (value > max) {
        return max;
    }
    return value;
}

static int8_t decode_gray_error(uint8_t active_mask, int fallback_error)
{
    static const int8_t sensor_weights[8] = {-9, -7, -4, -1, 1, 4, 7, 9};

    if (active_mask == 0u) {
        return (int8_t)fallback_error;
    }

    if ((active_mask & 0x18u) == 0x18u) {
        return 0;
    }

    int sum = 0;
    int count = 0;
    for (uint8_t i = 0; i < ARRAY_SIZE(sensor_weights); ++i) {
        if (active_mask & (1u << i)) {
            sum += sensor_weights[i];
            ++count;
        }
    }

    return count ? (int8_t)(sum / count) : (int8_t)fallback_error;
}

static void gray_pid_sync_gains(void)
{
    g_gray_pid.kp = (float)g_gray_pid_kp;
    g_gray_pid.ki = (float)g_gray_pid_ki;
    g_gray_pid.kd = (float)g_gray_pid_kd;
}

static void gray_pid_reset_state(void)
{
    g_gray_pid.location_sum = 0.0f;
    g_gray_pid.ek = 0.0f;
    g_gray_pid.ek1 = 0.0f;
    g_gray_pid.ek2 = 0.0f;
    g_gray_pid.out = 0.0f;
}

/**
 * @brief Gray sensor PID that converts an 8-bit mask into a steering correction.
 */
int GraySensorPid(uint8_t digital)
{
    static int last_error = 0;

    const uint8_t active_mask = (uint8_t)(~digital);
    const int error = decode_gray_error(active_mask, last_error);
    const int center_aligned = ((active_mask & 0x18u) == 0x18u);

    if (center_aligned && error == 0) {
        gray_pid_reset_state();
    }

    gray_pid_sync_gains();
    const float pid_output = PID_location(0.0f, (float)(-error), &g_gray_pid);

    if (g_gray_pid.location_sum > (float)GRAY_INTEGRAL_LIMIT) {
        g_gray_pid.location_sum = (float)GRAY_INTEGRAL_LIMIT;
    } else if (g_gray_pid.location_sum < (float)(-GRAY_INTEGRAL_LIMIT)) {
        g_gray_pid.location_sum = (float)(-GRAY_INTEGRAL_LIMIT);
    }

    int output = clamp_int((int)pid_output, -GRAY_OUTPUT_LIMIT, GRAY_OUTPUT_LIMIT);

    last_error = error;
    return output;
}

void grayControl(float baseSpeed,
                 uint8_t digital,
                 float encoderLeft,
                 float encoderRight,
                 int* motorL,
                 int* motorR)
{
    if (motorL == NULL || motorR == NULL) {
        return;
    }

    const int grayCorrection = GraySensorPid(digital);
    const int targetSpeedL = (int)(baseSpeed + grayCorrection);
    const int targetSpeedR = (int)(baseSpeed - grayCorrection);

    *motorL = Velocity(targetSpeedL, encoderLeft, &speedLPID);
    *motorR = Velocity(targetSpeedR, encoderRight, &speedRPID);
}
