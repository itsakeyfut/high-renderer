#include "Platform/Application.h"

#include "Core/Log.h"

#include <GLFW/glfw3.h>

HR_DEFINE_LOG_CATEGORY_STATIC(LogPlatform, Log);

namespace Platform {

namespace {

void OnGlfwError(int code, const char* description) {
    HR_LOG(LogPlatform, Error, "GLFW error {:#x}: {}", code, description);
}

} // namespace

Application::Application() {
    // 初期化より前に設定し、glfwInit の失敗も報告されるようにする
    glfwSetErrorCallback(OnGlfwError);
    if (glfwInit() != GLFW_TRUE) {
        HR_LOG(LogPlatform, Fatal, "Failed to initialize GLFW");
    }
    HR_LOG(LogPlatform, Log, "GLFW {}", glfwGetVersionString());
}

Application::~Application() { glfwTerminate(); }

void Application::PumpMessages() { glfwPollEvents(); }

} // namespace Platform
