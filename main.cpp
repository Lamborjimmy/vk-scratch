#include <SDL.h>
#include <SDL_vulkan.h>
#include <vulkan/vulkan.h>

#include <iostream>
#include <vector>

// SDL needs main to have exactly this signature on Windows.
int main(int argc, char* argv[])
{
    (void)argc;
    (void)argv;

    if (SDL_Init(SDL_INIT_VIDEO) == -1) {
        std::cout << "SDL_Init failed: " << SDL_GetError() << "\n";
        SDL_Quit();
        return 1;
    }
    SDL_WindowFlags windowFlags = SDL_WINDOW_VULKAN;

    SDL_Window* window = SDL_CreateWindow("Vulkan", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1280, 720, windowFlags);

    if (!window) {
        std::cout << "SDL_CreateWindow failed: " << SDL_GetError() << "\n";
        SDL_Quit();
        return 1;
    }

    uint32_t extensionsCount;
    if (SDL_Vulkan_GetInstanceExtensions(window, &extensionsCount, nullptr) == SDL_FALSE) {
        std::cout << "SDL_Vulkan_GetInstanceExtensions failed: " << SDL_GetError() << "\n";
        SDL_Quit();
        return 1;
    }
    std::vector<const char*> extensions(extensionsCount);
    if (SDL_Vulkan_GetInstanceExtensions(window, &extensionsCount, extensions.data()) == SDL_FALSE) {
        std::cout << "SDL_Vulkan_GetInstanceExtensions failed: " << SDL_GetError() << "\n";
        SDL_Quit();
        return 1;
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

    VkInstance instance = VK_NULL_HANDLE;

    if (vkCreateInstance(&instanceInfo, nullptr, &instance) != VK_SUCCESS) {
        std::cout << "ERORR: Failed to create VkInstace" << std::endl;
        return 1;
    }
    std::cout << "Instance created" << std::endl;


    uint32_t gpuCount;
    if (vkEnumeratePhysicalDevices(instance, &gpuCount, nullptr) != VK_SUCCESS) {
        std::cout << "ERORR: Failed to get GPU count" << std::endl;
        return 1;
    }
    if (gpuCount == 0) {
        std::cout << "ERORR: GPU count is 0" << std::endl;
        return 1;
    }
    std::vector<VkPhysicalDevice> phyiscalDevices(gpuCount);
    if (vkEnumeratePhysicalDevices(instance, &gpuCount, phyiscalDevices.data()) != VK_SUCCESS) {
        std::cout << "ERORR: Failed to assign physical devices" << std::endl;
        return 1;
    }
    
    VkPhysicalDevice physicalDevice = phyiscalDevices[0];

    uint32_t familyPropertiesCount;
    vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, &familyPropertiesCount, nullptr);
    std::vector<VkQueueFamilyProperties> familyProperties(familyPropertiesCount);
    vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, &familyPropertiesCount, familyProperties.data());
    uint32_t queueFamilyIndex; 
    bool found = false;
    for (uint32_t i = 0; i < familyPropertiesCount; i++) {
        if (familyProperties[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) {
            queueFamilyIndex = i;
            found = true;
            break;
        }
    }
    if (!found) {
        std::cout << "ERORR: Did not find GPU family property" << std::endl;
        return 1;
    }
    
    float queuePriorities = 1.0f;
    VkDeviceQueueCreateInfo deviceQueueInfo = {};
    deviceQueueInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    deviceQueueInfo.queueFamilyIndex = queueFamilyIndex;
    deviceQueueInfo.queueCount = 1;
    deviceQueueInfo.pQueuePriorities = &queuePriorities;

    VkDeviceCreateInfo deviceInfo = {};
    deviceInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    deviceInfo.queueCreateInfoCount = 1;
    deviceInfo.pQueueCreateInfos = &deviceQueueInfo;
    VkDevice device = VK_NULL_HANDLE;
    if (vkCreateDevice(physicalDevice, &deviceInfo, nullptr, &device) != VK_SUCCESS) {
        std::cout << "ERORR: Failed to create VkDevice" << std::endl;
        return 1;
    }
    std::cout << "Device created" << std::endl;

    VkQueue queue = {};
    vkGetDeviceQueue(device, queueFamilyIndex, 0, &queue);



   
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

    vkDestroyDevice(device, nullptr);
    vkDestroyInstance(instance, nullptr);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
