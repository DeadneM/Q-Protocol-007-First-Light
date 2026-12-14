#pragma once
#include <cstdint>
#include <limits>
namespace qp::runtime {
enum class OverlayFenceState { Ready, Pending, DeviceLost };
// Allocator AND backend upload buffers are indexed by the same backbuffer.
// Only that slot's fence gates reuse; another slot's submission must not stall it.
inline OverlayFenceState PollOverlayFence(std::uint64_t frameValue, std::uint64_t completed) {
    if(completed==(std::numeric_limits<std::uint64_t>::max)())return OverlayFenceState::DeviceLost;
    return completed>=frameValue?OverlayFenceState::Ready:OverlayFenceState::Pending;
}
} // namespace qp::runtime
