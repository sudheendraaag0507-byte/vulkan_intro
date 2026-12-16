#include "vulkanStart.h"

vulkan_initiate::vulkan_initiate() {};

void::vulkan_initiate::vulkanInit() {
	createInstance();
	pickDevice();
}

void vulkan_initiate::pickDevice() {
	auto availableDevices = instance.enumeratePhysicalDevices();

	if (availableDevices.empty()) {
		throw std::runtime_error("NO PHYSICAL DEVICES FOUND!!!");
	}
	//need to check for other gpu's
	physicalDevice = availableDevices.front();

	//checking for version

	bool versionOfApi = (physicalDevice.getProperties().apiVersion >= vk::ApiVersion13);

	if (!versionOfApi) {
		throw std::runtime_error("The available version is old!");
	}

	//checking whether the required queue properties exist
	auto queueFamilyProperties = physicalDevice.getQueueFamilyProperties();
	std::vector<vk::QueueFlagBits> required_features = { vk::QueueFlagBits::eGraphics , vk::QueueFlagBits::eCompute , vk::QueueFlagBits::eTransfer} ; // this lists out all the required queue features
	bool supportedQueues = std::ranges::all_of(required_features,[&queueFamilyProperties](auto const& rf){ return std::ranges::any_of(queueFamilyProperties,[&rf](auto const& af){ return !!(rf & af.queueFlags);});});

	if (!supportedQueues) throw std::runtime_error("Required queue feature unavailable");

	//checking whether the required extensions present
	std::vector<const char*> requiredDeviceExtension = { vk::KHRSwapchainExtensionName }; // here that name carries the string in it
	auto availableDeviceExtensions = physicalDevice.enumerateDeviceExtensionProperties();

	bool supportsAllRequiredExtensions = std::ranges::all_of(requiredDeviceExtension,
															[&availableDeviceExtensions](auto const& requiredExtension) {
																return std::ranges::any_of(availableDeviceExtensions, [&requiredExtension](auto const& availableDeviceExtensions){
																			return strcmp(availableDeviceExtensions.extensionName, requiredExtension) == 0;
																		});														
														});
	if(!supportsAllRequiredExtensions) throw std::runtime_error("Insufficient extensions!");

	//checking for features

	auto features = physicalDevice.template getFeatures2<vk::PhysicalDeviceFeatures2,
		vk::PhysicalDeviceVulkan11Features,
		vk::PhysicalDeviceVulkan13Features,
		vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT>();

	bool supportsRequiredFeatures = features.template get<vk::PhysicalDeviceVulkan11Features>().shaderDrawParameters &&
		features.template get<vk::PhysicalDeviceVulkan13Features>().dynamicRendering &&
		features.template get<vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT>().extendedDynamicState;
	
	if(!supportsRequiredFeatures) throw std::runtime_error("inadequate features!");

}
void vulkan_initiate::createInstance() {
	constexpr vk::ApplicationInfo appInfo  
	{.pApplicationName = "vulkan_triangle", 
	 .applicationVersion = VK_MAKE_VERSION(1,0,0), 
	 .pEngineName = "vulakan_engine", 
	 .engineVersion = VK_MAKE_VERSION(1,0,0), 
	 .apiVersion = vk::ApiVersion14
	};

	if (enableValidationLayer) {
		auto availableLayers = context.enumerateInstanceLayerProperties();

		for (auto validationLayerIt = requiredLayers.begin(); validationLayerIt != requiredLayers.end(); validationLayerIt++) {
			auto found = false;
			for (auto const &availableLayerIt : availableLayers) {
				if(!strcmp(availableLayerIt.layerName, *validationLayerIt)){
					found = true;
					break;
				}
			}
			if(!found) throw std::runtime_error("the following layer is not found in this device:- " + std::string(*validationLayerIt));
		}
	}

	uint32_t glfwExtensionCount = 0 ;
	auto availableExtensions = context.enumerateInstanceExtensionProperties();
	auto ptToFirstExtension = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);
	std::vector requiredExtensions(ptToFirstExtension,ptToFirstExtension + glfwExtensionCount);

	for (auto validationLayerIt = requiredExtensions.begin(); validationLayerIt != requiredExtensions.end(); validationLayerIt++) {
		auto found = false;
		for (auto const& availableLayerIt : availableExtensions) {
			if (!strcmp(availableLayerIt.extensionName, *validationLayerIt)) {
				found = true;
				break;
			}
		}
		if(!found) throw std::runtime_error("the following extension is not found in this device:- " + std::string(*validationLayerIt));
	}

	vk::InstanceCreateInfo instanceInfo{
	 .pApplicationInfo = &appInfo,
	 .enabledLayerCount = static_cast<uint32_t>(requiredLayers.size()),
	 .ppEnabledLayerNames = requiredLayers.data(),
	 .enabledExtensionCount = glfwExtensionCount,
	 .ppEnabledExtensionNames = requiredExtensions.data()
	};

	instance = vk::raii::Instance(context,instanceInfo);
}
void::vulkan_initiate::renderLoop() {
	while (!glfwWindowShouldClose(window)) {
		glfwPollEvents();
	}
}

void::vulkan_initiate::clearBuffer() {

}

void::vulkan_initiate::windowInit() {
	glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
	glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

	window = glfwCreateWindow(WIDTH, HEIGHT, "VULKAN", nullptr, nullptr);
}