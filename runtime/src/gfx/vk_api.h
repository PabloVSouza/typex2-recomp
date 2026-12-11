/* Vulkan for the runtime. Android and the standalone app link the Vulkan loader and call it.
 * The desktop libretro core (X2_VK_LOAD) links no Vulkan library: every entry point comes from
 * the frontend's vkGetInstanceProcAddr, so the core still loads on a computer without a Vulkan
 * driver (it draws with OpenGL there). */
#pragma once
#ifdef X2_VK_LOAD
#define VK_NO_PROTOTYPES
#endif
#include <stdbool.h>
#include <vulkan/vulkan.h>

#ifdef X2_VK_LOAD
/* every Vulkan function gfx_vk.c and platform_libretro.c call by name */
#define X2_VK_ENTRY_POINTS(X)                                                                                          \
    X(vkAcquireNextImageKHR) X(vkAllocateCommandBuffers) X(vkAllocateMemory) X(vkBeginCommandBuffer)                   \
    X(vkBindBufferMemory) X(vkBindImageMemory) X(vkCmdBindIndexBuffer) X(vkCmdBindPipeline)                            \
    X(vkCmdBindVertexBuffers) X(vkCmdBlitImage) X(vkCmdClearAttachments) X(vkCmdClearColorImage)                       \
    X(vkCmdCopyBufferToImage) X(vkCmdCopyImage) X(vkCmdCopyImageToBuffer) X(vkCmdDraw) X(vkCmdDrawIndexed)             \
    X(vkCmdPushConstants) X(vkCmdResetQueryPool) X(vkCmdSetBlendConstants) X(vkCmdSetScissor)                          \
    X(vkCmdSetStencilCompareMask) X(vkCmdSetStencilReference) X(vkCmdSetStencilWriteMask) X(vkCmdSetViewport)          \
    X(vkCmdWriteTimestamp) X(vkCreateBuffer) X(vkCreateCommandPool) X(vkCreateDescriptorSetLayout)                     \
    X(vkCreateDevice) X(vkCreateFence) X(vkCreateGraphicsPipelines) X(vkCreateImage) X(vkCreateImageView)              \
    X(vkCreateInstance) X(vkCreatePipelineCache) X(vkCreatePipelineLayout) X(vkCreateQueryPool)                        \
    X(vkCreateSampler) X(vkCreateSemaphore) X(vkCreateShaderModule) X(vkCreateSwapchainKHR) X(vkDestroyBuffer)         \
    X(vkDestroyCommandPool) X(vkDestroyDescriptorSetLayout) X(vkDestroyFence) X(vkDestroyImage)                        \
    X(vkDestroyImageView) X(vkDestroyInstance) X(vkDestroyPipeline) X(vkDestroyPipelineCache)                          \
    X(vkDestroyPipelineLayout) X(vkDestroyQueryPool) X(vkDestroySampler) X(vkDestroySemaphore)                         \
    X(vkDestroyShaderModule) X(vkDestroySwapchainKHR) X(vkDeviceWaitIdle) X(vkEndCommandBuffer)                        \
    X(vkEnumerateDeviceExtensionProperties) X(vkEnumerateInstanceLayerProperties) X(vkEnumeratePhysicalDevices)        \
    X(vkFreeCommandBuffers) X(vkFreeMemory) X(vkGetBufferMemoryRequirements) X(vkGetDeviceProcAddr)                    \
    X(vkGetDeviceQueue) X(vkGetImageMemoryRequirements) X(vkGetInstanceProcAddr) X(vkGetPhysicalDeviceFeatures2)       \
    X(vkGetPhysicalDeviceFormatProperties) X(vkGetPhysicalDeviceMemoryProperties) X(vkGetPhysicalDeviceProperties)     \
    X(vkGetPhysicalDeviceQueueFamilyProperties) X(vkGetPhysicalDeviceSurfaceCapabilitiesKHR)                           \
    X(vkGetPhysicalDeviceSurfaceFormatsKHR) X(vkGetPhysicalDeviceSurfacePresentModesKHR)                               \
    X(vkGetPhysicalDeviceSurfaceSupportKHR) X(vkGetPipelineCacheData) X(vkGetQueryPoolResults)                         \
    X(vkGetSwapchainImagesKHR) X(vkMapMemory) X(vkQueuePresentKHR) X(vkQueueSubmit) X(vkQueueWaitIdle)                 \
    X(vkResetCommandBuffer) X(vkResetFences) X(vkUnmapMemory) X(vkWaitForFences)

/* not exported: the frontend has its own functions of these names */
#ifdef _WIN32
#define X2_VK_HIDDEN
#else
#define X2_VK_HIDDEN __attribute__((visibility("hidden")))
#endif
#define X(f) extern X2_VK_HIDDEN PFN_##f f;
X2_VK_ENTRY_POINTS(X)
#undef X

/* Takes the entry points from the frontend's instance; false if a core one is missing. */
bool x2_vk_load(PFN_vkGetInstanceProcAddr gipa, VkInstance instance);
#endif
