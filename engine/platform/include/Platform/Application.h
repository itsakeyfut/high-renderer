#pragma once

namespace Platform {

// GLFW の初期化と終了、OS のメッセージの処理を受け持つ。UE の FGenericApplication に当たる。
// プログラムに 1 つだけ作り、ウィンドウより長く生きるようにする。
class Application {
  public:
    Application();
    ~Application();

    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    // OS から届いたイベントを処理し、ウィンドウのコールバックを呼ぶ。
    // UE の FPlatformApplicationMisc::PumpMessages に当たる。毎フレームの最初に呼ぶ。
    void PumpMessages();
};

} // namespace Platform
