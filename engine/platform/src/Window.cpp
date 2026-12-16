
#include "Platform/Window.h"

#include "Core/Assert.h"
#include "Core/Log.h"
#include "GlfwKeys.h"
#include "Platform/MessageHandler.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>

#include <GLFW/glfw3.h>
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>

HR_DEFINE_LOG_CATEGORY_STATIC(LogWindow, Log);

namespace Platform {

std::unique_ptr<Window> Window::Create(const WindowDesc& desc) {
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, desc.Resizable ? GLFW_TRUE : GLFW_FALSE);

    GLFWwindow* handle =
        glfwCreateWindow(static_cast<int>(desc.Width), static_cast<int>(desc.Height),
                         desc.Title.c_str(), nullptr, nullptr);
    if (handle == nullptr) {
        HR_LOG(LogWindow, Error, "Failed to create a window ({}x{})", desc.Width, desc.Height);
        return nullptr;
    }
    // コンストラクタは private なので make_unique は使えない
    return std::unique_ptr<Window>(new Window(handle));
}

Window::Window(GLFWwindow* handle) : m_Handle(handle) {
    // コールバックから this を取り出せるようにする
    glfwSetWindowUserPointer(m_Handle, this);
    glfwSetFramebufferSizeCallback(m_Handle, OnFramebufferSize);
    glfwSetKeyCallback(m_Handle, OnKey);
    glfwSetMouseButtonCallback(m_Handle, OnMouseButton);
    glfwSetCursorPosCallback(m_Handle, OnCursorPos);
    glfwSetScrollCallback(m_Handle, OnScroll);

    // 高 DPI の画面では、ウィンドウの大きさとフレームバッファの大きさが違う
    int width = 0;
    int height = 0;
    glfwGetFramebufferSize(m_Handle, &width, &height);
    m_FramebufferWidth = static_cast<uint32>(width);
    m_FramebufferHeight = static_cast<uint32>(height);
    HR_LOG(LogWindow, Log, "Created a window ({}x{})", m_FramebufferWidth, m_FramebufferHeight);
}

Window::~Window() { glfwDestroyWindow(m_Handle); }

bool Window::ShouldClose() const { return glfwWindowShouldClose(m_Handle) == GLFW_TRUE; }

void Window::RequestClose() { glfwSetWindowShouldClose(m_Handle, GLFW_TRUE); }

void Window::SetTitle(std::string_view title) {
    // glfwSetWindowTitle は NUL 終端の文字列を受け取る
    const std::string terminated(title);
    glfwSetWindowTitle(m_Handle, terminated.c_str());
}

bool Window::ConsumeResized() {
    const bool resized = m_Resized;
    m_Resized = false;
    return resized;
}

NativeWindowHandle Window::GetNativeHandle() const {
    return NativeWindowHandle{
        .Instance = GetModuleHandleW(nullptr),
        .Window = glfwGetWin32Window(m_Handle),
    };
}

Window& Window::FromHandle(GLFWwindow* handle) {
    auto* window = static_cast<Window*>(glfwGetWindowUserPointer(handle));
    HR_CHECK(window != nullptr);
    return *window;
}

void Window::OnFramebufferSize(GLFWwindow* handle, int width, int height) {
    Window& window = FromHandle(handle);
    window.m_FramebufferWidth = static_cast<uint32>(width);
    window.m_FramebufferHeight = static_cast<uint32>(height);
    window.m_Resized = true;
    if (window.m_Handler != nullptr) {
        window.m_Handler->OnFramebufferResized(window.m_FramebufferWidth,
                                               window.m_FramebufferHeight);
    }
}

void Window::OnKey(GLFWwindow* handle, int key, int /*scancode*/, int action, int /*mods*/) {
    // GLFW_REPEAT（押しっぱなしの繰り返し）は、押されている状態を変えない
    Window& window = FromHandle(handle);
    if (action == GLFW_REPEAT || window.m_Handler == nullptr) {
        return;
    }
    window.m_Handler->OnKey(Glfw::TranslateKey(key), action == GLFW_PRESS);
}

void Window::OnMouseButton(GLFWwindow* handle, int button, int action, int /*mods*/) {
    Window& window = FromHandle(handle);
    if (window.m_Handler != nullptr) {
        window.m_Handler->OnMouseButton(Glfw::TranslateMouseButton(button), action == GLFW_PRESS);
    }
}

void Window::OnCursorPos(GLFWwindow* handle, double x, double y) {
    Window& window = FromHandle(handle);
    if (window.m_Handler != nullptr) {
        window.m_Handler->OnCursorMoved(x, y);
    }
}

void Window::OnScroll(GLFWwindow* handle, double /*offsetX*/, double offsetY) {
    Window& window = FromHandle(handle);
    if (window.m_Handler != nullptr) {
        window.m_Handler->OnScroll(offsetY);
    }
}

} // namespace Platform
