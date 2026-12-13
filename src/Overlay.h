#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

namespace qp {

bool OverlayInitialize(const std::wstring& iniPath);
bool OverlayPump(bool playerReady);
bool OverlayConsumeReloadRequest();
bool OverlayConsumeDiscoveryRefreshRequest();
bool OverlayConsumeSpawnRequest(std::uint64_t& displayRid);
unsigned OverlayConsumeControllerRequests();
void OverlayPublishRuntimeWeaponRids(
    const std::uint64_t* displayRids,
    std::size_t count);
bool OverlayIsVisible();
const char* OverlayStatus();
void OverlayShutdown();

} // namespace qp
