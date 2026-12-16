#include "Platform/InputState.h"

namespace Platform {

namespace {

constexpr std::size_t ToIndex(Key key) { return static_cast<std::size_t>(key); }
constexpr std::size_t ToIndex(MouseButton button) { return static_cast<std::size_t>(button); }

} // namespace

void InputState::OnKey(Key key, bool pressed) {
    // 変換できなかったキーは無視する
    if (key == Key::Unknown || key >= Key::Count) {
        return;
    }
    m_Keys[ToIndex(key)] = pressed;
}

void InputState::OnMouseButton(MouseButton button, bool pressed) {
    if (button == MouseButton::Unknown || button >= MouseButton::Count) {
        return;
    }
    m_MouseButtons[ToIndex(button)] = pressed;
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

bool InputState::IsKeyDown(Key key) const { return key < Key::Count && m_Keys[ToIndex(key)]; }

bool InputState::WasKeyPressed(Key key) const {
    return IsKeyDown(key) && !m_PreviousKeys[ToIndex(key)];
}

bool InputState::WasKeyReleased(Key key) const {
    return key < Key::Count && !m_Keys[ToIndex(key)] && m_PreviousKeys[ToIndex(key)];
}

bool InputState::IsMouseButtonDown(MouseButton button) const {
    return button < MouseButton::Count && m_MouseButtons[ToIndex(button)];
}

bool InputState::WasMouseButtonPressed(MouseButton button) const {
    return IsMouseButtonDown(button) && !m_PreviousMouseButtons[ToIndex(button)];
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
        input.OnKey(Key::W, true);
        expect(input.IsKeyDown(Key::W));
        expect(input.WasKeyPressed(Key::W));

        input.EndFrame();
        // 押し続けている間は、押された瞬間ではない
        expect(input.IsKeyDown(Key::W));
        expect(!input.WasKeyPressed(Key::W));
    });

    test("key is released only in the frame it goes up", [] {
        InputState input;
        input.OnKey(Key::Space, true);
        input.EndFrame();
        input.OnKey(Key::Space, false);
        expect(!input.IsKeyDown(Key::Space));
        expect(input.WasKeyReleased(Key::Space));

        input.EndFrame();
        expect(!input.WasKeyReleased(Key::Space));
    });

    test("unknown keys and buttons are ignored", [] {
        InputState input;
        input.OnKey(Key::Unknown, true);
        input.OnMouseButton(MouseButton::Unknown, true);
        expect(!input.IsKeyDown(Key::Unknown));
        expect(!input.IsMouseButtonDown(MouseButton::Unknown));
    });

    test("mouse button press is edge-triggered", [] {
        InputState input;
        input.OnMouseButton(MouseButton::Right, true);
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
