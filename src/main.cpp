#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include "Core/Assert.h"
#include "Core/Log.h"
#include "Core/Timer.h"
#include "Core/Types.h"

HR_DEFINE_LOG_CATEGORY_STATIC(LogApp, Log);

int main() {
    Core::Stopwatch startupTimer;

    if (glfwInit() != GLFW_TRUE) {
        HR_LOG(LogApp, Error, "Failed to initialize GLFW");
        return 1;
    }

    uint32 apiVersion = 0;
    HR_VERIFY(vkEnumerateInstanceVersion(&apiVersion) == VK_SUCCESS);

    HR_LOG(LogApp, Display, "GLFW   {}", glfwGetVersionString());
    HR_LOG(LogApp, Display, "Vulkan {}.{}.{} (GLFW support: {})", VK_API_VERSION_MAJOR(apiVersion),
           VK_API_VERSION_MINOR(apiVersion), VK_API_VERSION_PATCH(apiVersion),
           glfwVulkanSupported() == GLFW_TRUE);
    HR_LOG(LogApp, Display, "GLM    {}", GLM_VERSION);

    glfwTerminate();

    HR_LOG(LogApp, Log, "Finished in {:.3f} ms", startupTimer.GetElapsedSeconds() * 1000.0);
    return 0;
}
