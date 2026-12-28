#include "ncp_bridge.h"
#include "ncp_link_can_stm32.hpp"

extern "C" FDCAN_HandleTypeDef hfdcan1;
namespace {
ncp::Ncp node;
ncp::NcpStm32CanCtx canContext;
NcpReceiveCallback receiver;
ncp::Status OnMessage(void*, const ncp::NcpDecoded& packet) {
    if (receiver) receiver(packet.payload.DATA, packet.payload.SIZE);
    return ncp::Status::OK;
}
}
extern "C" int NcpBridge_Init(uint8_t localNode, NcpReceiveCallback callback) {
    if (node.IsInit()) return static_cast<int>(ncp::Status::BAD_ARG);
    ncp::NcpConfig config{};
    config.LOCAL_NODE = localNode;
    config.SYSTEM_BUS_LINK = 1;
    ncp::NcpStm32CanConfig canConfig{};
    canConfig.LINK_ID = 1;
    canConfig.CAN_ID = 0x321;
    auto status = ncp::InitNcp(node, canContext, config, nullptr, hfdcan1, canConfig);
    if (status != ncp::Status::OK) return static_cast<int>(status);
    receiver = callback;
    if (callback) status = ncp::RegisterReceiver(node, nullptr, OnMessage, 20);
    return static_cast<int>(status);
}
extern "C" int NcpBridge_Send(const uint8_t* data, size_t length) {
    ncp::NcpSendSpec spec{};
    spec.SRC_NODE = 1; spec.SRC_PORT = 10;
    spec.DST_NODE = 2; spec.DST_PORT = 20;
    return static_cast<int>(ncp::SendMessage(node, spec, 1, {data, length}));
}
extern "C" int NcpBridge_Poll(void) { return static_cast<int>(node.PollOnce()); }
