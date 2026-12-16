#include <SDL.h>
#include <SDL_vulkan.h>
#include <vulkan/vulkan.h>

#include <iostream>
#include <vector>

struct VulkanContext {
    SDL_Window* window = nullptr;
    VkInstance instance = VK_NULL_HANDLE;
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;
    VkQueue queue = VK_NULL_HANDLE;
    uint32_t queueIndex = 0;
    VkSurfaceKHR surface = VK_NULL_HANDLE;
    VkSwapchainKHR swapchain = VK_NULL_HANDLE;
    VkFormat format = {};
    VkExtent2D extent = {};
    std::vector<VkImage> images;
};

bool createWindow(VulkanContext& context) {
    if (SDL_Init(SDL_INIT_VIDEO) == -1) {
        std::cout << "SDL_Init failed: " << SDL_GetError() << "\n";
        return false;
    }
    SDL_WindowFlags windowFlags = SDL_WINDOW_VULKAN;

    context.window = SDL_CreateWindow("Vulkan", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1280, 720, windowFlags);

    if (!context.window) {
        std::cout << "SDL_CreateWindow failed: " << SDL_GetError() << "\n";
        return false;
    }
    std::cout << "Window created." << std::endl;
    return true;
}
bool createInstance(VulkanContext& context) {
    uint32_t extensionsCount;
    if (SDL_Vulkan_GetInstanceExtensions(context.window, &extensionsCount, nullptr) == SDL_FALSE) {
        std::cout << "SDL_Vulkan_GetInstanceExtensions failed: " << SDL_GetError() << "\n";
        return false;
    }
    std::vector<const char*> extensions(extensionsCount);
    if (SDL_Vulkan_GetInstanceExtensions(context.window, &extensionsCount, extensions.data()) == SDL_FALSE) {
        std::cout << "SDL_Vulkan_GetInstanceExtensions failed: " << SDL_GetError() << "\n";
        return false;
    }
    std::vector<const char*> validationLayers = { "VK_LAYER_KHRONOS_validation" };
    VkApplicationInfo appInfo{};
    appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pApplicationName = "Vulkan Project";
    appInfo.apiVersion = VK_API_VERSION_1_3;
    VkInstanceCreateInfo instanceInfo{};
    instanceInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    instanceInfo.pApplicationInfo = &appInfo;
    instanceInfo.enabledExtensionCount = extensionsCount;
    instanceInfo.ppEnabledExtensionNames = extensions.data();
    instanceInfo.enabledLayerCount = 1;
    instanceInfo.ppEnabledLayerNames = validationLayers.data();

    if (vkCreateInstance(&instanceInfo, nullptr, &context.instance) != VK_SUCCESS) {
        std::cout << "ERROR: Failed to create VkInstace" << std::endl;
        return false;
    }
    std::cout << "Instance created." << std::endl;
    return true;
}
bool createSurface(VulkanContext& context) {
    if (!SDL_Vulkan_CreateSurface(context.window, context.instance, &context.surface)) {
        std::cout << "SDL_Vulkan_CreateSurface failed: " << SDL_GetError() << std::endl;
        return false;
    }
    std::cout << "Surface created." << std::endl;
    return true;
}
bool choosePhysicalDevice(VulkanContext& context) {
    uint32_t gpuCount;
    if (vkEnumeratePhysicalDevices(context.instance, &gpuCount, nullptr) != VK_SUCCESS) {
        std::cout << "ERROR: Failed to get GPU count" << std::endl;
        return false;
    }
    if (gpuCount == 0) {
        std::cout << "ERROR: GPU count is 0" << std::endl;
        return false;
    }
    std::vector<VkPhysicalDevice> phyiscalDevices(gpuCount);
    if (vkEnumeratePhysicalDevices(context.instance, &gpuCount, phyiscalDevices.data()) != VK_SUCCESS) {
        std::cout << "ERROR: Failed to assign physical devices" << std::endl;
        return false;
    }

    context.physicalDevice = phyiscalDevices[0];

    uint32_t familyPropertiesCount;
    vkGetPhysicalDeviceQueueFamilyProperties(context.physicalDevice, &familyPropertiesCount, nullptr);
    std::vector<VkQueueFamilyProperties> familyProperties(familyPropertiesCount);
    vkGetPhysicalDeviceQueueFamilyProperties(context.physicalDevice, &familyPropertiesCount, familyProperties.data());
    bool found = false;
    VkBool32 supportsSurface = VK_FALSE;
    for (uint32_t i = 0; i < familyPropertiesCount; i++) {
        vkGetPhysicalDeviceSurfaceSupportKHR(context.physicalDevice, i, context.surface, &supportsSurface);
        if (familyProperties[i].queueFlags & VK_QUEUE_GRAPHICS_BIT && supportsSurface) {
            context.queueIndex = i;
            found = true;
            break;
        }
    }
    if (!found) {
        std::cout << "ERROR: Did not find GPU family property" << std::endl;
        return false;
    }
    std::cout << "Graphics queue family: " << context.queueIndex << std::endl;
    return true;
}
bool createDevice(VulkanContext& context) {
    float queuePriorities = 1.0f;
    VkDeviceQueueCreateInfo deviceQueueInfo = {};
    deviceQueueInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    deviceQueueInfo.queueFamilyIndex = context.queueIndex;
    deviceQueueInfo.queueCount = 1;
    deviceQueueInfo.pQueuePriorities = &queuePriorities;

    std::vector<const char*> swapchainExtensions = { VK_KHR_SWAPCHAIN_EXTENSION_NAME };

    VkDeviceCreateInfo deviceInfo = {};
    deviceInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    deviceInfo.queueCreateInfoCount = 1;
    deviceInfo.pQueueCreateInfos = &deviceQueueInfo;
    deviceInfo.enabledExtensionCount = 1;
    deviceInfo.ppEnabledExtensionNames = swapchainExtensions.data();

    if (vkCreateDevice(context.physicalDevice, &deviceInfo, nullptr, &context.device) != VK_SUCCESS) {
        std::cout << "ERROR: Failed to create VkDevice" << std::endl;
        return false;
    }
    vkGetDeviceQueue(context.device, context.queueIndex, 0, &context.queue);
    std::cout << "Device created." << std::endl;
    return true;
}
bool createSwapchain(VulkanContext& context) {
    VkSurfaceCapabilitiesKHR surfaceCapabilities = {};

    if (vkGetPhysicalDeviceSurfaceCapabilitiesKHR(context.physicalDevice, context.surface, &surfaceCapabilities) != VK_SUCCESS) {
        std::cout << "ERROR: Failed to get GPU surface capabilities" << std::endl;
        return false;
    }

    uint32_t surfaceFormatCount;
    if (vkGetPhysicalDeviceSurfaceFormatsKHR(context.physicalDevice, context.surface, &surfaceFormatCount, nullptr) != VK_SUCCESS) {
        std::cout << "ERROR: Failed to get surface format count" << std::endl;
        return false;
    }
    std::vector<VkSurfaceFormatKHR> surfaceFormats(surfaceFormatCount);
    if (vkGetPhysicalDeviceSurfaceFormatsKHR(context.physicalDevice, context.surface, &surfaceFormatCount, surfaceFormats.data()) != VK_SUCCESS) {
        std::cout << "ERROR: Failed to get surface formats" << std::endl;
        return false;
    }
    VkSurfaceFormatKHR chosenFormat = surfaceFormats[0];
    for (const auto& item : surfaceFormats) {
        if (item.format == VK_FORMAT_B8G8R8A8_SRGB &&
            item.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
            chosenFormat = item;
            break;
        }
    }

    VkSwapchainCreateInfoKHR swapchainInfo = {};
    swapchainInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    swapchainInfo.surface = context.surface;
    swapchainInfo.minImageCount = surfaceCapabilities.minImageCount + 1;
    swapchainInfo.imageFormat = chosenFormat.format;
    swapchainInfo.imageColorSpace = chosenFormat.colorSpace;
    swapchainInfo.imageExtent = surfaceCapabilities.currentExtent;
    swapchainInfo.imageArrayLayers = 1;
    swapchainInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    swapchainInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    swapchainInfo.preTransform = surfaceCapabilities.currentTransform;
    swapchainInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    swapchainInfo.presentMode = VK_PRESENT_MODE_FIFO_KHR;
    swapchainInfo.clipped = VK_TRUE;

    context.format = chosenFormat.format;
    context.extent = surfaceCapabilities.currentExtent;

    if (vkCreateSwapchainKHR(context.device, &swapchainInfo, nullptr, &context.swapchain) != VK_SUCCESS) {
        std::cout << "ERROR: Failed to create swapchain" << std::endl;
        return false;
    }

    uint32_t swapchainImagesCount;
    if (vkGetSwapchainImagesKHR(context.device, context.swapchain, &swapchainImagesCount, nullptr) != VK_SUCCESS) {
        std::cout << "ERROR: Failed to get swapchain images count" << std::endl;
        return false;
    }
    context.images.resize(swapchainImagesCount);

    if (vkGetSwapchainImagesKHR(context.device, context.swapchain, &swapchainImagesCount, context.images.data()) != VK_SUCCESS) {
        std::cout << "ERROR: Failed to get swapchain images" << std::endl;
        return false;
    }
    std::cout << "Swapchain images: " << context.images.size() << std::endl;
    return true;
}
bool init(VulkanContext& context) {
    if (!createWindow(context)) return false;
    if (!createInstance(context)) return false;
    if (!createSurface(context)) return false;
    if (!choosePhysicalDevice(context)) return false;
    if (!createDevice(context)) return false;
    if (!createSwapchain(context)) return false;
    
    std::cout << "Vulkan initialized." << std::endl;
    return true;
}

void cleanup(VulkanContext& context) {
    if (context.device != VK_NULL_HANDLE) 
    {
        vkDestroySwapchainKHR(context.device, context.swapchain, nullptr);
    }
    vkDestroyDevice(context.device, nullptr);
    if (context.instance != VK_NULL_HANDLE) {
        vkDestroySurfaceKHR(context.instance, context.surface, nullptr);
    }
    vkDestroyInstance(context.instance, nullptr);
    SDL_DestroyWindow(context.window);
    SDL_Quit();
    std::cout << "Cleanup successful, quitting application." << std::endl;
}

int main(int argc, char* argv[])
{
    (void)argc;
    (void)argv;
    VulkanContext context;
    
    if (!init(context))
    {
        std::cout << "There was an error during initialization." << std::endl;
        cleanup(context);
        return 1;
    }
   
    bool isRunning = true;
    while (isRunning) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                isRunning = false;
            }
            if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_ESCAPE)
                    isRunning = false;
            }
        }
    }

    cleanup(context);
    return 0;
}
