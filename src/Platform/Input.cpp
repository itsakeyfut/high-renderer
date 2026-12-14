#include "Platform/Input.h"

#include <GLFW/glfw3.h>

namespace Platform {

// Key と MouseButton の値が GLFW と一致していることを確かめる
static_assert(static_cast<int32>(Key::Space) == GLFW_KEY_SPACE);
static_assert(static_cast<int32>(Key::Num9) == GLFW_KEY_9);
static_assert(static_cast<int32>(Key::Z) == GLFW_KEY_Z);
static_assert(static_cast<int32>(Key::Escape) == GLFW_KEY_ESCAPE);
static_assert(static_cast<int32>(Key::Tab) == GLFW_KEY_TAB);
static_assert(static_cast<int32>(Key::F12) == GLFW_KEY_F12);
static_assert(static_cast<int32>(Key::LeftAlt) == GLFW_KEY_LEFT_ALT);
static_assert(static_cast<int32>(MouseButton::Middle) == GLFW_MOUSE_BUTTON_MIDDLE);

namespace {

template <typename Array> bool IsInRange(const Array& states, int32 index) {
    return index >= 0 && index < static_cast<int32>(states.size());
}

} // namespace

void InputState::OnKey(int32 key, bool pressed) {
    // GLFW_KEY_UNKNOWN (-1) など、範囲外のキーは無視する
    if (IsInRange(m_Keys, key)) {
        m_Keys[key] = pressed;
    }
}

void InputState::OnMouseButton(int32 button, bool pressed) {
    if (IsInRange(m_MouseButtons, button)) {
        m_MouseButtons[button] = pressed;
    }
}

void InputState::OnCursorMoved(double x, double y) {
    m_CursorX = x;
    m_CursorY = y;
    // 最初のイベントで、前の位置を今の位置にそろえる（原点からの大きな移動量を出さない）
    if (!m_HasCursorPosition) {
        m_PreviousCursorX = x;
        m_PreviousCursorY = y;
        m_HasCursorPosition = true;
    }
}

void InputState::OnScroll(double offsetY) { m_ScrollDelta += offsetY; }

void InputState::EndFrame() {
    m_PreviousKeys = m_Keys;
    m_PreviousMouseButtons = m_MouseButtons;
    m_PreviousCursorX = m_CursorX;
    m_PreviousCursorY = m_CursorY;
    m_ScrollDelta = 0.0;
}

bool InputState::IsKeyDown(Key key) const { return m_Keys[static_cast<int32>(key)]; }

bool InputState::WasKeyPressed(Key key) const {
    const auto index = static_cast<int32>(key);
    return m_Keys[index] && !m_PreviousKeys[index];
}

bool InputState::WasKeyReleased(Key key) const {
    const auto index = static_cast<int32>(key);
    return !m_Keys[index] && m_PreviousKeys[index];
}

bool InputState::IsMouseButtonDown(MouseButton button) const {
    return m_MouseButtons[static_cast<int32>(button)];
}

bool InputState::WasMouseButtonPressed(MouseButton button) const {
    const auto index = static_cast<int32>(button);
    return m_MouseButtons[index] && !m_PreviousMouseButtons[index];
}

} // namespace Platform

#ifdef CUNO_TEST
#include <cuno/test.hpp>

static cuno::test::suite tests = [] {
    using namespace cuno::test;
    using Platform::InputState;
    using Platform::Key;
    using Platform::MouseButton;

    test("key is pressed only in the frame it goes down", [] {
        InputState input;
        input.OnKey(static_cast<int32>(Key::W), true);
        expect(input.IsKeyDown(Key::W));
        expect(input.WasKeyPressed(Key::W));

        input.EndFrame();
        // 押し続けている間は、押された瞬間ではない
        expect(input.IsKeyDown(Key::W));
        expect(!input.WasKeyPressed(Key::W));
    });

    test("key is released only in the frame it goes up", [] {
        InputState input;
        input.OnKey(static_cast<int32>(Key::Space), true);
        input.EndFrame();
        input.OnKey(static_cast<int32>(Key::Space), false);
        expect(!input.IsKeyDown(Key::Space));
        expect(input.WasKeyReleased(Key::Space));

        input.EndFrame();
        expect(!input.WasKeyReleased(Key::Space));
    });

    test("unknown and out-of-range keys are ignored", [] {
        InputState input;
        input.OnKey(-1, true);   // GLFW_KEY_UNKNOWN
        input.OnKey(9999, true); // 範囲外
        input.OnMouseButton(42, true);
        expect(!input.IsKeyDown(Key::A));
    });

    test("mouse button press is edge-triggered", [] {
        InputState input;
        input.OnMouseButton(static_cast<int32>(MouseButton::Right), true);
        expect(input.WasMouseButtonPressed(MouseButton::Right));
        input.EndFrame();
        expect(input.IsMouseButtonDown(MouseButton::Right));
        expect(!input.WasMouseButtonPressed(MouseButton::Right));
    });

    test("first cursor event does not produce a delta", [] {
        InputState input;
        input.OnCursorMoved(640.0, 360.0);
        expect(eq(input.GetCursorDeltaX(), 0.0));
        expect(eq(input.GetCursorDeltaY(), 0.0));
    });

    test("cursor delta is measured from the previous frame", [] {
        InputState input;
        input.OnCursorMoved(100.0, 100.0);
        input.EndFrame();
        input.OnCursorMoved(110.0, 95.0);
        input.OnCursorMoved(130.0, 90.0); // 1 フレームに複数のイベントが来ても、合計の移動量になる
        expect(eq(input.GetCursorDeltaX(), 30.0));
        expect(eq(input.GetCursorDeltaY(), -10.0));
        input.EndFrame();
        expect(eq(input.GetCursorDeltaX(), 0.0));
    });

    test("scroll accumulates within a frame and resets after it", [] {
        InputState input;
        input.OnScroll(1.0);
        input.OnScroll(2.0);
        expect(eq(input.GetScrollDelta(), 3.0));
        input.EndFrame();
        expect(eq(input.GetScrollDelta(), 0.0));
    });
};
#endif
