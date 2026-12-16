#pragma once

#include "Core/Types.h"

namespace Platform {

// キーボードのキー。UE の EKeys に当たる。
// 値は 0 から連続させ、Count を配列の大きさに使う。OS やウィンドウのライブラリのキーコードとは
// 独立していて、変換は Platform の中（GlfwKeys.cpp）だけで行う。使うキーが増えたら、ここに足す。
enum class Key : uint8 {
    Unknown,
    Space,
    Num0,
    Num1,
    Num2,
    Num3,
    Num4,
    Num5,
    Num6,
    Num7,
    Num8,
    Num9,
    A,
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
    Escape,
    Enter,
    Tab,
    Backspace,
    Delete,
    Left,
    Right,
    Up,
    Down,
    F1,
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
    LeftShift,
    LeftControl,
    LeftAlt,
    RightShift,
    RightControl,
    RightAlt,
    Count, // キーの数。キーではない
};

enum class MouseButton : uint8 {
    Unknown,
    Left,
    Right,
    Middle,
    Count, // ボタンの数。ボタンではない
};

} // namespace Platform
