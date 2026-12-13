#pragma once
#include <cstdint>
#include <limits>
namespace qp::runtime {
enum class OverlayFenceState { Ready, Pending, DeviceLost };
// Poll only. Present must return to the game while its DIRECT queue is pending.
// Conservatively wait for all prior overlay submissions: this also protects the
// backend upload-buffer ring when menus are hidden or a backbuffer is skipped.
inline OverlayFenceState PollOverlayFence(std::uint64_t frameValue,
    std::uint64_t lastSubmission, std::uint64_t completed) {
    if(completed==(std::numeric_limits<std::uint64_t>::max)())return OverlayFenceState::DeviceLost;
    const auto required=frameValue>lastSubmission?frameValue:lastSubmission;
    return completed>=required?OverlayFenceState::Ready:OverlayFenceState::Pending;
}
} // namespace qp::runtime
