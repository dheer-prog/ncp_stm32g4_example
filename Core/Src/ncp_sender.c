#include "ncp_demo.h"
#include "ncp_bridge.h"

volatile int ncp_sender_last_status;

int NcpSender_Init(void) { return NcpBridge_Init(1, NULL); }
int NcpSender_Send(void) {
    static const uint8_t message[] = "HI HELLO HOW ARE YOU DOING 123";
    ncp_sender_last_status = NcpBridge_Send(message, sizeof(message) - 1);
    return ncp_sender_last_status;
}
