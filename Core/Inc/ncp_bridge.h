#pragma once
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef void (*NcpReceiveCallback)(const uint8_t *data, size_t length);
int NcpBridge_Init(uint8_t node, NcpReceiveCallback callback);
int NcpBridge_Send(const uint8_t *data, size_t length);
int NcpBridge_Poll(void);
#ifdef __cplusplus
}
#endif
