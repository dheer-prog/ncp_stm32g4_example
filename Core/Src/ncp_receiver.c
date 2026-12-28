#include "ncp_demo.h"
#include "ncp_bridge.h"
#include <string.h>

uint8_t ncp_received_data[200];
size_t ncp_received_size;
uint32_t ncp_received_count;

static void Receive(const uint8_t *data, size_t length) {
    if (length > sizeof(ncp_received_data)) return;
    if (length) memcpy(ncp_received_data, data, length);
    ncp_received_size = length;
    ++ncp_received_count;
}
int NcpReceiver_Init(void) { return NcpBridge_Init(2, Receive); }
int NcpReceiver_Poll(void) { return NcpBridge_Poll(); }
