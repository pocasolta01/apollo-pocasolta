/**
 * @file tests/unit/test_send_pacer.cpp
 * @brief pocasolta: test src/send_pacer.h.
 */
#include <gtest/gtest.h>
#include <src/send_pacer.h>

using namespace std::chrono_literals;
using namespace stream::pacer;

namespace {
  constexpr std::size_t BLOCK = 1392 + 16;

  // What videoBroadcastThread does with a plan: when the frame's last group is due
  std::chrono::nanoseconds last_due(const plan_t &p, std::size_t packets) {
    const auto last_group_start = (packets - 1) / p.batch_size * p.batch_size;
    return std::chrono::nanoseconds {1ms} * last_group_start / p.packets_in_1ms;
  }
}  // namespace

TEST(SendPacerTests, OffIsUpstream) {
  for (std::size_t block : {216u, 1040u, 1200u, 1408u}) {
    const auto p = plan(block, 100, 0, 2ms);
    EXPECT_EQ(p.packets_in_1ms, 1'000'000'000ull * 80 / 100 / 1000 / block / 8);
    EXPECT_EQ(p.batch_size, std::min<std::size_t>(64, 64 * 1024 / block));
    EXPECT_EQ(p.group_size, p.packets_in_1ms);
  }
}

TEST(SendPacerTests, CeilingIsUsedWhenTheFrameFits) {
  const auto p = plan(BLOCK, 30, 200'000, 4ms);
  EXPECT_EQ(p.packets_in_1ms, 200'000 / 8 / BLOCK);  // 17
  EXPECT_EQ(p.batch_size, 8);
  EXPECT_LE(last_due(p, 30), 4ms);
}

TEST(SendPacerTests, NeverSlowerThanTheBudget) {
  // Any ceiling, any frame size: the frame fits its budget, or leaves at upstream's rate
  for (int ceiling : {1, 1'000, 20'000, 150'000, 400'000, 1'000'000}) {
    for (std::size_t packets = 1; packets < 1200; packets += 7) {
      for (auto budget : {250us, 1000us, 2000us, 4166us}) {
        const auto p = plan(BLOCK, packets, ceiling, budget);
        ASSERT_GE(p.packets_in_1ms, 1);
        ASSERT_GE(p.batch_size, 1);
        ASSERT_LE(p.batch_size, unpaced(BLOCK).batch_size);
        if (p.packets_in_1ms < unpaced(BLOCK).packets_in_1ms) {
          ASSERT_LE(last_due(p, packets), budget) << ceiling << " kbps, " << packets << " packets";
        }
        ASSERT_LE(p.packets_in_1ms, unpaced(BLOCK).packets_in_1ms);
      }
    }
  }
}

TEST(SendPacerTests, BudgetFollowsFrameRateAndDevices) {
  EXPECT_EQ(frame_budget(2ms, 60'000, 1), 2ms);
  EXPECT_EQ(frame_budget(8ms, 120'000, 1), 4166us);  // Half of 8.33 ms
  EXPECT_EQ(frame_budget(2ms, 120'000, 2), 1ms);
  EXPECT_EQ(frame_budget(2ms, 0, 0), 2ms);
}

TEST(SendPacerTests, AllDevicesTogetherLeaveTheThreadHalfFree) {
  for (unsigned sessions = 1; sessions <= 8; ++sessions) {
    EXPECT_LE(frame_budget(8ms, 120'000, sessions) * sessions, 4167us);
  }
}
