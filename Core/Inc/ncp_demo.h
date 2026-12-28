#pragma once
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define NCP_DEMO_OK 0
int NcpSender_Init(void);
int NcpSender_Send(void);
extern volatile int ncp_sender_last_status;
int NcpReceiver_Init(void);
int NcpReceiver_Poll(void);
/* Most recently received message, available for debugging in receiver mode. */
extern uint8_t ncp_received_data[200];
extern size_t ncp_received_size;
extern uint32_t ncp_received_count;
#ifdef __cplusplus
}
#endif
