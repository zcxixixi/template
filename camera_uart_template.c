#include "camera_uart_template.h"

static void CameraRx_Reset(CameraFrameBuffer* frame)
{
    if (frame == NULL) {
        return;
    }
    frame->length = 0;
    frame->state = 0;
}

void CameraRx_Init(CameraFrameBuffer* frame)
{
    if (frame == NULL) {
        return;
    }
    CameraRx_Reset(frame);
    for (uint8_t i = 0; i < 6; ++i) {
        frame->radius[i] = 0;
    }
    frame->x = 0;
    frame->y = 0;
    frame->target_x = 0;
    frame->target_y = 0;
}

bool CameraRx_PushByte(CameraFrameBuffer* frame, uint8_t byte)
{
    if (frame == NULL) {
        return false;
    }

    switch (frame->state) {
        case 0:
            if (byte == CAMERA_FRAME_HEADER0) {
                CameraRx_Reset(frame);
                frame->raw[frame->length++] = byte;
                frame->state = 1;
            }
            break;
        case 1:
            frame->raw[frame->length++] = byte;
            frame->state = (byte == CAMERA_FRAME_HEADER1) ? 2 : 0;
            break;
        case 2:
            frame->raw[frame->length++] = byte;
            if (byte == CAMERA_FRAME_FOOTER || frame->length >= CAMERA_FRAME_MAX_LEN) {
                frame->state = 3;
            }
            break;
        default:
            break;
    }

    if (frame->state == 3) {
        frame->state = 0;
        if (frame->length >= 22) {
            frame->x = frame->raw[2];
            frame->y = frame->raw[4];
            for (uint8_t i = 0; i < 6; ++i) {
                const uint8_t idx = 6 + i * 2;
                frame->radius[i] = frame->raw[idx];
            }
            frame->target_x = (int16_t)((frame->raw[19] << 8) | frame->raw[18]);
            frame->target_y = (int16_t)((frame->raw[21] << 8) | frame->raw[20]);
        }
        return true;
    }

    if (frame->length >= CAMERA_FRAME_MAX_LEN) {
        CameraRx_Reset(frame);
    }
    return false;
}

void CameraRx_HandleInterrupt(CameraFrameBuffer* frame, uint8_t byte)
{
    if (frame == NULL) {
        return;
    }
    (void)CameraRx_PushByte(frame, byte);
}
