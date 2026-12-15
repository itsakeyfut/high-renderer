#pragma once

#include "Core/Types.h"

#include <array>

namespace Platform {

// キーボードのキー。値は GLFW のキーコードと同じにして、変換表を持たずに済ませる
// （GLFW のヘッダを上位の層に見せないため、値だけを写す。Input.cpp で一致を確かめる）。
// 使うキーが増えたら、ここに足す。
enum class Key : uint16 {
    Space = 32,
    Num0 = 48,
    Num1,
    Num2,
    Num3,
    Num4,
    Num5,
    Num6,
    Num7,
    Num8,
    Num9,
    A = 65,
    B,
    C,
    D,
    E,
    F,
    G,
    H,
    I,
    J,
    K,
    L,
    M,
    N,
    O,
    P,
    Q,
    R,
    S,
    T,
    U,
    V,
    W,
    X,
    Y,
    Z,
    Escape = 256,
    Enter = 257,
    Tab = 258,
    F1 = 290,
    F2,
    F3,
    F4,
    F5,
    F6,
    F7,
    F8,
    F9,
    F10,
    F11,
    F12,
    LeftShift = 340,
    LeftControl = 341,
    LeftAlt = 342,
};

enum class MouseButton : uint8 {
    Left = 0,
    Right = 1,
    Middle = 2,
};

// 1 フレーム分の入力の状態。ウィンドウのイベントを受け取り、フレームの区切りで前の状態を残す。
// UE の FInputKeyManager / UPlayerInput のうち、「押されているか」「このフレームで押されたか」を
// 答える部分に当たる。ウィンドウに依存しないので、イベントを与えればテストできる。
class InputState {
  public:
    // ウィンドウのイベントから呼ぶ
    void OnKey(int32 key, bool pressed);
    void OnMouseButton(int32 button, bool pressed);
    void OnCursorMoved(double x, double y);
    void OnScroll(double offsetY);

    // フレームの最後に呼ぶ。今の状態を「前のフレーム」として残し、フレームごとの量を 0 に戻す
    void EndFrame();

    bool IsKeyDown(Key key) const;
    bool WasKeyPressed(Key key) const;  // このフレームで押された
    bool WasKeyReleased(Key key) const; // このフレームで押された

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
    static constexpr int32 KEY_COUNT = 512; // GLFW_KEY_LAST (348) より大きい
    static constexpr int32 MOUSE_BUTTON_COUNT = 8;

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
