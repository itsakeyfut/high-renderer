#pragma once

#include <chrono>

namespace Core {

// 経過時間を測るストップウォッチ。UE の FPlatformTime::Seconds() の差を取る使い方に当たる。
// 単調増加の時計（steady_clock）を使うので、システムの時刻を変えても影響を受けない。
class Stopwatch {
  public:
    Stopwatch() : m_Start(Clock::now()) {}

    // 開始からの経過時間（秒）
    double GetElapsedSeconds() const;

    // 経過時間（秒）を返し、そこから測り直す。フレームのデルタタイムの計測に使う
    double Restart();

  private:
    using Clock = std::chrono::steady_clock;

    Clock::time_point m_Start;
};

} // namespace Core
