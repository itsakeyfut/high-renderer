#pragma once

#include "Platform/Keys.h"

namespace Platform::Glfw {

// GLFW のキーコード・ボタン番号を、Platform のキーに変換する。
// GLFW を知っているのは Platform の .cpp だけにするため、このヘッダは src/ に置く（公開しない）。
// 知らないコードは Key::Unknown / MouseButton::Unknown を返す。
Key TranslateKey(int glfwKey);
MouseButton TranslateMouseButton(int glfwButton);

} // namespace Platform::Glfw
