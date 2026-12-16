#include "GlfwKeys.h"

#include <GLFW/glfw3.h>

namespace Platform::Glfw {

Key TranslateKey(int glfwKey) {
    // 数字と英字は GLFW のコードが連続しているので、先頭からの差で変換する
    if (glfwKey >= GLFW_KEY_0 && glfwKey <= GLFW_KEY_9) {
        return static_cast<Key>(static_cast<int>(Key::Num0) + (glfwKey - GLFW_KEY_0));
    }
    if (glfwKey >= GLFW_KEY_A && glfwKey <= GLFW_KEY_Z) {
        return static_cast<Key>(static_cast<int>(Key::A) + (glfwKey - GLFW_KEY_A));
    }
    if (glfwKey >= GLFW_KEY_F1 && glfwKey <= GLFW_KEY_F12) {
        return static_cast<Key>(static_cast<int>(Key::F1) + (glfwKey - GLFW_KEY_F1));
    }

    switch (glfwKey) {
    case GLFW_KEY_SPACE:
        return Key::Space;
    case GLFW_KEY_ESCAPE:
        return Key::Escape;
    case GLFW_KEY_ENTER:
        return Key::Enter;
    case GLFW_KEY_TAB:
        return Key::Tab;
    case GLFW_KEY_BACKSPACE:
        return Key::Backspace;
    case GLFW_KEY_DELETE:
        return Key::Delete;
    case GLFW_KEY_LEFT:
        return Key::Left;
    case GLFW_KEY_RIGHT:
        return Key::Right;
    case GLFW_KEY_UP:
        return Key::Up;
    case GLFW_KEY_DOWN:
        return Key::Down;
    case GLFW_KEY_LEFT_SHIFT:
        return Key::LeftShift;
    case GLFW_KEY_LEFT_CONTROL:
        return Key::LeftControl;
    case GLFW_KEY_LEFT_ALT:
        return Key::LeftAlt;
    case GLFW_KEY_RIGHT_SHIFT:
        return Key::RightShift;
    case GLFW_KEY_RIGHT_CONTROL:
        return Key::RightControl;
    case GLFW_KEY_RIGHT_ALT:
        return Key::RightAlt;
    default:
        return Key::Unknown;
    }
}

MouseButton TranslateMouseButton(int glfwButton) {
    switch (glfwButton) {
    case GLFW_MOUSE_BUTTON_LEFT:
        return MouseButton::Left;
    case GLFW_MOUSE_BUTTON_RIGHT:
        return MouseButton::Right;
    case GLFW_MOUSE_BUTTON_MIDDLE:
        return MouseButton::Middle;
    default:
        return MouseButton::Unknown;
    }
}

} // namespace Platform::Glfw

#ifdef CUNO_TEST
#include <cuno/test.hpp>

static cuno::test::suite tests = [] {
    using namespace cuno::test;
    using Platform::Key;
    using Platform::MouseButton;
    using Platform::Glfw::TranslateKey;
    using Platform::Glfw::TranslateMouseButton;

    test("letters, digits and function keys map by offset", [] {
        expect(TranslateKey(GLFW_KEY_A) == Key::A);
        expect(TranslateKey(GLFW_KEY_Z) == Key::Z);
        expect(TranslateKey(GLFW_KEY_0) == Key::Num0);
        expect(TranslateKey(GLFW_KEY_9) == Key::Num9);
        expect(TranslateKey(GLFW_KEY_F1) == Key::F1);
        expect(TranslateKey(GLFW_KEY_F12) == Key::F12);
    });

    test("named keys map one by one", [] {
        expect(TranslateKey(GLFW_KEY_ESCAPE) == Key::Escape);
        expect(TranslateKey(GLFW_KEY_LEFT_SHIFT) == Key::LeftShift);
        expect(TranslateKey(GLFW_KEY_RIGHT_ALT) == Key::RightAlt);
    });

    test("keys outside the table are unknown", [] {
        expect(TranslateKey(GLFW_KEY_UNKNOWN) == Key::Unknown);
        expect(TranslateKey(GLFW_KEY_F13) == Key::Unknown); // F12 の次。範囲の端を確かめる
        expect(TranslateKey(GLFW_KEY_KP_0) == Key::Unknown);
    });

    test("mouse buttons map and others are unknown", [] {
        expect(TranslateMouseButton(GLFW_MOUSE_BUTTON_LEFT) == MouseButton::Left);
        expect(TranslateMouseButton(GLFW_MOUSE_BUTTON_MIDDLE) == MouseButton::Middle);
        expect(TranslateMouseButton(GLFW_MOUSE_BUTTON_4) == MouseButton::Unknown);
    });
};
#endif
