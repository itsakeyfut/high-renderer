#pragma once

#include "Core/Types.h"
#include "Platform/Keys.h"
#include "Platform/MessageHandler.h"

#include <array>

namespace Platform {

// 1 フレーム分の入力の状態。MessageHandler としてイベントを受け取り、フレームの区切りで
// 前の状態を残す。UE の FInputKeyManager / UPlayerInput のうち、「押されているか」
// 「このフレームで押されたか」を答える部分に当たる。ウィンドウに依存しないので、
// イベントを与えればテストできる。
class InputState final : public MessageHandler {
  public:
    void OnKey(Key key, bool pressed) override;
    void OnMouseButton(MouseButton button, bool pressed) override;
    void OnCursorMoved(double x, double y) override;
    void OnScroll(double offsetY) override;

    // フレームの最後に呼ぶ。今の状態を「前のフレーム」として残し、フレームごとの量を 0 に戻す
    void EndFrame();

    bool IsKeyDown(Key key) const;
    bool WasKeyPressed(Key key) const;  // このフレームで押された
    bool WasKeyReleased(Key key) const; // このフレームで離された

    bool IsMouseButtonDown(MouseButton button) const;
    bool WasMouseButtonPressed(MouseButton button) const;

    double GetCursorX() const { return m_CursorX; }
    double GetCursorY() const { return m_CursorY; }
    // このフレームでのカーソルの移動量
    double GetCursorDeltaX() const { return m_CursorX - m_PreviousCursorX; }
    double GetCursorDeltaY() const { return m_CursorY - m_PreviousCursorY; }
    // このフレームでのホイールの回転量（上が正）
    double GetScrollDelta() const { return m_ScrollDelta; }

  private:
    static constexpr auto KEY_COUNT = static_cast<std::size_t>(Key::Count);
    static constexpr auto MOUSE_BUTTON_COUNT = static_cast<std::size_t>(MouseButton::Count);

    std::array<bool, KEY_COUNT> m_Keys{};
    std::array<bool, KEY_COUNT> m_PreviousKeys{};
    std::array<bool, MOUSE_BUTTON_COUNT> m_MouseButtons{};
    std::array<bool, MOUSE_BUTTON_COUNT> m_PreviousMouseButtons{};

    double m_CursorX = 0.0;
    double m_CursorY = 0.0;
    double m_PreviousCursorX = 0.0;
    double m_PreviousCursorY = 0.0;
    bool m_HasCursorPosition = false;
    double m_ScrollDelta = 0.0;
};

} // namespace Platform
