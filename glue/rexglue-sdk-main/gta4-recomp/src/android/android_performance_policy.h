#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace gta4::android_performance {
// Preserve the user's existing draw-distance ceiling, including values below
// the nominal thermal floor. A thermal guard must never increase workload.
inline double LowerScale(double current) noexcept {
  if (!std::isfinite(current) || current <= 0.0) return current;
  return std::min(current, std::max(0.5, current * 0.7));
}
inline bool OwnsScale(double current, double applied) noexcept {
  return std::isfinite(current) && std::isfinite(applied) &&
         std::abs(current - applied) < 0.00001;
}
inline bool NeedsSession(bool enabled, bool has_session, bool threads_changed,
                         bool has_threads) noexcept {
  return enabled && has_threads && (!has_session || threads_changed);
}
// Count observed completion gaps, not display presentation intervals.
// Coalesced completions and long suspension gaps cannot establish individual
// frame times and are counted separately instead of inventing samples.
struct CompletionGaps {
  uint32_t samples=0, over50=0, over100=0, coalesced=0;
  uint64_t maximum_us=0;
  void Observe(uint32_t delta, uint64_t gap_us) noexcept {
    if (delta==0) return;
    if (delta!=1 || gap_us>2'000'000) { ++coalesced; return; }
    ++samples;
    if (gap_us>50'000) ++over50;
    if (gap_us>100'000) ++over100;
    maximum_us=std::max(maximum_us,gap_us);
  }
};
}
