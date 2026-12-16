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
};


bool init(VulkanContext& context) {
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
    for (const auto& item : extensions) {
        std::cout << item << std::endl;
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
        std::cout << "ERORR: Failed to create VkInstace" << std::endl;
        return false;
    }
    std::cout << "Instance created" << std::endl;


    uint32_t gpuCount;
    if (vkEnumeratePhysicalDevices(context.instance, &gpuCount, nullptr) != VK_SUCCESS) {
        std::cout << "ERORR: Failed to get GPU count" << std::endl;
        return false;
    }
    if (gpuCount == 0) {
        std::cout << "ERORR: GPU count is 0" << std::endl;
        return false;
    }
    std::vector<VkPhysicalDevice> phyiscalDevices(gpuCount);
    if (vkEnumeratePhysicalDevices(context.instance, &gpuCount, phyiscalDevices.data()) != VK_SUCCESS) {
        std::cout << "ERORR: Failed to assign physical devices" << std::endl;
        return false;
    }

    context.physicalDevice = phyiscalDevices[0];

    uint32_t familyPropertiesCount;
    vkGetPhysicalDeviceQueueFamilyProperties(context.physicalDevice, &familyPropertiesCount, nullptr);
    std::vector<VkQueueFamilyProperties> familyProperties(familyPropertiesCount);
    vkGetPhysicalDeviceQueueFamilyProperties(context.physicalDevice, &familyPropertiesCount, familyProperties.data());
    bool found = false;
    for (uint32_t i = 0; i < familyPropertiesCount; i++) {
        if (familyProperties[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) {
            context.queueIndex = i;
            found = true;
            break;
        }
    }
    if (!found) {
        std::cout << "ERORR: Did not find GPU family property" << std::endl;
        return false;
    }

    float queuePriorities = 1.0f;
    VkDeviceQueueCreateInfo deviceQueueInfo = {};
    deviceQueueInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    deviceQueueInfo.queueFamilyIndex = context.queueIndex;
    deviceQueueInfo.queueCount = 1;
    deviceQueueInfo.pQueuePriorities = &queuePriorities;

    VkDeviceCreateInfo deviceInfo = {};
    deviceInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    deviceInfo.queueCreateInfoCount = 1;
    deviceInfo.pQueueCreateInfos = &deviceQueueInfo;

    if (vkCreateDevice(context.physicalDevice, &deviceInfo, nullptr, &context.device) != VK_SUCCESS) {
        std::cout << "ERORR: Failed to create VkDevice" << std::endl;
        return false;
    }
    std::cout << "Device created" << std::endl;
    vkGetDeviceQueue(context.device, context.queueIndex, 0, &context.queue);
    return true;
}

void cleanup(VulkanContext& context) {
    vkDestroyDevice(context.device, nullptr);
    vkDestroyInstance(context.instance, nullptr);
    SDL_DestroyWindow(context.window);
    SDL_Quit();
}

// SDL needs main to have exactly this signature on Windows.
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
