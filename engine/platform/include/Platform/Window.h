#pragma once

#include "Core/Types.h"

#include <memory>
#include <string>
#include <string_view>

// GLFW の型は前方宣言だけにし、このヘッダを読むモジュールに GLFW を見せない
struct GLFWwindow;

namespace Platform {

class MessageHandler;

struct WindowDesc {
    std::string Title = "high-renderer";
    uint32 Width = 1280;
    uint32 Height = 720;
    bool Resizable = true;
};

// OS のウィンドウのハンドル。Vulkan のサーフェス（vkCreateWin32SurfaceKHR）を作るのに使う。
// <Windows.h> を読ませないよう、HINSTANCE と HWND を void* で持つ
struct NativeWindowHandle {
    void* Instance = nullptr; // HINSTANCE
    void* Window = nullptr;   // HWND
};

// OS のウィンドウ。UE の FGenericWindow に当たる。
// Vulkan で描くので、OpenGL のコンテキストは作らない（GLFW_NO_API）。
// 入力などのイベントは、SetMessageHandler で渡されたハンドラに送る。
class Window {
  public:
    // 作れなければ nullptr を返す。Application を作ってから呼ぶ
    static std::unique_ptr<Window> Create(const WindowDesc& desc);

    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    // イベントの送り先。nullptr でイベントを捨てる。ハンドラはウィンドウより長く生きる必要がある
    void SetMessageHandler(MessageHandler* handler) { m_Handler = handler; }

    bool ShouldClose() const;
    void RequestClose();
    void SetTitle(std::string_view title);

    // フレームバッファの大きさ（ピクセル）。最小化中は 0 になる
    uint32 GetFramebufferWidth() const { return m_FramebufferWidth; }
    uint32 GetFramebufferHeight() const { return m_FramebufferHeight; }
    bool IsMinimized() const { return m_FramebufferWidth == 0 || m_FramebufferHeight == 0; }

    // 前回の呼び出しから、フレームバッファの大きさが変わったか。
    // スワップチェーンを作り直す判断に使う。呼ぶとフラグは下りる
    bool ConsumeResized();

    NativeWindowHandle GetNativeHandle() const;

  private:
    explicit Window(GLFWwindow* handle);

    static Window& FromHandle(GLFWwindow* handle);
    static void OnFramebufferSize(GLFWwindow* handle, int width, int height);
    static void OnKey(GLFWwindow* handle, int key, int scancode, int action, int mods);
    static void OnMouseButton(GLFWwindow* handle, int button, int action, int mods);
    static void OnCursorPos(GLFWwindow* handle, double x, double y);
    static void OnScroll(GLFWwindow* handle, double offsetX, double offsetY);

    GLFWwindow* m_Handle = nullptr;
    MessageHandler* m_Handler = nullptr;
    uint32 m_FramebufferWidth = 0;
    uint32 m_FramebufferHeight = 0;
    bool m_Resized = false;
};

} // namespace Platform
