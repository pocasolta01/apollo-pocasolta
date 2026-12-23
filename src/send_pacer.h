/**
 * @file src/send_pacer.h
 * @brief pocasolta: how fast the packets of one video frame leave the PC (idea: Vibepollo 90b02a16 + 48ad70f6).
 *
 * Without pacing (`pacing_max_bitrate_kbps = 0`, the default) nothing changes: a frame leaves in batches of up to 64 KB
 * at about 800 Mbps. With a ceiling, the frame leaves in small groups, about two per millisecond, at that rate.
 *
 * Latency wins over the ceiling. A frame never takes longer than `pacing_max_delay_ms`, half a frame's time at the
 * stream's frame rate, or, with several devices (they share one sending thread), that time divided by the devices:
 * the rate is raised until the frame fits. It is worked out from each frame's real size (error correction and headers
 * included), not from the negotiated bitrate, so a live /bitrate change or a big key frame can't make a queue grow.
 */
#pragma once

// standard includes
#include <algorithm>
#include <chrono>
#include <cstddef>
#include <cstdint>

namespace stream::pacer {
  struct plan_t {
    std::size_t packets_in_1ms;  ///< Rate the frame is sent at
    std::size_t batch_size;  ///< Most packets handed to Windows in one go
    std::size_t group_size;  ///< Packets sent before the clock is checked again
  };

  /**
   * @brief Rate and batch size without pacing, as upstream: ~80% of 1 Gbps, batches under 64 KB and 64 packets.
   * @param blocksize Bytes per packet.
   */
  constexpr plan_t unpaced(std::size_t blocksize) {
    // Send less than 64K in a single batch.
    // On Windows, batches above 64K seem to bypass SO_SNDBUF regardless of its size,
    // appear in "Other I/O" and begin waiting for interrupts.
    // This gives inconsistent performance so we'd rather avoid it.
    // Also don't exceed 64 packets, which can happen when Moonlight requests
    // unusually small packet size.
    // Generic Segmentation Offload on Linux can't do more than 64.
    const std::size_t batch = std::clamp<std::size_t>(64 * 1024 / blocksize, 1, 64);
    // Use around 80% of 1Gbps                 1Gbps       percent    ms     packet      byte
    const std::size_t rate = std::max<std::size_t>(1'000'000'000ull * 80 / 100 / 1000 / blocksize / 8, 1);
    return {rate, batch, rate};
  }

  /**
   * @brief The longest one frame may take to send.
   * @param max_delay The configured limit (`pacing_max_delay_ms`).
   * @param framerate_mhz The stream's frame rate in 1/1000 fps.
   * @param sessions Devices streaming now.
   */
  constexpr std::chrono::microseconds frame_budget(std::chrono::microseconds max_delay, int framerate_mhz, unsigned sessions) {
    if (framerate_mhz > 0) {
      max_delay = std::min(max_delay, std::chrono::microseconds {1'000'000'000ll / framerate_mhz / 2});
    }
    return max_delay / static_cast<int>(std::clamp(sessions, 1u, 64u));
  }

  /**
   * @brief Rate and batch size for one frame.
   * @param blocksize Bytes per packet.
   * @param frame_packets Packets of this frame, error correction included.
   * @param ceiling_kbps The configured ceiling; 0 or less = no pacing.
   * @param budget The longest this frame may take (see frame_budget()).
   */
  constexpr plan_t plan(std::size_t blocksize, std::size_t frame_packets, int ceiling_kbps, std::chrono::microseconds budget) {
    const auto legacy = unpaced(blocksize);
    if (ceiling_kbps <= 0 || budget.count() <= 0) {
      return legacy;
    }

    const auto budget_us = static_cast<std::size_t>(budget.count());
    const std::size_t at_ceiling = static_cast<std::size_t>(ceiling_kbps) / 8 / blocksize;
    const std::size_t to_fit = (frame_packets * 1000 + budget_us - 1) / budget_us;
    const std::size_t rate = std::max<std::size_t>({at_ceiling, to_fit, 1});
    if (rate >= legacy.packets_in_1ms) {
      return legacy;
    }

    // Groups under 8 packets only cost system calls (Wi-Fi sends several packets per turn anyway)
    const std::size_t group = std::min(std::max<std::size_t>(rate / 2, 8), legacy.batch_size);
    return {rate, group, group};
  }
}  // namespace stream::pacer
