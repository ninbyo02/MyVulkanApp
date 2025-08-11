#include <android/log.h>
#include <android/native_activity.h>
#include <vulkan/vulkan.h>
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO,  "LAMI", __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "LAMI", __VA_ARGS__)

static void log_vulkan_devices() {
    VkInstance instance{};
    VkApplicationInfo appInfo{VK_STRUCTURE_TYPE_APPLICATION_INFO};
    appInfo.pApplicationName = "LamiVulkanCheck";
    appInfo.apiVersion = VK_API_VERSION_1_1;

    VkInstanceCreateInfo ci{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
    ci.pApplicationInfo = &appInfo;
    VkResult r = vkCreateInstance(&ci, nullptr, &instance);
    if (r != VK_SUCCESS) { LOGE("vkCreateInstance failed: %d", r); return; }

    uint32_t n = 0;
    vkEnumeratePhysicalDevices(instance, &n, nullptr);
    LOGI("Physical devices count = %u", n);
    if (n > 0) {
        std::vector<VkPhysicalDevice> devs(n);
        vkEnumeratePhysicalDevices(instance, &n, devs.data());
        for (uint32_t i=0;i<n;i++) {
            VkPhysicalDeviceProperties p{};
            vkGetPhysicalDeviceProperties(devs[i], &p);
            LOGI("GPU%u: vendor=0x%04x device=0x%04x name=%s api=%u.%u",
                 i, p.vendorID, p.deviceID, p.deviceName,
                 VK_VERSION_MAJOR(p.apiVersion), VK_VERSION_MINOR(p.apiVersion));
        }
    }
    vkDestroyInstance(instance, nullptr);
}

void android_main(struct android_app* app) {
    LOGI("android_main start");
    log_vulkan_devices();           // ★ ここで Adreno が見えるか確認
    LOGI("done");
}

