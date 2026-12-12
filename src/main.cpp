#include <vulkan/vulkan_core.h>
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include <cstdint>
#include <print>

int main() {
    if (glfwInit() != GLFW_TRUE) {
        std::println(stderr, "Failed to initialize GLFW");
        return 1;
    }

    std::uint32_t apiVersion = 0;
    if (vkEnumerateInstanceVersion(&apiVersion) != VK_SUCCESS) {
        std::println(stderr, "Failed to query the Vulkan instance version");
        glfwTerminate();
        return 1;
    }

    std::println("GLFW   {}", glfwGetVersionString());
    std::println("Vulkan {}.{}.{} (GLFW support: {})", VK_API_VERSION_MAJOR(apiVersion), VK_API_VERSION_MINOR(apiVersion), VK_API_VERSION_PATCH(apiVersion), glfwVulkanSupported() == GLFW_TRUE);
    std::println("GLM    {}", GLM_VERSION);

    glfwTerminate();
    return 0;
}
