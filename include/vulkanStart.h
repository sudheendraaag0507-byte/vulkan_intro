#pragma once
#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS

#ifdef NDEBUG
constexpr bool enableValidationLayer = false;
#else 
constexpr bool enableValidationLayer = true;
#endif

#include "GLFWGuard.h"
#include "GLFW/glfw3.h"
#include <vulkan/vulkan_raii.hpp>
#include <ranges>
constexpr uint32_t WIDTH = 2000;
constexpr uint32_t HEIGHT = 2027;
 


inline const std::vector<const char*> requiredLayers = { "VK_LAYER_KHRONOS_validation" };

class vulkan_initiate {
public:
	vulkan_initiate();
	void run() {
		windowInit();
		vulkanInit();
		renderLoop();
		clearBuffer();
	}
private:
	GLFWGuard glfwGuard;
	GLFWwindow* window = nullptr;
	vk::raii::Instance instance = nullptr;
	vk::raii::Context context ;
	vk::raii::PhysicalDevice physicalDevice = nullptr;
	vk::raii::Device device = nullptr ;
	vk::raii::Queue graphicsQueue = nullptr ;

	void vulkanInit();
	void renderLoop();
	void clearBuffer();
	void windowInit();
	void createInstance();
	void pickDevice();
	void createLogicalDevice();
};

