#pragma once

#include "Core/Types.h"
#include "Platform/Keys.h"

namespace Platform {

// ウィンドウから届くイベントの受け手。UE の FGenericApplicationMessageHandler に当たる。
// Window はイベントを 1 つのハンドラに渡すだけで、何に使うかは知らない。
// 入力の状態（InputState）、デバッグ UI、エディタなどは、これを実装して受け取る。
// 何もしないイベントは書かずに済むよう、既定の実装は空にする。
class MessageHandler {
  public:
    MessageHandler() = default;
    virtual ~MessageHandler() = default;

    MessageHandler(const MessageHandler&) = delete;
    MessageHandler& operator=(const MessageHandler&) = delete;

    virtual void OnKey(Key /*key*/, bool /*pressed*/) {}
    virtual void OnMouseButton(MouseButton /*button*/, bool /*pressed*/) {}
    // カーソルの位置（ウィンドウの左上が原点、ピクセル）
    virtual void OnCursorMoved(double /*x*/, double /*y*/) {}
    // ホイールの回転量（上が正）
    virtual void OnScroll(double /*offsetY*/) {}
    // フレームバッファの大きさ（ピクセル）。最小化すると 0 になる
    virtual void OnFramebufferResized(uint32 /*width*/, uint32 /*height*/) {}
};

} // namespace Platform
