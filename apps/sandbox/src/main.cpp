#include "Core/Log.h"
#include "Core/Timer.h"
#include "Platform/Application.h"
#include "Platform/Input.h"
#include "Platform/Window.h"

#include <format>

HR_DEFINE_LOG_CATEGORY_STATIC(LogApp, Log);

int main() {
    Platform::Application application;

    const std::unique_ptr<Platform::Window> window = Platform::Window::Create({});
    if (window == nullptr) {
        return 1;
    }

    Core::Stopwatch frameTimer;
    Core::Stopwatch titleTimer;
    uint32 framesSinceTitleUpdate = 0;

    while (!window->ShouldClose()) {
        application.PumpMessages();
        const double deltaSeconds = frameTimer.Restart();

        const Platform::InputState& input = window->GetInput();
        if (input.WasKeyPressed(Platform::Key::Escape)) {
            window->RequestClose();
        }
        if (input.WasMouseButtonPressed(Platform::MouseButton::Left)) {
            HR_LOG(LogApp, Log, "Clicked at ({:.0f}, {:.0f})", input.GetCursorX(),
                   input.GetCursorY());
        }
        if (window->ConsumeResized()) {
            HR_LOG(LogApp, Log, "Resized to {}x{}", window->GetFramebufferWidth(),
                   window->GetFramebufferHeight());
        }

        // 0.5 秒ごとに、平均のフレーム時間をタイトルに出す
        ++framesSinceTitleUpdate;
        if (titleTimer.GetElapsedSeconds() >= 0.5) {
            const double averageMs = titleTimer.Restart() * 1000.0 / framesSinceTitleUpdate;
            window->SetTitle(std::format("high-renderer | {:.2f} ms ({:.0f} fps) | dt {:.2f} ms",
                                         averageMs, 1000.0 / averageMs, deltaSeconds * 1000.0));
            framesSinceTitleUpdate = 0;
        }

        window->GetInput().EndFrame();
    }

    return 0;
}
