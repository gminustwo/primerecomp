// Vulkan device, window, swapchain and presentation.
#ifdef __APPLE__
#include <dlfcn.h>
#endif
#include <dirent.h>
#ifdef _WIN32
#include <windows.h>  // (GlobalMemoryStatusEx: the free system memory, logged at start)
#endif
#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>
#include <math.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "../../paths.h"
#include "../../save_sync.h"
#include "../../settings.h"
#include "../../ui/menu.h"
#include "vk.h"
#include "../output_scale.h"
#include "../dlss.h"
#include "../fsr.h"
#include "../renderer.h"
#ifdef VKGL
#include "../gl/vkgl.h"
#endif

VkG g_vk;
static SDL_Window *window;
static atomic_bool ui_ready;
static VkDebugUtilsMessengerEXT messenger;
static size_t pc_saved_size;  // the pipeline cache's size as loaded / last saved (vk_pipeline_cache_save)
// exec.c: the shader record and pre-load
extern _Atomic uint64_t vk_last_build_ns;  // when a pipeline was last built (0: none yet)
extern atomic_bool vk_save_soon;           // pc_saver saves at its next look (the pre-load has finished)
void vk_shader_record_init(void);
void vk_preload_start(void);
void vk_preload_exit(void);
void texmods_init(void);        // texmods.c: Video tab "Texture mods"
void texmods_dump_frame(void);  // ("Dump textures": written between frames)

// ================================================================== instance / device
static VKAPI_ATTR VkBool32 VKAPI_CALL debug_cb(VkDebugUtilsMessageSeverityFlagBitsEXT sev, VkDebugUtilsMessageTypeFlagsEXT type,
                                               const VkDebugUtilsMessengerCallbackDataEXT *d, void *user) {
    (void)type, (void)user;
    static int n;
    if (sev >= VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT && n++ < 500) LOG("[vk] %s\n", d->pMessage);
    return VK_FALSE;
}

// LARECOMP_VK_VALIDATION=1: Khronos validation layer (MSYS2 package vulkan-validation-layers)
static void create_instance(void) {
    Uint32 n_sdl = 0;
    const char *const *sdl_ext = g_vk.gl ? NULL : SDL_Vulkan_GetInstanceExtensions(&n_sdl);
    const char *ext[24];
    uint32_t n_ext = 0;
    for (Uint32 i = 0; i < n_sdl && n_ext < 14; i++) ext[n_ext++] = sdl_ext[i];
    if (getenv("LARECOMP_VK_HEADLESS")) ext[n_ext++] = VK_EXT_HEADLESS_SURFACE_EXTENSION_NAME;
    VkInstanceCreateFlags flags = 0;
#ifdef __APPLE__
    {   // MoltenVK is a portability driver: the loader lists it only to instances that ask for those
        uint32_t n = 0;
        vkEnumerateInstanceExtensionProperties(NULL, &n, NULL);
        VkExtensionProperties *ie = calloc(n ? n : 1, sizeof *ie);
        vkEnumerateInstanceExtensionProperties(NULL, &n, ie);
        bool listed = false;  // (SDL may already ask for it)
        for (uint32_t i = 0; i < n_ext; i++) listed |= !strcmp(ext[i], VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME);
        for (uint32_t i = 0; i < n; i++)
            if (!strcmp(ie[i].extensionName, VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME)) {
                if (!listed) ext[n_ext++] = VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME;
                flags |= VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR;
            }
        free(ie);
    }
#endif
    {   // HDR swapchains (hdr.c): the colour spaces past sRGB
        uint32_t n = 0;
        vkEnumerateInstanceExtensionProperties(NULL, &n, NULL);
        VkExtensionProperties *ie = calloc(n ? n : 1, sizeof *ie);
        vkEnumerateInstanceExtensionProperties(NULL, &n, ie);
        for (uint32_t i = 0; i < n; i++)
            if (!strcmp(ie[i].extensionName, VK_EXT_SWAPCHAIN_COLOR_SPACE_EXTENSION_NAME) && n_ext < 14) {
                ext[n_ext++] = VK_EXT_SWAPCHAIN_COLOR_SPACE_EXTENSION_NAME;
                g_vk.colorspace_ext = true;
            }
        free(ie);
    }
    {   // NVIDIA DLSS (dlss.cpp): the instance extensions NGX asks for, the ones this loader offers
        const char *dl[8];
        uint32_t ndl = dlss_instance_extensions(dl, 8);
        uint32_t n = 0;
        vkEnumerateInstanceExtensionProperties(NULL, &n, NULL);
        VkExtensionProperties *ie = calloc(n ? n : 1, sizeof *ie);
        vkEnumerateInstanceExtensionProperties(NULL, &n, ie);
        for (uint32_t k = 0; k < ndl && n_ext < 20; k++) {
            bool have = false, listed = false;
            for (uint32_t i = 0; i < n; i++) have |= !strcmp(ie[i].extensionName, dl[k]);
            for (uint32_t i = 0; i < n_ext; i++) listed |= !strcmp(ext[i], dl[k]);
            if (have && !listed) ext[n_ext++] = dl[k];
        }
        free(ie);
    }
    bool validate = getenv("LARECOMP_VK_VALIDATION") != NULL;
    if (validate) ext[n_ext++] = VK_EXT_DEBUG_UTILS_EXTENSION_NAME;
    const char *layers[] = {"VK_LAYER_KHRONOS_validation"};
    // (the newest the loader knows, up to 1.3: a Vulkan 1.1 / 1.2 driver's own loader may predate 1.3 - compat.c)
    uint32_t loader = VK_API_VERSION_1_0;
    PFN_vkEnumerateInstanceVersion eiv = (PFN_vkEnumerateInstanceVersion)vkGetInstanceProcAddr(NULL, "vkEnumerateInstanceVersion");
    if (eiv) eiv(&loader);
    if (loader < VK_API_VERSION_1_1) FATAL("the Vulkan loader is version 1.0: Reprimed needs Vulkan 1.1 or newer (update the GPU driver)\n");
    g_vk.api = loader < VK_API_VERSION_1_3 ? VK_MAKE_API_VERSION(0, 1, VK_API_VERSION_MINOR(loader), 0) : VK_API_VERSION_1_3;
    VkApplicationInfo app = {.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO, .pApplicationName = "Reprimed",
                             .pEngineName = "Reprimed", .apiVersion = g_vk.api};
    VkInstanceCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO, .flags = flags, .pApplicationInfo = &app,
                               .enabledExtensionCount = n_ext, .ppEnabledExtensionNames = ext,
                               .enabledLayerCount = validate ? 1 : 0, .ppEnabledLayerNames = layers};
    VkResult r = vkCreateInstance(&ci, NULL, &g_vk.inst);
    if (r != VK_SUCCESS && validate) {
        LOG("[vk] validation layer unavailable (%d); continuing without\n", r);
        ci.enabledLayerCount = 0;
        ci.enabledExtensionCount--;
        validate = false;
        r = vkCreateInstance(&ci, NULL, &g_vk.inst);
    }
    if (r != VK_SUCCESS) FATAL("vkCreateInstance: %d (is a Vulkan driver installed?)\n", r);
#ifdef VKGL
    vkfn_load_instance(g_vk.inst);
#endif
    if (validate) {
        PFN_vkCreateDebugUtilsMessengerEXT f =
            (PFN_vkCreateDebugUtilsMessengerEXT)vkGetInstanceProcAddr(g_vk.inst, "vkCreateDebugUtilsMessengerEXT");
        VkDebugUtilsMessengerCreateInfoEXT mi = {
            .sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT,
            .messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT,
            .messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
                           VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT,
            .pfnUserCallback = debug_cb};
        if (f) f(g_vk.inst, &mi, NULL, &messenger);
    }
}

static bool has_ext(VkExtensionProperties *e, uint32_t n, const char *name) {
    for (uint32_t i = 0; i < n; i++) if (!strcmp(e[i].extensionName, name)) return true;
    return false;
}

static bool dev_has_ext(VkPhysicalDevice pd, const char *name) {
    uint32_t n = 0;
    vkEnumerateDeviceExtensionProperties(pd, NULL, &n, NULL);
    VkExtensionProperties *e = calloc(n ? n : 1, sizeof *e);
    vkEnumerateDeviceExtensionProperties(pd, NULL, &n, e);
    bool has = has_ext(e, n, name);
    free(e);
    return has;
}

// Discrete GPU first (LARECOMP_GPU=<index> picks one), then the newest Vulkan (1.1 at least: older ones through
// compat.c); needs a queue that can present. LARECOMP_VK_API=1.1|1.2: use it at that version (a test of compat.c).
static void pick_device(void) {
    uint32_t n = 0;
    vkEnumeratePhysicalDevices(g_vk.inst, &n, NULL);
    if (!n) FATAL("no Vulkan device\n");
    VkPhysicalDevice *pd = calloc(n, sizeof *pd);
    vkEnumeratePhysicalDevices(g_vk.inst, &n, pd);
    int want = getenv("LARECOMP_GPU") ? atoi(getenv("LARECOMP_GPU")) : -1, best = -1, best_score = -1;
    for (uint32_t i = 0; i < n; i++) {
        VkPhysicalDeviceProperties p;
        vkGetPhysicalDeviceProperties(pd[i], &p);
        LOG("[vk] gpu %u: %s (api %u.%u.%u)\n", i, p.deviceName, VK_API_VERSION_MAJOR(p.apiVersion),
            VK_API_VERSION_MINOR(p.apiVersion), VK_API_VERSION_PATCH(p.apiVersion));
        if (p.apiVersion < VK_API_VERSION_1_1) continue;
        int score = p.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU ? 30 : p.deviceType == VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU ? 20 : 10;
        score += (int)VK_API_VERSION_MINOR(p.apiVersion > VK_API_VERSION_1_3 ? VK_API_VERSION_1_3 : p.apiVersion);
        if ((int)i == want) score = 1000;
        if (score > best_score) { best_score = score; best = (int)i; }
    }
    if (best < 0) FATAL("no Vulkan 1.1 device (update the GPU driver)\n");
    g_vk.phys = pd[best];
    free(pd);
    vkGetPhysicalDeviceProperties(g_vk.phys, &g_vk.props);
    {   // the version it's used at: the device's, the instance's and the test cap's lowest
        uint32_t v = g_vk.props.apiVersion;
        v = VK_MAKE_API_VERSION(0, 1, VK_API_VERSION_MINOR(v) < 3 ? VK_API_VERSION_MINOR(v) : 3, 0);
        if (v < g_vk.api) g_vk.api = v;
        const char *cap = getenv("LARECOMP_VK_API");
        if (cap && !strcmp(cap, "1.1")) g_vk.api = VK_API_VERSION_1_1;
        else if (cap && !strcmp(cap, "1.2") && g_vk.api > VK_API_VERSION_1_2) g_vk.api = VK_API_VERSION_1_2;
    }
    {   // (Mesa's llvmpipe: 2 GB, less than the guest heap the renderer imports in one piece - exec.c gmem_info)
        bool m4ok = g_vk.api >= VK_API_VERSION_1_3 || dev_has_ext(g_vk.phys, VK_KHR_MAINTENANCE_4_EXTENSION_NAME);
        VkPhysicalDeviceMaintenance4Properties m4 = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_4_PROPERTIES,
                                                     .maxBufferSize = UINT64_MAX};
        VkPhysicalDeviceMaintenance3Properties m3 = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_3_PROPERTIES,
                                                     .pNext = m4ok ? &m4 : NULL};
        VkPhysicalDeviceProperties2 p2 = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2, .pNext = &m3};
        vkGetPhysicalDeviceProperties2(g_vk.phys, &p2);
        g_vk.max_alloc = m3.maxMemoryAllocationSize < m4.maxBufferSize ? m3.maxMemoryAllocationSize : m4.maxBufferSize;
        // ... and the most a shader may read of one storage buffer, as the heap window is bound: 4 GB on NVIDIA, whose
        // largest allocation on Windows is larger: with Game memory at 8 GB the window was 6 GB there, past that range
        // (issue #188).
        uint64_t ssbo = p2.properties.limits.maxStorageBufferRange;
        if (ssbo && ssbo < g_vk.max_alloc) g_vk.max_alloc = ssbo;
        const char *e = getenv("LARECOMP_VK_MAX_ALLOC_MB");  // (test: a smaller device's limit - AMD's Windows driver: 2048)
        if (e && atoi(e) > 0 && ((uint64_t)atoi(e) << 20) < g_vk.max_alloc) g_vk.max_alloc = (uint64_t)atoi(e) << 20;
    }
    uint32_t nq = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(g_vk.phys, &nq, NULL);
    VkQueueFamilyProperties *qp = calloc(nq, sizeof *qp);
    vkGetPhysicalDeviceQueueFamilyProperties(g_vk.phys, &nq, qp);
    g_vk.qfam = UINT32_MAX;
    for (uint32_t i = 0; i < nq; i++) {
        VkBool32 present = VK_FALSE;
        vkGetPhysicalDeviceSurfaceSupportKHR(g_vk.phys, i, g_vk.surface, &present);
        if ((qp[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) && (qp[i].queueFlags & VK_QUEUE_COMPUTE_BIT) && present) {
            g_vk.qfam = i;
            g_vk.qsparse = (qp[i].queueFlags & VK_QUEUE_SPARSE_BINDING_BIT) != 0;
            break;
        }
    }
    free(qp);
    if (g_vk.qfam == UINT32_MAX) FATAL("no graphics+present queue\n");
    LOG("[vk] using %s\n", g_vk.props.deviceName);
    {   // The driver's own version number (issue #131's Intel driver logged only "Intel driver"): each vendor packs it
        // its own way - NVIDIA 10.8.8.6 bits (610.88), Intel's Windows driver its build (31.0.101.2135 -> 101.2135),
        // the rest (Mesa, AMD) Vulkan's major.minor.patch
        uint32_t v = g_vk.props.driverVersion, vendor = g_vk.props.vendorID;
        char ver[48];
        if (vendor == 0x10de) snprintf(ver, sizeof ver, "%u.%02u", v >> 22, (v >> 14) & 0xff);
#ifdef _WIN32
        else if (vendor == 0x8086) snprintf(ver, sizeof ver, "%u.%u", v >> 14, v & 0x3fff);
#endif
        else snprintf(ver, sizeof ver, "%u.%u.%u", VK_API_VERSION_MAJOR(v), VK_API_VERSION_MINOR(v), VK_API_VERSION_PATCH(v));
        LOG("[vk] driver version %s (vendor %04x, device %04x)\n", ver, vendor, g_vk.props.deviceID);
    }
    if (g_vk.api >= VK_API_VERSION_1_2 || dev_has_ext(g_vk.phys, VK_KHR_DRIVER_PROPERTIES_EXTENSION_NAME)) {
        // (and its driver: Mesa's version for RADV, which differs per GPU generation - issue #53's map on RDNA 3 and 4)
        VkPhysicalDeviceDriverProperties dp = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DRIVER_PROPERTIES};
        VkPhysicalDeviceProperties2 p2 = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2, .pNext = &dp};
        vkGetPhysicalDeviceProperties2(g_vk.phys, &p2);
        LOG("[vk] driver %s: %s\n", dp.driverName, dp.driverInfo);
        // (RADV names the chip: "(RADV NAVI33)", "(RADV GFX1201)"; RDNA 2 is NAVI2x / VANGOGH, RDNA 4 GFX12xx. The RDNA 3
        // APUs were "GFX1103_R1", "GFX1150"...; newer Mesa calls them by code name: PHOENIX (the 780M: ROG Ally),
        // STRIX1 (the 890M: "(RADV STRIX1)" with Mesa 26.3.1, where the glow's dark blocks of issue #155 came back -
        // issues #179 and #189), STRIX_HALO, KRACKAN1.)
        const char *n = g_vk.props.deviceName;
        bool rdna3 = strstr(n, "NAVI3") || strstr(n, "GFX11") || strstr(n, "PHOENIX") || strstr(n, "STRIX") || strstr(n, "KRACKAN");
        if (dp.driverID == VK_DRIVER_ID_MESA_RADV)
            g_vk.radv_rdna = (strstr(n, "NAVI4") || strstr(n, "GFX12")) ? 4 : rdna3 ? 3 : 0;
    }
}

// The GPU in use, by its driver's name for it ("" before the device is chosen): the bug report's setup (runtime/report.c)
const char *vk_gpu_name(void) { return g_vk.props.deviceName; }

// The graphics API in use, for the Video tab: "Vulkan 1.3" (and what runs another way: compat.c), or "OpenGL"
const char *vk_api_status(void) {
    static char s[300];
    if (g_vk.gl) snprintf(s, sizeof s, "OpenGL");
    else {
        const char *c = vk_compat_summary();
        snprintf(s, sizeof s, "Vulkan %u.%u%s%s%s", VK_API_VERSION_MAJOR(g_vk.api), VK_API_VERSION_MINOR(g_vk.api),
                 *c ? " (" : "", c, *c ? ")" : "");
    }
    return s;
}

static bool g_fault_ext;
// After VK_ERROR_DEVICE_LOST: the last GPU operations and what the driver says faulted (VK_EXT_device_fault), into the log.
void vk_device_fault_report(void) {
    extern void vk_devlost_dump(void);  // (exec.c)
    static int once;
    if (once++) return;
    vk_devlost_dump();
    if (!g_fault_ext) return;
    PFN_vkGetDeviceFaultInfoEXT get = (PFN_vkGetDeviceFaultInfoEXT)vkGetDeviceProcAddr(g_vk.dev, "vkGetDeviceFaultInfoEXT");
    if (!get) return;
    VkDeviceFaultCountsEXT c = {.sType = VK_STRUCTURE_TYPE_DEVICE_FAULT_COUNTS_EXT};
    if (get(g_vk.dev, &c, NULL) != VK_SUCCESS) { LOG("[vk] device fault: no info\n"); return; }
    VkDeviceFaultAddressInfoEXT addr[16];
    VkDeviceFaultVendorInfoEXT vend[16];
    if (c.addressInfoCount > 16) c.addressInfoCount = 16;
    if (c.vendorInfoCount > 16) c.vendorInfoCount = 16;
    c.vendorBinarySize = 0;
    VkDeviceFaultInfoEXT info = {.sType = VK_STRUCTURE_TYPE_DEVICE_FAULT_INFO_EXT, .pAddressInfos = addr, .pVendorInfos = vend};
    if (get(g_vk.dev, &c, &info) != VK_SUCCESS && 0) return;
    LOG("[vk] device fault: %s\n", info.description);
    static const char *const kind[] = {"none", "read invalid", "write invalid", "execute invalid", "ip unknown", "ip invalid", "ip valid"};
    for (uint32_t i = 0; i < c.addressInfoCount; i++)
        LOG("[vk]   address %s %#llx (precision %#llx)\n", addr[i].addressType < 7 ? kind[addr[i].addressType] : "?",
            (unsigned long long)addr[i].reportedAddress, (unsigned long long)addr[i].addressPrecision);
    for (uint32_t i = 0; i < c.vendorInfoCount; i++)
        LOG("[vk]   vendor: %s (code %#llx data %#llx)\n", vend[i].description, (unsigned long long)vend[i].vendorFaultCode,
            (unsigned long long)vend[i].vendorFaultData);
}

// ---- Memory blocks made ahead (issue #160: the stutter at a new room's door on a Steam Deck)
// On a GPU that shares the system's memory the driver clears what it hands out: a 32 MB block took 12 to 25 ms of the
// render thread, and a door needs two to four. So a thread keeps a few of each kind the game has been using, and the
// allocator (its vkAllocateMemory is spare_allocate) takes one of those. They're made again once no block was needed for
// a while, so the thread doesn't work against the very frames it's for; with little memory left none are, and one that
// can't be had otherwise frees them. LARECOMP_SPARE_BLOCKS=<n>: that many, on any GPU; 0: none.
static struct {
    VkDeviceMemory mem[VK_MAX_MEMORY_TYPES][8];
    int n[VK_MAX_MEMORY_TYPES], asked[VK_MAX_MEMORY_TYPES];
    int keep;
    VkDeviceSize size;
    uint64_t last;  // when a block was last asked for
} spare;
static pthread_mutex_t spare_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t spare_asked = PTHREAD_COND_INITIALIZER;

static VKAPI_ATTR VkResult VKAPI_CALL spare_allocate(VkDevice dev, const VkMemoryAllocateInfo *ai,
                                                     const VkAllocationCallbacks *cb, VkDeviceMemory *mem) {
    if (ai->allocationSize == spare.size && !ai->pNext) {
        uint32_t t = ai->memoryTypeIndex;
        pthread_mutex_lock(&spare_lock);
        spare.last = SDL_GetTicksNS();
        spare.asked[t]++;
        bool got = spare.n[t] > 0;
        if (got) *mem = spare.mem[t][--spare.n[t]];
        pthread_cond_signal(&spare_asked);
        pthread_mutex_unlock(&spare_lock);
        if (got) return VK_SUCCESS;
    }
    VkResult r = vkAllocateMemory(dev, ai, cb, mem);
    if (r != VK_ERROR_OUT_OF_DEVICE_MEMORY && r != VK_ERROR_OUT_OF_HOST_MEMORY) return r;
    pthread_mutex_lock(&spare_lock);
    spare.keep = 0;
    for (int t = 0; t < VK_MAX_MEMORY_TYPES; t++)
        while (spare.n[t]) vkFreeMemory(dev, spare.mem[t][--spare.n[t]], NULL);
    pthread_mutex_unlock(&spare_lock);
    return vkAllocateMemory(dev, ai, cb, mem);
}

static void *spare_thread(void *arg) {
    (void)arg;
    const VkPhysicalDeviceMemoryProperties *mp;
    vmaGetMemoryProperties(g_vk.vma, &mp);
    pthread_mutex_lock(&spare_lock);
    for (;;) {
        int t = 0;  // (a kind asked for more than once that's short of its spares)
        while (t < (int)mp->memoryTypeCount && !(spare.asked[t] > 1 && spare.n[t] < spare.keep)) t++;
        if (t == (int)mp->memoryTypeCount) { pthread_cond_wait(&spare_asked, &spare_lock); continue; }
        uint64_t quiet = SDL_GetTicksNS() - spare.last;
        pthread_mutex_unlock(&spare_lock);
        bool wait = quiet < 300000000ull;
        VkDeviceMemory m = VK_NULL_HANDLE;
        if (!wait) {
            VmaBudget bud[VK_MAX_MEMORY_HEAPS];
            vmaGetHeapBudgets(g_vk.vma, bud);
            const VmaBudget *h = &bud[mp->memoryTypes[t].heapIndex];
            VkMemoryAllocateInfo ai = {.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO, .allocationSize = spare.size, .memoryTypeIndex = (uint32_t)t};
            if (h->usage + 16 * spare.size > h->budget || vkAllocateMemory(g_vk.dev, &ai, NULL, &m) != VK_SUCCESS) wait = true;
        }
        if (wait) SDL_Delay(100);
        pthread_mutex_lock(&spare_lock);
        if (!m) continue;
        if (spare.n[t] < spare.keep) spare.mem[t][spare.n[t]++] = m;
        else vkFreeMemory(g_vk.dev, m, NULL);  // (no more of them: memory ran out meanwhile)
    }
    return NULL;
}

static void create_device(void) {
    uint32_t ne = 0;
    vkEnumerateDeviceExtensionProperties(g_vk.phys, NULL, &ne, NULL);
    VkExtensionProperties *ep = calloc(ne, sizeof *ep);
    vkEnumerateDeviceExtensionProperties(g_vk.phys, NULL, &ne, ep);
    const char *ext[48];
    uint32_t n_ext = 0;
    bool v13 = g_vk.api >= VK_API_VERSION_1_3, v12 = g_vk.api >= VK_API_VERSION_1_2;
    // LARECOMP_VK_COMPAT=all, or any of rendering,sync2,eds,timeline: those parts done compat.c's way even where the
    // device has them (a test of the Vulkan 1.1 / 1.2 paths on a newer GPU)
    const char *co = getenv("LARECOMP_VK_COMPAT");
#define COMPAT_OFF(w) (co && (!strcmp(co, "all") || strstr(co, w)))
    ext[n_ext++] = VK_KHR_SWAPCHAIN_EXTENSION_NAME;
    g_vk.custom_border = has_ext(ep, ne, VK_EXT_CUSTOM_BORDER_COLOR_EXTENSION_NAME);
    if (g_vk.custom_border) ext[n_ext++] = VK_EXT_CUSTOM_BORDER_COLOR_EXTENSION_NAME;
    g_vk.divisor = has_ext(ep, ne, VK_EXT_VERTEX_ATTRIBUTE_DIVISOR_EXTENSION_NAME);
    if (g_vk.divisor) ext[n_ext++] = VK_EXT_VERTEX_ATTRIBUTE_DIVISOR_EXTENSION_NAME;
    g_vk.host_import = has_ext(ep, ne, VK_EXT_EXTERNAL_MEMORY_HOST_EXTENSION_NAME);  // guest heap as a GPU buffer (exec.c)
    if (g_vk.host_import) ext[n_ext++] = VK_EXT_EXTERNAL_MEMORY_HOST_EXTENSION_NAME;
    // (the allocator: the driver's own count of this process' video memory and the budget it allows - other programs'
    // use taken off - instead of its own estimate, 80% of each heap: the vertex cache leaves room by it, exec.c)
    bool budget_ext = has_ext(ep, ne, VK_EXT_MEMORY_BUDGET_EXTENSION_NAME);
    if (budget_ext) ext[n_ext++] = VK_EXT_MEMORY_BUDGET_EXTENSION_NAME;
    bool fault = has_ext(ep, ne, VK_EXT_DEVICE_FAULT_EXTENSION_NAME);  // device-lost diagnostics (vk_device_fault_report)
    if (fault) ext[n_ext++] = VK_EXT_DEVICE_FAULT_EXTENSION_NAME;
    g_fault_ext = fault;
#ifdef VK_KHR_portability_subset
    // (MoltenVK) a device that offers it must have it enabled; its features are all asked for as offered
    bool portability = has_ext(ep, ne, VK_KHR_PORTABILITY_SUBSET_EXTENSION_NAME);
    if (portability) ext[n_ext++] = VK_KHR_PORTABILITY_SUBSET_EXTENSION_NAME;
    VkPhysicalDevicePortabilitySubsetFeaturesKHR port = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PORTABILITY_SUBSET_FEATURES_KHR};
#endif

    // features the backend relies on (all present on current desktop drivers)
    VkPhysicalDeviceVulkan13Features have13 = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES};
    VkPhysicalDeviceVulkan12Features have12 = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES,
                                               .pNext = v13 ? &have13 : NULL};
    VkPhysicalDeviceVulkan11Features have11 = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES, .pNext = &have12};
    VkPhysicalDeviceFeatures2 have = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2, .pNext = v12 ? (void *)&have11 : NULL};
    // Vulkan 1.1 / 1.2 devices (compat.c): the 1.2 / 1.3 parts the backend uses, as extensions where offered
    bool x_dr = !v13 && !COMPAT_OFF("rendering") && has_ext(ep, ne, VK_KHR_DYNAMIC_RENDERING_EXTENSION_NAME) &&
                has_ext(ep, ne, VK_KHR_DEPTH_STENCIL_RESOLVE_EXTENSION_NAME) && has_ext(ep, ne, VK_KHR_CREATE_RENDERPASS_2_EXTENSION_NAME);
    bool x_s2 = !v13 && !COMPAT_OFF("sync2") && has_ext(ep, ne, VK_KHR_SYNCHRONIZATION_2_EXTENSION_NAME);
    bool x_eds = !v13 && !COMPAT_OFF("eds") && has_ext(ep, ne, VK_EXT_EXTENDED_DYNAMIC_STATE_EXTENSION_NAME) &&
                 has_ext(ep, ne, VK_EXT_EXTENDED_DYNAMIC_STATE_2_EXTENSION_NAME);
    bool x_tl = !v12 && !COMPAT_OFF("timeline") && has_ext(ep, ne, VK_KHR_TIMELINE_SEMAPHORE_EXTENSION_NAME);
    bool x_di = !v12 && has_ext(ep, ne, VK_EXT_DESCRIPTOR_INDEXING_EXTENSION_NAME);
    bool x_layer = !v12 && has_ext(ep, ne, VK_EXT_SHADER_VIEWPORT_INDEX_LAYER_EXTENSION_NAME);
    bool x_mce = !v12 && has_ext(ep, ne, VK_KHR_SAMPLER_MIRROR_CLAMP_TO_EDGE_EXTENSION_NAME);
    bool x_dm = !v13 && has_ext(ep, ne, VK_EXT_SHADER_DEMOTE_TO_HELPER_INVOCATION_EXTENSION_NAME);
    VkPhysicalDeviceShaderDemoteToHelperInvocationFeatures h_dm = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_DEMOTE_TO_HELPER_INVOCATION_FEATURES};
    VkPhysicalDeviceDynamicRenderingFeatures h_dr = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DYNAMIC_RENDERING_FEATURES};
    VkPhysicalDeviceSynchronization2Features h_s2 = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SYNCHRONIZATION_2_FEATURES};
    VkPhysicalDeviceExtendedDynamicStateFeaturesEXT h_e1 = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_FEATURES_EXT};
    VkPhysicalDeviceExtendedDynamicState2FeaturesEXT h_e2 = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_2_FEATURES_EXT};
    VkPhysicalDeviceTimelineSemaphoreFeatures h_tl = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TIMELINE_SEMAPHORE_FEATURES};
    VkPhysicalDeviceDescriptorIndexingFeatures h_di = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_INDEXING_FEATURES};
    VkPhysicalDevice16BitStorageFeatures h_16 = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_16BIT_STORAGE_FEATURES};
#define HAVE_CHAIN(s) ((s).pNext = have.pNext, have.pNext = &(s))
    if (x_dr) HAVE_CHAIN(h_dr);
    if (x_s2) HAVE_CHAIN(h_s2);
    if (x_eds) HAVE_CHAIN(h_e1), HAVE_CHAIN(h_e2);
    if (x_tl) HAVE_CHAIN(h_tl);
    if (x_di) HAVE_CHAIN(h_di);
    if (x_dm) HAVE_CHAIN(h_dm);
    if (!v12) HAVE_CHAIN(h_16);
    // AMD FSR 3 / 4 (fsr.cpp): what the shaders of AMD's runtime use, where the GPU has it - asked for only when the
    // runtime is next to the executable (FSR 4's shaders: 16-bit types, the Vulkan memory model, compute shader
    // derivatives; its ML models: integer dot products, cooperative matrices, 8-bit floats on the GPUs that have them).
    // (Vulkan 1.3 devices only, as DLSS below)
    bool fsr_feat = v13 && !g_vk.gl && fsr_wants_device_features();
#ifdef VK_KHR_compute_shader_derivatives
    VkPhysicalDeviceComputeShaderDerivativesFeaturesKHR have_deriv = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COMPUTE_SHADER_DERIVATIVES_FEATURES_KHR};
    bool fsr_deriv = fsr_feat && has_ext(ep, ne, VK_KHR_COMPUTE_SHADER_DERIVATIVES_EXTENSION_NAME);
    if (fsr_deriv) have_deriv.pNext = have13.pNext, have13.pNext = &have_deriv;
#endif
#ifdef VK_KHR_cooperative_matrix
    VkPhysicalDeviceCooperativeMatrixFeaturesKHR have_coop = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_FEATURES_KHR};
    bool fsr_coop = fsr_feat && has_ext(ep, ne, VK_KHR_COOPERATIVE_MATRIX_EXTENSION_NAME);
    if (fsr_coop) have_coop.pNext = have13.pNext, have13.pNext = &have_coop;
#endif
#ifdef VK_EXT_shader_float8
    VkPhysicalDeviceShaderFloat8FeaturesEXT have_fp8 = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_FLOAT8_FEATURES_EXT};
    bool fsr_fp8 = fsr_feat && has_ext(ep, ne, VK_EXT_SHADER_FLOAT8_EXTENSION_NAME);
    if (fsr_fp8) have_fp8.pNext = have13.pNext, have13.pNext = &have_fp8;
#endif
#ifdef VK_KHR_portability_subset
    if (portability && v12) port.pNext = have12.pNext, have12.pNext = &port;
    else if (portability) HAVE_CHAIN(port);
#endif
#undef HAVE_CHAIN
    vkGetPhysicalDeviceFeatures2(g_vk.phys, &have);
    // the guest heap as dma-bufs bound into one sparse buffer (Linux: exec.c gmem_import_dmabuf, platform/linux.c)
    g_vk.dmabuf_import = have.features.sparseBinding && g_vk.qsparse &&
                         has_ext(ep, ne, VK_KHR_EXTERNAL_MEMORY_FD_EXTENSION_NAME) &&
                         has_ext(ep, ne, VK_EXT_EXTERNAL_MEMORY_DMA_BUF_EXTENSION_NAME);
    if (g_vk.dmabuf_import) {
        ext[n_ext++] = VK_KHR_EXTERNAL_MEMORY_FD_EXTENSION_NAME;
        ext[n_ext++] = VK_EXT_EXTERNAL_MEMORY_DMA_BUF_EXTENSION_NAME;
    }
    // NVIDIA DLSS (dlss.cpp): the device extensions NGX asks for; DLSS is left out when this GPU lacks one of them
    bool dlss_exts = false;
    if (v13 && !g_vk.gl) {
        const char *dl[12];
        uint32_t ndl = dlss_device_extensions(g_vk.inst, g_vk.phys, dl, 12);
        bool all = ndl > 0;
        for (uint32_t k = 0; k < ndl; k++) all &= has_ext(ep, ne, dl[k]);
        if (all && n_ext + ndl <= 24) {
            for (uint32_t k = 0; k < ndl; k++) {
                bool listed = false;
                for (uint32_t i = 0; i < n_ext; i++) listed |= !strcmp(ext[i], dl[k]);
                if (!listed) ext[n_ext++] = dl[k];
            }
            dlss_exts = true;
        } else if (ndl) LOG("[dlss] the GPU lacks Vulkan extensions NGX needs: DLSS stays off\n");
    }
    free(ep);
#ifdef __ANDROID__
    g_vk.address = v13 && have12.bufferDeviceAddress;  // (the guest heap by its device address: exec.c vk_heap_share)
#endif
    g_vk.no_int64 = !have.features.shaderInt64 || getenv("LARECOMP_VK_NO_INT64");  // (the variable: a test on a GPU that has it)
    g_vk.lean_pipes = g_vk.props.vendorID == 0x5143 || getenv("LARECOMP_VK_LEAN_PIPES");
    g_vk.flat_stacks = g_vk.props.vendorID == 0x5143 || getenv("LARECOMP_VK_FLAT_STACKS");  // (Qualcomm; the variable: a test elsewhere)
    // gl_Layer from vertex shaders (exec.c: passthrough geometry shaders that only pick the layer)
    g_vk.output_layer = v12 ? have12.shaderOutputLayer && have12.shaderOutputViewportIndex : x_layer;
    g_vk.tex_nonuniform = v12 ? have12.shaderSampledImageArrayNonUniformIndexing : x_di && h_di.shaderSampledImageArrayNonUniformIndexing;
    // what compat.c does another way where it's missing (vk.h)
    g_vk.dyn_rendering = v13 ? !COMPAT_OFF("rendering") : x_dr && h_dr.dynamicRendering;
#ifdef _WIN32
    {   // Issue #131: Intel's Windows driver crashed inside vkCmdBeginRendering as the first room drew (UHD 620, the
        // legacy driver for 6th-10th gen Core, Vulkan 1.3.215, the last there is for them): its older builds (before
        // 101.3000, which the newer Xe / Arc drivers are past) take render passes, as a Vulkan 1.2 driver does.
        // LARECOMP_VK_INTEL_RENDER_PASSES=0 / 1: never / always.
        uint32_t dv = g_vk.props.driverVersion, build = dv >> 14, minor = dv & 0x3fff;
        const char *e = getenv("LARECOMP_VK_INTEL_RENDER_PASSES");
        bool old = g_vk.props.vendorID == 0x8086 && (build < 101 || (build == 101 && minor < 3000));
        if (e && *e) old = atoi(e) != 0;
        if (old && g_vk.dyn_rendering) {
            g_vk.dyn_rendering = false;
            LOG("[vk] Intel driver %u.%u: render passes in place of dynamic rendering (issue #131)\n", build, minor);
        }
    }
#endif
    g_vk.sync2 = v13 ? !COMPAT_OFF("sync2") : x_s2 && h_s2.synchronization2;
    g_vk.eds = v13 ? !COMPAT_OFF("eds") : x_eds && h_e1.extendedDynamicState && h_e2.extendedDynamicState2;
    g_vk.timeline_sem = v12 ? have12.timelineSemaphore && !COMPAT_OFF("timeline") : x_tl && h_tl.timelineSemaphore;
    g_vk.mirror_clamp = v13 || (v12 ? have12.samplerMirrorClampToEdge : x_mce);
    g_vk.demote = !g_vk.gl && (v13 || (x_dm && h_dm.shaderDemoteToHelperInvocation));  // (OpenGL: discard stays discard)
    if (!v13 && g_vk.demote) ext[n_ext++] = VK_EXT_SHADER_DEMOTE_TO_HELPER_INVOCATION_EXTENSION_NAME;
    if (!v13 && g_vk.dyn_rendering) {
        ext[n_ext++] = VK_KHR_DYNAMIC_RENDERING_EXTENSION_NAME;
        ext[n_ext++] = VK_KHR_DEPTH_STENCIL_RESOLVE_EXTENSION_NAME;
        ext[n_ext++] = VK_KHR_CREATE_RENDERPASS_2_EXTENSION_NAME;
    }
    if (!v13 && g_vk.sync2) ext[n_ext++] = VK_KHR_SYNCHRONIZATION_2_EXTENSION_NAME;
    if (!v13 && g_vk.eds) {
        ext[n_ext++] = VK_EXT_EXTENDED_DYNAMIC_STATE_EXTENSION_NAME;
        ext[n_ext++] = VK_EXT_EXTENDED_DYNAMIC_STATE_2_EXTENSION_NAME;
    }
    if (!v12 && g_vk.timeline_sem) ext[n_ext++] = VK_KHR_TIMELINE_SEMAPHORE_EXTENSION_NAME;
    if (!v12 && g_vk.tex_nonuniform) ext[n_ext++] = VK_EXT_DESCRIPTOR_INDEXING_EXTENSION_NAME;
    if (!v12 && g_vk.output_layer) ext[n_ext++] = VK_EXT_SHADER_VIEWPORT_INDEX_LAYER_EXTENSION_NAME;
    if (!v12 && g_vk.mirror_clamp) ext[n_ext++] = VK_KHR_SAMPLER_MIRROR_CLAMP_TO_EDGE_EXTENSION_NAME;
    VkPhysicalDeviceVertexAttributeDivisorFeaturesEXT div = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VERTEX_ATTRIBUTE_DIVISOR_FEATURES_EXT,
        .vertexAttributeInstanceRateDivisor = VK_TRUE, .vertexAttributeInstanceRateZeroDivisor = VK_FALSE};
    VkPhysicalDeviceCustomBorderColorFeaturesEXT cbc = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CUSTOM_BORDER_COLOR_FEATURES_EXT, .customBorderColors = VK_TRUE,
        .customBorderColorWithoutFormat = VK_TRUE, .pNext = g_vk.divisor ? &div : NULL};
    VkPhysicalDeviceVulkan13Features f13 = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES,
                                            .dynamicRendering = VK_TRUE, .synchronization2 = VK_TRUE,
                                            .shaderDemoteToHelperInvocation = VK_TRUE, .shaderTerminateInvocation = VK_TRUE,
                                            .maintenance4 = VK_TRUE,
                                            .pNext = g_vk.custom_border ? (void *)&cbc : g_vk.divisor ? (void *)&div : NULL};
    if (fsr_feat) {  // (AMD FSR 3 / 4, above)
        f13.subgroupSizeControl = have13.subgroupSizeControl;
        f13.computeFullSubgroups = have13.computeFullSubgroups;
        f13.shaderIntegerDotProduct = have13.shaderIntegerDotProduct;
#ifdef VK_KHR_compute_shader_derivatives
        if (fsr_deriv && n_ext < 32 && (have_deriv.computeDerivativeGroupQuads || have_deriv.computeDerivativeGroupLinear)) {
            ext[n_ext++] = VK_KHR_COMPUTE_SHADER_DERIVATIVES_EXTENSION_NAME;
            have_deriv.pNext = f13.pNext, f13.pNext = &have_deriv;  // (as offered)
        }
#endif
#ifdef VK_KHR_cooperative_matrix
        if (fsr_coop && n_ext < 32 && have_coop.cooperativeMatrix) {
            ext[n_ext++] = VK_KHR_COOPERATIVE_MATRIX_EXTENSION_NAME;
            have_coop.cooperativeMatrixRobustBufferAccess = VK_FALSE;
            have_coop.pNext = f13.pNext, f13.pNext = &have_coop;
        }
#endif
#ifdef VK_EXT_shader_float8
        if (fsr_fp8 && n_ext < 32 && have_fp8.shaderFloat8) {
            ext[n_ext++] = VK_EXT_SHADER_FLOAT8_EXTENSION_NAME;
            have_fp8.pNext = f13.pNext, f13.pNext = &have_fp8;
        }
#endif
    }
    VkPhysicalDeviceVulkan12Features f12 = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES,
                                            .timelineSemaphore = VK_TRUE, .shaderInt8 = have12.shaderInt8, .samplerMirrorClampToEdge = VK_TRUE,
                                            // (no shader needs them: asked for where offered - Adreno has no
                                            // uniformAndStorageBuffer8BitAccess, and vkCreateDevice failed there)
                                            .uniformAndStorageBuffer8BitAccess = have12.uniformAndStorageBuffer8BitAccess,
                                            .storageBuffer8BitAccess = have12.storageBuffer8BitAccess,
                                            .scalarBlockLayout = have12.scalarBlockLayout, .shaderOutputLayer = g_vk.output_layer,
                                            .shaderOutputViewportIndex = g_vk.output_layer,
                                            .shaderSampledImageArrayNonUniformIndexing = g_vk.tex_nonuniform,
                                            .bufferDeviceAddress = (dlss_exts || g_vk.address) && have12.bufferDeviceAddress, .pNext = &f13};
    VkPhysicalDeviceVulkan11Features f11 = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES,
                                            .storageBuffer16BitAccess = VK_TRUE, .pNext = &f12};
    if (fsr_feat) {  // (AMD FSR 3 / 4)
        f11.uniformAndStorageBuffer16BitAccess = have11.uniformAndStorageBuffer16BitAccess;
        f12.shaderFloat16 = have12.shaderFloat16;
        f12.vulkanMemoryModel = have12.vulkanMemoryModel;
        f12.vulkanMemoryModelDeviceScope = have12.vulkanMemoryModelDeviceScope;
        f12.shaderSubgroupExtendedTypes = have12.shaderSubgroupExtendedTypes;
    }
    void *base = &f11;  // (what the fault features, or the features themselves, lead to)
    // Vulkan 1.1 / 1.2 devices: what they offer of the above (no shader needs the 8-bit types or the scalar layout:
    // the ones offered are asked for, as on a 1.3 device), and the extensions' features in place of 1.3's
    VkPhysicalDeviceDynamicRenderingFeatures r_dr = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DYNAMIC_RENDERING_FEATURES,
                                                     .dynamicRendering = VK_TRUE};
    VkPhysicalDeviceSynchronization2Features r_s2 = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SYNCHRONIZATION_2_FEATURES,
                                                     .synchronization2 = VK_TRUE};
    VkPhysicalDeviceExtendedDynamicStateFeaturesEXT r_e1 = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_FEATURES_EXT,
                                                            .extendedDynamicState = VK_TRUE};
    VkPhysicalDeviceExtendedDynamicState2FeaturesEXT r_e2 = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_2_FEATURES_EXT,
                                                             .extendedDynamicState2 = VK_TRUE};
    VkPhysicalDeviceTimelineSemaphoreFeatures r_tl = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TIMELINE_SEMAPHORE_FEATURES,
                                                      .timelineSemaphore = VK_TRUE};
    VkPhysicalDeviceDescriptorIndexingFeatures r_di = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_INDEXING_FEATURES,
                                                       .shaderSampledImageArrayNonUniformIndexing = VK_TRUE};
    VkPhysicalDevice16BitStorageFeatures r_16 = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_16BIT_STORAGE_FEATURES,
                                                 .storageBuffer16BitAccess = h_16.storageBuffer16BitAccess};
    VkPhysicalDeviceShaderDemoteToHelperInvocationFeatures r_dm = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_DEMOTE_TO_HELPER_INVOCATION_FEATURES, .shaderDemoteToHelperInvocation = VK_TRUE};
    if (!v13) {
        void *head = f13.pNext;  // (the custom border / divisor features)
#define PUSH(s) ((s).pNext = head, head = &(s))
        if (g_vk.dyn_rendering) PUSH(r_dr);
        if (g_vk.demote) PUSH(r_dm);
        if (g_vk.sync2) PUSH(r_s2);
        if (g_vk.eds) PUSH(r_e1), PUSH(r_e2);
        if (v12) {
            f12.timelineSemaphore = have12.timelineSemaphore;
            f12.shaderInt8 = have12.shaderInt8;
            f12.samplerMirrorClampToEdge = have12.samplerMirrorClampToEdge;
            f12.uniformAndStorageBuffer8BitAccess = have12.uniformAndStorageBuffer8BitAccess;
            f12.storageBuffer8BitAccess = have12.storageBuffer8BitAccess;
            f12.scalarBlockLayout = have12.scalarBlockLayout;
            f12.bufferDeviceAddress = VK_FALSE;
            f11.storageBuffer16BitAccess = have11.storageBuffer16BitAccess;
            f12.pNext = head;
        } else {
            if (g_vk.timeline_sem) PUSH(r_tl);
            if (g_vk.tex_nonuniform) PUSH(r_di);
            PUSH(r_16);
            base = head;
        }
#undef PUSH
    }
    VkPhysicalDeviceFaultFeaturesEXT ff = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FAULT_FEATURES_EXT, .deviceFault = VK_TRUE,
                                           .pNext = base};
    VkPhysicalDeviceFeatures2 f = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2, .pNext = fault ? (void *)&ff : base};
#ifdef VK_KHR_portability_subset
    if (portability) port.pNext = f.pNext, f.pNext = &port;
#endif
    VkPhysicalDeviceFeatures *b = &f.features, *h = &have.features;
    b->independentBlend = h->independentBlend;
    b->dualSrcBlend = h->dualSrcBlend;
    b->fillModeNonSolid = h->fillModeNonSolid;
    b->samplerAnisotropy = h->samplerAnisotropy;
    b->textureCompressionBC = h->textureCompressionBC;
    b->shaderInt64 = h->shaderInt64;
    b->depthBiasClamp = h->depthBiasClamp;
    b->depthClamp = h->depthClamp;
    b->largePoints = h->largePoints;
    b->sparseBinding = g_vk.dmabuf_import;
    b->wideLines = h->wideLines;
    b->imageCubeArray = h->imageCubeArray;
    b->sampleRateShading = h->sampleRateShading;
    b->fragmentStoresAndAtomics = h->fragmentStoresAndAtomics;
    b->vertexPipelineStoresAndAtomics = h->vertexPipelineStoresAndAtomics;
    b->robustBufferAccess = h->robustBufferAccess;  // guest shaders index cbufs freely: keep OOB reads harmless
    b->occlusionQueryPrecise = h->occlusionQueryPrecise;  // (the game's occlusion queries read sample counts)
    g_vk.occlusion_precise = h->occlusionQueryPrecise;
    b->geometryShader = h->geometryShader;
    g_vk.geometry = h->geometryShader;
    b->shaderClipDistance = h->shaderClipDistance;
    g_vk.clip_distance = h->shaderClipDistance;
    b->shaderStorageImageWriteWithoutFormat = h->shaderStorageImageWriteWithoutFormat;  // (SUST: images of any format)
    if (fsr_feat) {  // (AMD FSR 3 / 4)
        b->shaderInt16 = h->shaderInt16;
        b->shaderStorageImageReadWithoutFormat = h->shaderStorageImageReadWithoutFormat;
    }
    if (g_vk.no_int64) LOG("[vk] no shaderInt64: 64-bit address math in shaders in pairs of 32-bit words\n");
    float prio = 1.0f;
    VkDeviceQueueCreateInfo qi = {.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO, .queueFamilyIndex = g_vk.qfam,
                                  .queueCount = 1, .pQueuePriorities = &prio};
    VkDeviceCreateInfo di = {.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO, .pNext = &f, .queueCreateInfoCount = 1,
                             .pQueueCreateInfos = &qi, .enabledExtensionCount = n_ext, .ppEnabledExtensionNames = ext};
#undef COMPAT_OFF
    VK_CHECK(vkCreateDevice(g_vk.phys, &di, NULL, &g_vk.dev));
    vkGetDeviceQueue(g_vk.dev, g_vk.qfam, 0, &g_vk.queue);
    vk_compat_load();
    if (dlss_exts) dlss_init(g_vk.inst, g_vk.phys, g_vk.dev, (void *)vkGetInstanceProcAddr, (void *)vkGetDeviceProcAddr);
    if (fsr_feat) fsr_init(g_vk.inst, g_vk.phys, g_vk.dev, (void *)vkGetDeviceProcAddr);

    VmaAllocatorCreateInfo ai = {.physicalDevice = g_vk.phys, .device = g_vk.dev, .instance = g_vk.inst,
                                 .vulkanApiVersion = g_vk.api, .flags = budget_ext ? VMA_ALLOCATOR_CREATE_EXT_MEMORY_BUDGET_BIT : 0};
    VmaVulkanFunctions vf = {0};
#ifdef VKGL
    vf.vkGetInstanceProcAddr = vkGetInstanceProcAddr, vf.vkGetDeviceProcAddr = vkGetDeviceProcAddr;
    ai.pVulkanFunctions = &vf;
#endif
    // LARECOMP_VK_VRAM_MB=<n>: the device-local heaps hold n MB at most (VMA's heap size limit), as on a card with less
    // video memory than this one - a test of running out (#201: a 3 GB card in the frigate)
    VkDeviceSize heap_limit[VK_MAX_MEMORY_HEAPS];
    if (getenv("LARECOMP_VK_VRAM_MB")) {
        VkPhysicalDeviceMemoryProperties mp;
        vkGetPhysicalDeviceMemoryProperties(g_vk.phys, &mp);
        for (uint32_t i = 0; i < VK_MAX_MEMORY_HEAPS; i++)
            heap_limit[i] = i < mp.memoryHeapCount && mp.memoryHeaps[i].flags & VK_MEMORY_HEAP_DEVICE_LOCAL_BIT
                                ? (VkDeviceSize)atoll(getenv("LARECOMP_VK_VRAM_MB")) << 20 : VK_WHOLE_SIZE;
        ai.pHeapSizeLimit = heap_limit;
        LOG("[vk] LARECOMP_VK_VRAM_MB: device-local heaps limited to %s MB\n", getenv("LARECOMP_VK_VRAM_MB"));
    }
#ifdef __ANDROID__
#define SPARE_BLOCKS 0  // (a phone's memory is short)
#else
#define SPARE_BLOCKS 3
#endif
    // On a GPU that shares the system's memory the driver clears what it hands out: a block of the allocator's usual
    // 256 MB took 30 to 50 ms of a Steam Deck's render thread, at a door or in the middle of a room (issue #160).
    // 32 MB blocks come eight times as often, some of them ahead (spare_thread). LARECOMP_VMA_BLOCK_MB=<n>: that size.
    bool shared = g_vk.props.deviceType == VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU;
    if (shared) ai.preferredLargeHeapBlockSize = 32ull << 20;
    if (getenv("LARECOMP_VMA_BLOCK_MB")) ai.preferredLargeHeapBlockSize = (VkDeviceSize)atoi(getenv("LARECOMP_VMA_BLOCK_MB")) << 20;
    spare.keep = getenv("LARECOMP_SPARE_BLOCKS") ? SDL_clamp(atoi(getenv("LARECOMP_SPARE_BLOCKS")), 0, 8) : shared ? SPARE_BLOCKS : 0;
    spare.size = ai.preferredLargeHeapBlockSize;
    bool spares = spare.keep && spare.size && !g_vk.gl;
    if (spares) vf.vkAllocateMemory = spare_allocate, ai.pVulkanFunctions = &vf;
    VK_CHECK(vmaCreateAllocator(&ai, &g_vk.vma));
    if (spares) {
        pthread_t t;
        pthread_create(&t, NULL, spare_thread, NULL);
        pthread_detach(t);
    }
    {   // (the memory the GPU has, as the driver gives it, and the PC's: running out of either ended the game in #201
        // and #202)
        const VkPhysicalDeviceMemoryProperties *mp;
        vmaGetMemoryProperties(g_vk.vma, &mp);
        VmaBudget bud[VK_MAX_MEMORY_HEAPS];
        vmaGetHeapBudgets(g_vk.vma, bud);
        for (uint32_t i = 0; i < mp->memoryHeapCount; i++)
            LOG("[vk] memory heap %u: %llu MB%s, budget %llu MB%s\n", i, (unsigned long long)(mp->memoryHeaps[i].size >> 20),
                mp->memoryHeaps[i].flags & VK_MEMORY_HEAP_DEVICE_LOCAL_BIT ? " (video memory)" : " (system memory)",
                (unsigned long long)(bud[i].budget >> 20), budget_ext ? "" : " (estimated: no VK_EXT_memory_budget)");
        unsigned long long avail = 0;
#ifdef _WIN32
        MEMORYSTATUSEX ms = {.dwLength = sizeof ms};
        if (GlobalMemoryStatusEx(&ms)) avail = ms.ullAvailPhys >> 20;
#elif defined(__linux__)
        FILE *mi = fopen("/proc/meminfo", "r");
        for (char line[256]; mi && fgets(line, sizeof line, mi);)
            if (sscanf(line, "MemAvailable: %llu kB", &avail) == 1) { avail >>= 10; break; }
        if (mi) fclose(mi);
#endif
        if (avail) LOG("[vk] system memory %d MB, %llu MB of it free\n", SDL_GetSystemRAM(), avail);
        else LOG("[vk] system memory %d MB\n", SDL_GetSystemRAM());
    }

    // (no timeline semaphores: a plain one, only the token compat.c knows the backend's timeline by)
    VkSemaphoreTypeCreateInfo st = {.sType = VK_STRUCTURE_TYPE_SEMAPHORE_TYPE_CREATE_INFO,
                                    .semaphoreType = VK_SEMAPHORE_TYPE_TIMELINE, .initialValue = 0};
    VkSemaphoreCreateInfo si = {.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO, .pNext = g_vk.timeline_sem ? &st : NULL};
    VK_CHECK(vkCreateSemaphore(g_vk.dev, &si, NULL, &g_vk.timeline));
    VkCommandPoolCreateInfo pi = {.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
                                  .flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT, .queueFamilyIndex = g_vk.qfam};
    VK_CHECK(vkCreateCommandPool(g_vk.dev, &pi, NULL, &g_vk.pool));

    // pipeline cache: cache/vk_pipelines.bin (written by vk_pipeline_cache_save)
    size_t sz = 0;
    void *data = NULL;
    FILE *fp = fopen("cache/vk_pipelines.bin", "rb");
    if (fp) {
        fseek(fp, 0, SEEK_END);
        sz = (size_t)ftell(fp);
        fseek(fp, 0, SEEK_SET);
        data = malloc(sz);
        if (fread(data, 1, sz, fp) != sz) sz = 0;
        fclose(fp);
    }
    VkPipelineCacheCreateInfo pc = {.sType = VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO, .initialDataSize = sz,
                                    .pInitialData = data};
    if (vkCreatePipelineCache(g_vk.dev, &pc, NULL, &g_vk.pcache) != VK_SUCCESS) {
        pc.initialDataSize = 0;
        VK_CHECK(vkCreatePipelineCache(g_vk.dev, &pc, NULL, &g_vk.pcache));
    }
    free(data);
    size_t now = 0;  // (what a save would write now: unchanged, nothing to save)
    if (vkGetPipelineCacheData(g_vk.dev, g_vk.pcache, &now, NULL) == VK_SUCCESS) pc_saved_size = now;
}

// The driver's pipeline cache to cache/vk_pipelines.bin, when it has grown since it was loaded or last saved. Called
// at exit and by pc_saver (any thread: one save at a time).
void vk_pipeline_cache_save(void) {
    static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
    pthread_mutex_lock(&lock);
    size_t sz = 0;
    if (vkGetPipelineCacheData(g_vk.dev, g_vk.pcache, &sz, NULL) != VK_SUCCESS || !sz || sz == pc_saved_size) {
        pthread_mutex_unlock(&lock);
        return;
    }
    void *data = malloc(sz);
    if (vkGetPipelineCacheData(g_vk.dev, g_vk.pcache, &sz, data) == VK_SUCCESS) {
        mkdir("cache", 0755);
        FILE *f = fopen("cache/vk_pipelines.bin.tmp", "wb");
        if (f) {
            bool ok = fwrite(data, 1, sz, f) == sz;
            ok = fclose(f) == 0 && ok;
            if (ok && plat_replace_file("cache/vk_pipelines.bin.tmp", "cache/vk_pipelines.bin")) {
                LOG("[vk] pipeline cache saved: %.1f MB (was %.1f)\n", sz / 1048576.0, pc_saved_size / 1048576.0);
                pc_saved_size = sz;
            }
        }
    }
    free(data);
    pthread_mutex_unlock(&lock);
}

// Saving only at exit lost a whole session's pipelines to a crash, a killed process or a power cut (the SPIR-V cache
// and the shader record are written as they go, but the driver's step had to be done again). This thread saves the
// pipeline cache once the builds have gone quiet: five minutes after the last save at the earliest and 3 s after the
// last build (an area's are all in one save, not half of them), or after fifteen minutes whatever is building; and
// when the shader pre-load is done. Each save writes the whole cache (tens of MB: not more often), off the game's
// threads, and only when it has grown.
static void *pc_saver(void *arg) {
    (void)arg;
    plat_thread_background();
    uint64_t last = plat_now_ns();
    const uint64_t s = 1000000000ull;
    for (;;) {
        plat_sleep_until_ns(plat_now_ns() + 2 * s);
        uint64_t now = plat_now_ns(), built = atomic_load(&vk_last_build_ns);
        bool quiet = built && now - built > 3 * s;
        if (atomic_exchange(&vk_save_soon, false) || (now - last > 300 * s && quiet) || now - last > 900 * s) {
            vk_pipeline_cache_save();
            last = now;
        }
    }
    return NULL;
}

// ================================================================== swapchain
// A window nobody is watching: hidden (scripted test runs), minimized or covered. There FIFO hurts: every submission
// queued behind the one waiting for a window image, so the game's fence waits followed the presentation engine, and a
// throttled compositor slowed the whole game (4-21 fps with the GPU mostly idle).
static bool present_unwatched(void) {
    static int hidden = -1;
    if (hidden < 0) hidden = getenv("LARECOMP_HIDDEN") != NULL;
    return hidden || (window && (SDL_GetWindowFlags(window) & (SDL_WINDOW_MINIMIZED | SDL_WINDOW_OCCLUDED | SDL_WINDOW_HIDDEN)));
}

static _Atomic bool g_fifo;  // the swapchain in use waits for the display's refresh (present_mode)
bool renderer_waits_for_display(void) { return g_fifo; }

static VkPresentModeKHR present_mode(void) {
    // V-Sync on (Video tab, the default): FIFO, the display's own V-Sync - each frame waits for a refresh. It used to
    // be MAILBOX (the game paces itself: game.c game_pace_present), which NVIDIA's driver doesn't take for V-Sync: on a
    // G-Sync / VRR display, frames on time tore all the same (issues #108, #118: forcing V-Sync in NVIDIA's control
    // panel fixed it), and against the game's own timer a frame now and then slipped a refresh (#97: judder at a
    // steady 60). MAILBOX still where nobody watches (present_unwatched). V-Sync off: IMMEDIATE, each frame shown when
    // it's done (tearing), else MAILBOX. FIFO where those aren't offered (it always is).
    // LARECOMP_VK_PRESENT=fifo|immediate|mailbox to choose.
    const char *e = getenv("LARECOMP_VK_PRESENT"), *why = "V-Sync on";
    VkPresentModeKHR want = VK_PRESENT_MODE_FIFO_KHR, then = VK_PRESENT_MODE_FIFO_KHR;
    if (e) {
        want = !strcmp(e, "mailbox") ? VK_PRESENT_MODE_MAILBOX_KHR : !strcmp(e, "immediate") ? VK_PRESENT_MODE_IMMEDIATE_KHR
                                                                     : VK_PRESENT_MODE_FIFO_KHR;
        why = "LARECOMP_VK_PRESENT";
    } else if (!g_settings.vsync) {
        want = VK_PRESENT_MODE_IMMEDIATE_KHR, then = VK_PRESENT_MODE_MAILBOX_KHR, why = "V-Sync off";
    } else if (present_unwatched()) {
        want = VK_PRESENT_MODE_MAILBOX_KHR, why = "V-Sync on, the window hidden, minimized or covered";
    }
    uint32_t n = 0;
    vkGetPhysicalDeviceSurfacePresentModesKHR(g_vk.phys, g_vk.surface, &n, NULL);
    VkPresentModeKHR m[16];
    if (n > 16) n = 16;
    vkGetPhysicalDeviceSurfacePresentModesKHR(g_vk.phys, g_vk.surface, &n, m);
    bool has_want = false, has_then = false;
    for (uint32_t i = 0; i < n; i++) has_want |= m[i] == want, has_then |= m[i] == then;
    VkPresentModeKHR got = has_want ? want : has_then ? then : VK_PRESENT_MODE_FIFO_KHR;
    g_fifo = got == VK_PRESENT_MODE_FIFO_KHR;
    static int logged = -1;  // (the log says which and why, and the display's refresh rate: tearing / judder reports)
    static const char *logged_why;
    if ((int)got != logged || why != logged_why) {
        static const char *const name[] = {"immediate", "mailbox", "fifo", "fifo relaxed"};
        char offered[128] = "";
        for (uint32_t i = 0; i < n; i++)
            snprintf(offered + strlen(offered), sizeof offered - strlen(offered), "%s%s", i ? ", " : "",
                     m[i] < 4 ? name[m[i]] : "other");
        const SDL_DisplayMode *dm = window ? SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(window)) : NULL;
        LOG("[vk] present mode %s (%s; offered: %s), display %.2f Hz\n", got < 4 ? name[got] : "other", why, offered,
            dm ? dm->refresh_rate : 0.0f);
        logged = (int)got, logged_why = why;
    }
    return got;
}

// An HDR swapchain for this frame: a game frame drawn with its targets made for HDR (backend_present asks each frame;
// the start screen's stay SDR)
static bool g_frame_wants_hdr;
static bool hdr_wanted(void) { return g_frame_wants_hdr && g_vk.colorspace_ext; }

// what create_swapchain chose from: V-Sync, HDR, whether anyone watches with V-Sync on (a change makes a new
// swapchain: vk_frame_begin)
static int present_key(void) {
    return g_settings.vsync | hdr_wanted() << 1 | (g_settings.vsync && present_unwatched()) << 2;
}
static int sc_present_key = -1;
#ifdef __ANDROID__
static bool g_surface_lost;  // (see new_surface)
#endif

static void create_swapchain(void) {
    sc_present_key = present_key();
    VkSurfaceCapabilitiesKHR caps;
    VkResult cr = vkGetPhysicalDeviceSurfaceCapabilitiesKHR(g_vk.phys, g_vk.surface, &caps);
#ifdef __ANDROID__
    if (cr == VK_ERROR_SURFACE_LOST_KHR) { g_surface_lost = true; return; }
#endif
    VK_CHECK(cr);
    int w, h;
    SDL_GetWindowSizeInPixels(window, &w, &h);
    VkExtent2D ext = caps.currentExtent.width != UINT32_MAX ? caps.currentExtent : (VkExtent2D){(uint32_t)w, (uint32_t)h};
    if (!ext.width || !ext.height) return;  // minimised
    uint32_t nf = 0;
    vkGetPhysicalDeviceSurfaceFormatsKHR(g_vk.phys, g_vk.surface, &nf, NULL);
    VkSurfaceFormatKHR fmts[64];
    if (nf > 64) nf = 64;
    vkGetPhysicalDeviceSurfaceFormatsKHR(g_vk.phys, g_vk.surface, &nf, fmts);
    // scanout shows the bytes the game wrote (see the raw views in the present pass): a UNORM swapchain like Metal's
    VkSurfaceFormatKHR sf = fmts[0];
    for (uint32_t i = 0; i < nf; i++)
        if (fmts[i].format == VK_FORMAT_B8G8R8A8_UNORM && fmts[i].colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) { sf = fmts[i]; break; }
    // HDR (hdr.c): scRGB or HDR10 when the surface lists one (Windows: with HDR on in its display settings)
    VkSurfaceFormatKHR hf;
    int hdr = g_vk.colorspace_ext ? vk_hdr_choose(fmts, nf, &hf) : HDR_OUT_NONE;
    g_vk.hdr_offered = hdr != HDR_OUT_NONE;
    {
        static int logged = -1;
        if (logged != hdr) {
            char offered[512] = "";
            for (uint32_t i = 0; i < nf; i++)
                snprintf(offered + strlen(offered), sizeof offered - strlen(offered), "%s%d/%d", i ? ", " : "",
                         fmts[i].format, fmts[i].colorSpace);
            LOG("[vk] surface formats (format/colour space): %s; HDR: %s\n", offered,
                hdr == HDR_OUT_SCRGB ? "scRGB" : hdr == HDR_OUT_PQ ? "HDR10" : hdr == HDR_OUT_TEST ? "test" : "none");
            logged = hdr;
        }
    }
    g_vk.hdr_out = HDR_OUT_NONE;
    if (hdr_wanted() && hdr != HDR_OUT_NONE) sf = hf, g_vk.hdr_out = hdr;
    if (g_vk.hdr_out == HDR_OUT_NONE || g_vk.hdr_out == HDR_OUT_TEST) g_vk.sdr_format = sf.format;
    if (!g_vk.sdr_format) g_vk.sdr_format = VK_FORMAT_B8G8R8A8_UNORM;
    uint32_t count = caps.minImageCount + 1;
    if (caps.maxImageCount && count > caps.maxImageCount) count = caps.maxImageCount;
    if (count > 8) count = 8;
    VkSwapchainKHR old = g_vk.swapchain;
    VkSurfaceTransformFlagBitsKHR pre = caps.currentTransform;
#ifdef __ANDROID__
    // A phone's panel is upright and the game lies across it: the surface's transform is that quarter turn, which the
    // system makes as it shows an image drawn the game's way up (saying it was made already turned the picture)
    if (caps.supportedTransforms & VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR) pre = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR;
#endif
    VkSwapchainCreateInfoKHR ci = {
        .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR, .surface = g_vk.surface, .minImageCount = count,
        .imageFormat = sf.format, .imageColorSpace = sf.colorSpace, .imageExtent = ext, .imageArrayLayers = 1,
        .imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT,
        .imageSharingMode = VK_SHARING_MODE_EXCLUSIVE, .preTransform = pre,
        .compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR, .presentMode = present_mode(), .clipped = VK_TRUE,
        .oldSwapchain = old};
    cr = vkCreateSwapchainKHR(g_vk.dev, &ci, NULL, &g_vk.swapchain);
#ifdef __ANDROID__
    if (cr == VK_ERROR_SURFACE_LOST_KHR || cr == VK_ERROR_NATIVE_WINDOW_IN_USE_KHR) {  // (covered this very moment)
        g_vk.swapchain = old, g_surface_lost = true;
        return;
    }
#endif
    VK_CHECK(cr);
    for (uint32_t i = 0; i < g_vk.sc_count; i++) vkDestroyImageView(g_vk.dev, g_vk.sc_views[i], NULL);
    if (old) vkDestroySwapchainKHR(g_vk.dev, old, NULL);
    g_vk.sc_format = sf.format;
    g_vk.sc_colorspace = sf.colorSpace;
    if (g_vk.hdr_out) LOG("[vk] HDR swapchain: %s, paper white %d nits, peak %d, HUD %d%%\n",
                          g_vk.hdr_out == HDR_OUT_SCRGB ? "scRGB" : g_vk.hdr_out == HDR_OUT_PQ ? "HDR10" : "test (SDR)",
                          g_settings.hdr_paper, g_settings.hdr_peak, g_settings.hdr_hud);
    g_vk.sc_extent = ext;
    g_vk.sc_count = 8;
    vkGetSwapchainImagesKHR(g_vk.dev, g_vk.swapchain, &g_vk.sc_count, g_vk.sc_images);
    // (an SDR frame of the game's HDR targets - the frame HDR goes off: exec.c vk_present_draw - draws with this;
    // made now, outside any rendering: one made inside one crashed the NVIDIA driver)
    if (g_vk.hdr_out == HDR_OUT_NONE && g_vk.hdr_offered) vk_hdr_pipeline("present.vert", "present_hdr.frag", sf.format, false);
    for (uint32_t i = 0; i < g_vk.sc_count; i++) {
        VkImageViewCreateInfo vi = {.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO, .image = g_vk.sc_images[i],
                                    .viewType = VK_IMAGE_VIEW_TYPE_2D, .format = sf.format,
                                    .subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1}};
        VK_CHECK(vkCreateImageView(g_vk.dev, &vi, NULL, &g_vk.sc_views[i]));
    }
}

#ifdef __ANDROID__
// Android takes the window's surface away whenever another app or one of its own screens (the file picker) covers the
// game, and gives a new one with its return: what was made for the old one only fails from then on (a black window).
// false: no new one yet (still covered): the next frame asks again.
static bool new_surface(void) {
    vkDeviceWaitIdle(g_vk.dev);
    for (uint32_t i = 0; i < g_vk.sc_count; i++) vkDestroyImageView(g_vk.dev, g_vk.sc_views[i], NULL);
    g_vk.sc_count = 0;
    if (g_vk.swapchain) vkDestroySwapchainKHR(g_vk.dev, g_vk.swapchain, NULL);
    g_vk.swapchain = VK_NULL_HANDLE;
    if (g_vk.surface) vkDestroySurfaceKHR(g_vk.inst, g_vk.surface, NULL);
    g_vk.surface = VK_NULL_HANDLE;
    VkSurfaceCapabilitiesKHR caps;
    if (!SDL_Vulkan_CreateSurface(window, g_vk.inst, NULL, &g_vk.surface)) { g_vk.surface = VK_NULL_HANDLE; return false; }
    if (vkGetPhysicalDeviceSurfaceCapabilitiesKHR(g_vk.phys, g_vk.surface, &caps) != VK_SUCCESS) return false;
    g_surface_lost = false;
    LOG("[vk] a new window surface: %ux%u\n", caps.currentExtent.width, caps.currentExtent.height);
    return true;
}
#endif

static void recreate_swapchain(void) {
    vkDeviceWaitIdle(g_vk.dev);
    create_swapchain();
}

// ================================================================== frames (start screen and game)
// Acquire semaphores rotate per frame in flight; a slot is reused once the submission that waited on it is done.
#define FRAMES 3
static VkSemaphore acquire_sem[FRAMES], done_sem[8];
static uint64_t slot_seq[FRAMES];
static int slot;

static VkSemaphore binary_semaphore(void) {
    VkSemaphoreCreateInfo si = {.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO};
    VkSemaphore s;
    VK_CHECK(vkCreateSemaphore(g_vk.dev, &si, NULL, &s));
    return s;
}

static void image_barrier(VkCommandBuffer cb, VkImage img, VkImageLayout from, VkImageLayout to) {
    VkImageMemoryBarrier2 b = {.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
                               .srcStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, .srcAccessMask = VK_ACCESS_2_MEMORY_WRITE_BIT,
                               .dstStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
                               .dstAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT,
                               .oldLayout = from, .newLayout = to, .image = img,
                               .subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1},
                               .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED, .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED};
    VkDependencyInfo di = {.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO, .imageMemoryBarrierCount = 1, .pImageMemoryBarriers = &b};
    vkCmdPipelineBarrier2(cb, &di);
}

typedef struct { uint32_t image; VkSemaphore acquired; bool ok, hdr; } Frame;  // (hdr: drawn into hdr.c's composite)
static Frame cur_frame;
// kernel.c: this thread's time blocked. Waiting for the display (FIFO) in the acquire and the present counts too:
// idle, not work (exec.c vk_pace_frame - a 60 Hz display's whole 16.7 ms frames were "too slow")
extern __thread uint64_t g_blocked_ns;

// Acquire the next window image and begin rendering into it (cleared to `clear`). Returns false when there is
// nothing to draw into (minimised window).
bool vk_frame_begin(const float clear[4]) {
    cur_frame.ok = false;
    int w, h;
    SDL_GetWindowSizeInPixels(window, &w, &h);
    if (!w || !h) return false;  // minimised
#ifdef __ANDROID__
    if (g_surface_lost && !new_surface()) return false;
#endif
    if (!g_vk.swapchain || (uint32_t)w != g_vk.sc_extent.width || (uint32_t)h != g_vk.sc_extent.height ||
        present_key() != sc_present_key)
        recreate_swapchain();
    if (!g_vk.swapchain) return false;
#ifdef __ANDROID__
    if (g_surface_lost) return false;
#endif
    static int trace = -1;
    if (trace < 0) trace = getenv("LARECOMP_VK_TRACE") != NULL;
    if (trace) LOG("[vk] frame begin %dx%d (swapchain %ux%u)\n", w, h, g_vk.sc_extent.width, g_vk.sc_extent.height);
    slot = (slot + 1) % FRAMES;
    if (!acquire_sem[slot]) acquire_sem[slot] = binary_semaphore();
    vk_wait_seq(slot_seq[slot]);
    extern void vk_test_gpu_wait(uint64_t frame);  // (test: LARECOMP_TEST_GPU_WAIT_MS)
    extern uint64_t renderer_present_count(void);
    vk_test_gpu_wait(renderer_present_count());
    uint64_t t_acquire = SDL_GetTicksNS();
    VkResult r = vkAcquireNextImageKHR(g_vk.dev, g_vk.swapchain, UINT64_MAX, acquire_sem[slot], VK_NULL_HANDLE, &cur_frame.image);
    if (r == VK_ERROR_OUT_OF_DATE_KHR) {
        recreate_swapchain();
        r = vkAcquireNextImageKHR(g_vk.dev, g_vk.swapchain, UINT64_MAX, acquire_sem[slot], VK_NULL_HANDLE, &cur_frame.image);
    }
#ifdef __ANDROID__
    if (r == VK_ERROR_SURFACE_LOST_KHR) g_surface_lost = true;
#endif
    if (r != VK_SUCCESS && r != VK_SUBOPTIMAL_KHR) {  // (a sleeping / locked screen: every frame - logged now and then)
        static uint64_t nfail;
        if (nfail++ % 600 < 3) {
            VkSurfaceCapabilitiesKHR caps = {0};
            vkGetPhysicalDeviceSurfaceCapabilitiesKHR(g_vk.phys, g_vk.surface, &caps);
            LOG("[vk] acquire failed: %d (%llu times; window %dx%d flags %#llx, surface %ux%u, swapchain %ux%u)\n", r,
                (unsigned long long)nfail, w, h, (unsigned long long)SDL_GetWindowFlags(window), caps.currentExtent.width,
                caps.currentExtent.height, g_vk.sc_extent.width, g_vk.sc_extent.height);
        }
        return false;
    }
    cur_frame.acquired = acquire_sem[slot];
    slot_seq[slot] = vk_pending_seq();
    g_blocked_ns += SDL_GetTicksNS() - t_acquire;
    VkCommandBuffer cb = vk_cmd();
    cur_frame.hdr = g_vk.hdr_out != HDR_OUT_NONE;
    if (cur_frame.hdr) {  // the frame goes into hdr.c's composite; the window image is written at vk_frame_end
        vk_hdr_frame_begin(cb, clear);
        cur_frame.ok = true;
        return true;
    }
    image_barrier(cb, g_vk.sc_images[cur_frame.image], VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    VkRenderingAttachmentInfo ca = {.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO, .imageView = g_vk.sc_views[cur_frame.image],
                                    .imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
                                    .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR, .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
                                    .clearValue.color.float32 = {clear[0], clear[1], clear[2], clear[3]}};
    VkRenderingInfo ri = {.sType = VK_STRUCTURE_TYPE_RENDERING_INFO, .renderArea = {{0, 0}, g_vk.sc_extent}, .layerCount = 1,
                          .colorAttachmentCount = 1, .pColorAttachments = &ca};
    vk_begin_rendering(cb, &ri, &g_vk.sc_format, VK_FORMAT_UNDEFINED, 1);
    VkViewport vp = {0, 0, (float)g_vk.sc_extent.width, (float)g_vk.sc_extent.height, 0, 1};
    VkRect2D sc = {{0, 0}, g_vk.sc_extent};
    vkCmdSetViewport(cb, 0, 1, &vp);
    vkCmdSetScissor(cb, 0, 1, &sc);
    cur_frame.ok = true;
    return true;
}

// Passes of their own between vk_frame_begin and vk_frame_end (exec.c post passes): end the window image's
// rendering, and begin it again keeping what was drawn.
void vk_frame_suspend(void) {
    if (cur_frame.ok) vkCmdEndRendering(vk_cmd());
}
void vk_frame_resume(void) {
    if (!cur_frame.ok) return;
    VkCommandBuffer cb = vk_cmd();
    if (cur_frame.hdr) { vk_hdr_frame_resume(cb); return; }
    VkRenderingAttachmentInfo ca = {.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO, .imageView = g_vk.sc_views[cur_frame.image],
                                    .imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
                                    .loadOp = VK_ATTACHMENT_LOAD_OP_LOAD, .storeOp = VK_ATTACHMENT_STORE_OP_STORE};
    VkRenderingInfo ri = {.sType = VK_STRUCTURE_TYPE_RENDERING_INFO, .renderArea = {{0, 0}, g_vk.sc_extent}, .layerCount = 1,
                          .colorAttachmentCount = 1, .pColorAttachments = &ca};
    vk_begin_rendering(cb, &ri, &g_vk.sc_format, VK_FORMAT_UNDEFINED, 1);
    VkViewport vp = {0, 0, (float)g_vk.sc_extent.width, (float)g_vk.sc_extent.height, 0, 1};
    VkRect2D sc = {{0, 0}, g_vk.sc_extent};
    vkCmdSetViewport(cb, 0, 1, &vp);
    vkCmdSetScissor(cb, 0, 1, &sc);
}

void *vk_frame_cmd(void) { return (void *)vk_cmd(); }

static void save_window_image(VkCommandBuffer cb, VkSpan *out) {
    uint32_t w = g_vk.sc_extent.width, h = g_vk.sc_extent.height;
    *out = vk_readback((uint64_t)w * h * 4);
    image_barrier(cb, g_vk.sc_images[cur_frame.image], VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    VkBufferImageCopy rg = {.bufferOffset = out->off, .imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1},
                            .imageExtent = {w, h, 1}};
    vkCmdCopyImageToBuffer(cb, g_vk.sc_images[cur_frame.image], VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, out->buf, 1, &rg);
    image_barrier(cb, g_vk.sc_images[cur_frame.image], VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
}

// End rendering into the window image and present it. shot_path: also save the window image as PNG.
void vk_frame_end(const char *shot_path) {
    if (!cur_frame.ok) return;
    VkCommandBuffer cb = vk_cmd();
    vkCmdEndRendering(cb);
    VkSpan shot = {0}, sc_check = {0};
    bool hdr = cur_frame.hdr;
    if (hdr) {  // the composite into the window image, in the swapchain's colour space (a shot: the composite)
        uint64_t check = shot_path && g_vk.hdr_out != HDR_OUT_TEST
                             ? (uint64_t)g_vk.sc_extent.width * g_vk.sc_extent.height * (g_vk.sc_format == VK_FORMAT_R16G16B16A16_SFLOAT ? 8 : 4) : 0;
        if (shot_path) shot = vk_hdr_shot_copy(cb, check);
        image_barrier(cb, g_vk.sc_images[cur_frame.image], VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
        vk_hdr_frame_finish(cb, g_vk.sc_views[cur_frame.image]);
        if (shot_path && g_vk.hdr_out != HDR_OUT_TEST) {  // (and the window image as the display gets it: a check)
            uint32_t w = g_vk.sc_extent.width, h = g_vk.sc_extent.height;
            uint64_t at = (uint64_t)w * h * 8;  // (after the composite's copy, in the same readback)
            sc_check = (VkSpan){shot.buf, shot.off + at, (uint8_t *)shot.ptr + at};
            image_barrier(cb, g_vk.sc_images[cur_frame.image], VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
            VkBufferImageCopy rg = {.bufferOffset = sc_check.off, .imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1},
                                    .imageExtent = {w, h, 1}};
            vkCmdCopyImageToBuffer(cb, g_vk.sc_images[cur_frame.image], VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, sc_check.buf, 1, &rg);
            image_barrier(cb, g_vk.sc_images[cur_frame.image], VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
        }
    } else if (shot_path) {
        save_window_image(cb, &shot);
    }
    image_barrier(cb, g_vk.sc_images[cur_frame.image], VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
    uint32_t img = cur_frame.image;
    if (!done_sem[img]) done_sem[img] = binary_semaphore();
    uint64_t seq = vk_pending_seq();
    vk_submit_extra(cur_frame.acquired, done_sem[img], VK_NULL_HANDLE);
    VkPresentInfoKHR pi = {.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR, .waitSemaphoreCount = 1, .pWaitSemaphores = &done_sem[img],
                           .swapchainCount = 1, .pSwapchains = &g_vk.swapchain, .pImageIndices = &img};
    uint64_t t_present = SDL_GetTicksNS();
    VkResult r = vkQueuePresentKHR(g_vk.queue, &pi);
    g_blocked_ns += SDL_GetTicksNS() - t_present;
#ifdef __ANDROID__
    if (r == VK_SUBOPTIMAL_KHR) r = VK_SUCCESS;  // (every frame, for that quarter turn; a new size: vk_frame_begin)
    if (r == VK_ERROR_SURFACE_LOST_KHR) g_surface_lost = true;
#endif
    if (r == VK_ERROR_OUT_OF_DATE_KHR || r == VK_SUBOPTIMAL_KHR) recreate_swapchain();
    cur_frame.ok = false;
    if (shot_path && hdr) {
        vk_wait_seq(seq);
        uint32_t w, h;
        uint8_t *px = malloc((uint64_t)g_vk.sc_extent.width * g_vk.sc_extent.height * 4);
        vk_hdr_shot_convert(&shot, px, &w, &h);
        vk_save_png(shot_path, px, w, h);
        free(px);
        if (sc_check.ptr) vk_hdr_shot_check(&sc_check, g_vk.sc_extent.width, g_vk.sc_extent.height);
    } else if (shot_path) {
        vk_wait_seq(seq);
        uint32_t w = g_vk.sc_extent.width, h = g_vk.sc_extent.height;
        uint8_t *px = shot.ptr;
        bool bgr = g_vk.sc_format == VK_FORMAT_B8G8R8A8_UNORM || g_vk.sc_format == VK_FORMAT_B8G8R8A8_SRGB;
        for (uint64_t i = 0; bgr && i < (uint64_t)w * h; i++) { uint8_t t = px[i * 4]; px[i * 4] = px[i * 4 + 2]; px[i * 4 + 2] = t; }
        for (uint64_t i = 0; i < (uint64_t)w * h; i++) px[i * 4 + 3] = 255;
        vk_save_png(shot_path, px, w, h);
    }
}

void vk_save_png(const char *path, const uint8_t *rgba, uint32_t w, uint32_t h) {
    SDL_Surface *s = SDL_CreateSurfaceFrom((int)w, (int)h, SDL_PIXELFORMAT_ABGR8888, (void *)rgba, (int)w * 4);
    if (!s || !SDL_SavePNG(s, path)) LOG("[vk] saving %s failed: %s\n", path, SDL_GetError());
    else LOG("[vk] saved %s (%ux%u)\n", path, w, h);
    SDL_DestroySurface(s);
}

// ================================================================== game presentation (backend_present)
// Draws the game's image into the window with the widescreen crop, then the overlay menu.
extern void vk_present_draw(VkCommandBuffer cb, TexBackend *b, float vx, float vy, float vw, float vh, const float pv[8]);
void renderer_submit(void);
void renderer_set_scale(float sx, float sy);
uint64_t renderer_present_count(void);
void renderer_save_texture_tex(TexBackend *b, const char *path);

static uint64_t frames, total_frames, g_frame_counter;
uint64_t renderer_present_count(void) { return total_frames; }
uint64_t vk_frame_counter(void) { return g_frame_counter; }
static float g_shot_crop[4] = {0, 0, 1, 1};
static double last_fps_time;
static NvnTexture *g_last_presented;
static _Atomic int g_stereo_shown;  // (the window's STEREO_* now)
static _Atomic uint32_t g_game_shape_bits;  // (its width over its height, in pixels)
static _Atomic uint32_t g_game_rect_bits[4];  // where the game's image is in the window, 0..1: x, y, width, height

const float *vk_shot_crop(void) { return g_shot_crop; }

// Stereoscopic 3D: a place in the window (0..1 across it) in the picture shown to each eye, from either of the two;
// *shape: that picture's width over the window's
float vk_stereo_x(float x, float *shape) {
    int m = g_stereo_shown;
    if (shape) *shape = m == STEREO_FULL ? 0.5f : 1;
    if (!m) return x;
    x *= 2;
    return x >= 1 ? x - 1 : x;
}

// The game's image in the window, as fractions of its size (runtime/hle/menumouse.c: the pointer over the game's menus)
void vk_game_rect(float r[4]) {
    for (int i = 0; i < 4; i++) {
        uint32_t b = g_game_rect_bits[i];
        memcpy(&r[i], &b, 4);
    }
    if (r[2] <= 0 || r[3] <= 0) r[0] = r[1] = 0, r[2] = r[3] = 1;  // (nothing presented yet)
}

// The 16:9 middle of it, where the game's menus are; the pause screens stretched across a wider window (pause_fill): all
// of it sideways
void vk_menu_rect(float r[4]) {
    extern bool renderer_pause_fill(void);
    vk_game_rect(r);
    uint32_t b = g_game_shape_bits;
    float shape;
    memcpy(&shape, &b, 4);
    if (!(shape > 0.1f)) return;
    const float want = 16.0f / 9.0f;
    if (shape > want && !renderer_pause_fill()) r[0] += r[2] * (1 - want / shape) / 2, r[2] *= want / shape;
    else if (shape < want) r[1] += r[3] * (1 - shape / want) / 2, r[3] *= shape / want;
}

static void stop_at_close(void);
void backend_present(NvnTexture *t);
void backend_represent(void) {
    if (g_last_presented) backend_present(g_last_presented);
    else SDL_Delay(16);
}

void backend_present(NvnTexture *t) {
    stop_at_close();
    g_last_presented = t;
    TexBackend *b = vk_tex(t, true);
    b->presented = true;
    vk_end_pass();
    texmods_dump_frame();  // (no pass open here)
    extern TexBackend *vk_stereo_frame(const NvnTexture *t, TexBackend *b);
    extern int vk_stereo_mode(void);
    const int stereo = vk_stereo_mode();
    TexBackend *left = vk_stereo_frame(t, b);  // (stereoscopic 3D: the right eye drawn into b, the left one's picture)
    g_stereo_shown = stereo;
    static const float black[4] = {0, 0, 0, 1};
    uint64_t t0 = SDL_GetTicksNS();
    {   // (test) LARECOMP_HDR_TOGGLE_AT=<frame>,...: the Video tab's HDR row flipped at those frames
        static const char *e = (const char *)1;
        if (e == (const char *)1) e = getenv("LARECOMP_HDR_TOGGLE_AT");
        for (const char *p = e; p && *p;) {
            if (strtoull(p, (char **)&p, 10) == total_frames) g_settings.hdr = !g_settings.hdr, LOG("[hdr] test: HDR %s\n", g_settings.hdr ? "on" : "off");
            while (*p == ',') p++;
        }
    }
    // HDR: the swapchain goes by what this frame was drawn with (the game's targets as they were made), the targets
    // by the setting from the next frame on - so a frame drawn for HDR goes out as HDR, and the other way round, also
    // the frame the Video tab's HDR row changes
    static bool targets_hdr;
    g_frame_wants_hdr = targets_hdr;
    bool have = vk_frame_begin(black);
    g_frame_wants_hdr = false;  // (asked for this frame only: the start screen's stay SDR)
    extern void renderer_set_hdr(bool on);  // (textures.c: the game's full-size sRGB targets as RGBA16F from now on)
    targets_hdr = g_settings.hdr && g_vk.colorspace_ext && g_vk.hdr_offered;
    renderer_set_hdr(targets_hdr);
    uint64_t nd = SDL_GetTicksNS() - t0;
    if (nd > 30000000) {
        static int warned;
        if (warned++ < 20) LOG("[vk] acquire blocked %llums\n", (unsigned long long)(nd / 1000000));
    }
    if (have) {
        double dw = g_vk.sc_extent.width, dh = g_vk.sc_extent.height;
        // (stereoscopic 3D: each eye laid out in a window of its own - at half width this window's size, squeezed into its
        // half after; at full width half this window)
        const double part = stereo ? dw / 2 : 0;
        if (stereo == STEREO_FULL) dw = floor(dw / 2);
        extern bool widescreen_allowed(void);  // runtime/hle/game.c
        // render scale + placement in the window: runtime/nvn/output_scale.c (Video tab "Internal resolution");
        // no GPU timer here (-1): dynamic resolution goes by the frame time. The scale is of the presented image's
        // own size (MPR: 1600x900), so Match display renders the 3D at the window's resolution.
        OutScale os;
        output_scale(dw, dh, t->width, t->height, widescreen_allowed(), SDL_GetTicksNS() / 1e9, -1, &os);
        double sx = os.sx, sy = os.sy, vx = os.vx, vy = os.vy, vw = os.vw, vh = os.vh, shape = os.shape;
        float crop[4] = {0, 0, 1, 1};  // uv origin and size (the whole image)
        (void)shape;
        {   // a new window size, game image size or setting: the render size in the log
            static double pdw, pdh, psx, psy;
            static uint32_t pbw, pbh;
            if (dw != pdw || dh != pdh || sx != psx || sy != psy || t->width != pbw || t->height != pbh)
                LOG("[scale] frame %llu window %.0fx%.0f, game image %ux%u -> render %ux%u (scale %.3f)\n",
                    (unsigned long long)total_frames, dw, dh, t->width, t->height, (unsigned)lround(t->width * sx),
                    (unsigned)lround(t->height * sy), sy);
            pdw = dw, pdh = dh, psx = sx, psy = sy, pbw = t->width, pbh = t->height;
        }
        renderer_set_scale((float)sx, (float)sy);
        {
            const float r[4] = {(float)(vx / dw), (float)(vy / dh), (float)(vw / dw), (float)(vh / dh)};
            for (int i = 0; i < 4; i++) {
                uint32_t b;
                memcpy(&b, &r[i], 4);
                g_game_rect_bits[i] = b;
            }
            const float shape_now = (float)(vw / vh);
            uint32_t sb;
            memcpy(&sb, &shape_now, 4);
            g_game_shape_bits = sb;
        }
        VkCommandBuffer cb = vk_cmd();
        float pv[8] = {renderer_origin_lower_left() ? 1.0f : 0.0f, 0, 0, 0, crop[0], crop[1], crop[2], crop[3]};
        memcpy(g_shot_crop, crop, sizeof crop);
        if (stereo) {
            extern void vk_present_part(float x0, float kx);
            for (int i = 0; i < 2; i++) {  // (the left eye's picture at the left, unless Swap eyes)
                vk_present_part(i == (g_settings.stereo_swap ? 1 : 0) ? 0 : (float)part, (float)(part / dw));
                vk_present_draw(cb, i == 0 && left ? left : b, (float)vx, (float)vy, (float)vw, (float)vh, pv);
            }
            vk_present_part(0, 1);
        } else
        vk_present_draw(cb, b, (float)vx, (float)vy, (float)vw, (float)vh, pv);
        static long menu_at = -1;
        if (menu_at < 0) menu_at = getenv("LARECOMP_MENU_AT") ? atol(getenv("LARECOMP_MENU_AT")) : 0;
        if (menu_at && (long)total_frames + 1 == menu_at) { extern void menu_test_open(void); menu_test_open(); }
        if (stereo) {  // (the menu once, laid over both eyes)
            vk_stereo_menu_begin(cb, (uint32_t)dw, (uint32_t)dh);
            menu_render((void *)cb, (uint32_t)dw, (uint32_t)dh);
            vk_stereo_menu_end(cb);
        } else {
            if (cur_frame.hdr) vk_hdr_menu_begin(cb);  // (an HDR frame: the menu as SDR in an image of its own, laid over)
            menu_render((void *)cb, g_vk.sc_extent.width, g_vk.sc_extent.height);
            if (cur_frame.hdr) vk_hdr_menu_end(cb);
        }
        static long win_shot = -1;
        if (win_shot < 0) win_shot = getenv("LARECOMP_WINDOW_SHOT") ? atol(getenv("LARECOMP_WINDOW_SHOT")) : 0;
        bool shot = win_shot && (long)total_frames + 1 == win_shot;
        extern char g_window_shot_request[256];  // ("shot" in LARECOMP_HOST_INPUT, runtime/hle/input.c: this frame here)
        static char requested[256];
        if (!shot && g_window_shot_request[0]) {
            snprintf(requested, sizeof requested, "%s", g_window_shot_request);
            g_window_shot_request[0] = 0;
        } else {
            requested[0] = 0;
        }
        const char *shot_path = getenv("LARECOMP_SHOT_PATH");  // (parallel test runs: each its own, tools/shot.sh)
        vk_frame_end(shot ? (shot_path ? shot_path : "build/window.png") : requested[0] ? requested : NULL);
        vk_astc_gpu_check_run();  // (LARECOMP_ASTC_CHECK)
        if (shot && getenv("LARECOMP_EXIT_AFTER_SHOT")) { fflush(stderr); _exit(0); }
    } else {
        renderer_submit();
    }
    extern void vk_prof_frame(uint64_t frame, uint64_t present_ns);
    vk_prof_frame(total_frames, SDL_GetTicksNS() - t0);
    frames++;
    total_frames++;
    g_frame_counter++;
    extern void vk_pace_frame(void);
    vk_pace_frame();  // (exec.c: the game's 30 fps mode when frames don't fit 60)
    extern void vk_textures_late(void);
    vk_textures_late();  // (textures.c: the largest levels of textures just come into view)
    extern void vk_readbacks_poll(void);
    vk_readbacks_poll();  // (exec.c: texture -> buffer copies whose submissions are done, into guest memory)
    extern void input_frame(uint64_t frame);
    input_frame(total_frames);
    static long slow_ms = -1;
    if (slow_ms < 0) slow_ms = getenv("LARECOMP_SLOW_FRAME_MS") ? atol(getenv("LARECOMP_SLOW_FRAME_MS")) : 0;
    static long slow_until = -1;  // LARECOMP_SLOW_FRAME_UNTIL=<frame>: the stall ends there (frame pacing recovery tests)
    if (slow_until < 0) slow_until = getenv("LARECOMP_SLOW_FRAME_UNTIL") ? atol(getenv("LARECOMP_SLOW_FRAME_UNTIL")) : 0;
    static long slow_from = -1;  // LARECOMP_SLOW_FRAME_FROM=<frame> (2600)
    if (slow_from < 0) slow_from = getenv("LARECOMP_SLOW_FRAME_FROM") ? atol(getenv("LARECOMP_SLOW_FRAME_FROM")) : 2600;
    if (slow_ms > 0 && (long)total_frames > slow_from && (!slow_until || (long)total_frames < slow_until)) SDL_Delay((Uint32)slow_ms);
    extern void fnprof_frame(uint64_t frame);
    fnprof_frame(total_frames);
    extern void reboot_test_frame(uint64_t frame);  // runtime/main.c (LARECOMP_REBOOT_AT)
    reboot_test_frame(total_frames);
    extern void vk_level_change_check(void);
    vk_level_change_check();
    static long shot_every = -1;
    if (shot_every < 0) { const char *e = getenv("LARECOMP_SCREENSHOT_EVERY"); shot_every = e ? atol(e) : 0; }
    extern bool g_debug_frame;
    static long debug_at = -1;
    if (debug_at < 0) { const char *e = getenv("LARECOMP_DEBUG_FRAME"); debug_at = e ? atol(e) : 0; }
    extern volatile int g_debug_frame_request;
    if (g_debug_frame_request) {  // F9: the next frame, into build/f9_<frame>/ (captures don't overwrite each other)
        g_debug_frame_request = 0;
        debug_at = (long)total_frames + 1;
        extern void vk_debug_capture_dir(const char *dir);
        char dir[64];
        snprintf(dir, sizeof dir, "build/f9_%ld", debug_at);
        vk_debug_capture_dir(dir);
    }
    // LARECOMP_DEBUG_FRAMES=<n> (with LARECOMP_DEBUG_FRAME / F9): dump n consecutive frames (build/pass_<frame>_NNN.png)
    static long debug_n = -1;
    if (debug_n < 0) { const char *e = getenv("LARECOMP_DEBUG_FRAMES"); debug_n = e && atol(e) > 1 ? atol(e) : 1; }
    g_debug_frame = debug_at && total_frames >= (uint64_t)debug_at && total_frames < (uint64_t)debug_at + (uint64_t)debug_n;
    {   // LARECOMP_GPUPROF_AT=<frame>[,<frame>...]: GPU time per pass of those frames ("[gpuprof]" in the log)
        extern bool g_gpuprof_frame;
        extern void vk_gpuprof_report(void);
        if (g_gpuprof_frame) { g_gpuprof_frame = false; vk_gpuprof_report(); }
        const char *e = getenv("LARECOMP_GPUPROF_AT");
        for (const char *p = e; p && *p;) {
            long at = strtol(p, (char **)&p, 10);
            if (at == (long)total_frames) { g_gpuprof_frame = true; break; }
            if (*p == ',') p++; else break;
        }
    }
    if (g_debug_frame) LOG("===== debug frame %llu =====\n", (unsigned long long)total_frames);
    {   // LARECOMP_SHOT_AT=<frame>,<frame>,... (ascending): the game image at those frames -> build/frames/frame_N.png
        // (or LARECOMP_SHOT_DIR/frame_N.png: runs side by side each keep their own)
        static const char *next, *dir;
        static int init;
        if (!init) {
            init = 1;
            next = getenv("LARECOMP_SHOT_AT");
            dir = getenv("LARECOMP_SHOT_DIR") ? getenv("LARECOMP_SHOT_DIR") : "build/frames";
            if (next) mkdir(dir, 0755);
        }
        while (next && *next) {
            long at = strtol(next, (char **)&next, 10);
            if ((long)total_frames < at) { while (next > getenv("LARECOMP_SHOT_AT") && next[-1] != ',') next--; break; }
            if ((long)total_frames == at) {
                char path[512];
                snprintf(path, sizeof path, "%s/frame_%05llu.png", dir, (unsigned long long)total_frames);
                renderer_save_texture_tex(b, path);
                if (left) {  // (stereoscopic 3D: that was the right eye)
                    snprintf(path, sizeof path, "%s/frame_%05llu_left.png", dir, (unsigned long long)total_frames);
                    renderer_save_texture_tex(left, path);
                }
            }
            if (*next == ',') next++;
        }
    }
    static long shot_from = -1;
    if (shot_from < 0) { const char *e = getenv("LARECOMP_SCREENSHOT_FROM"); shot_from = e ? atol(e) : 0; }
    if (shot_every && total_frames % shot_every == 0 && (long)total_frames >= shot_from) {
        char path[256];
        if (shot_from) mkdir("build/frames", 0755);
        snprintf(path, sizeof path, shot_from ? "build/frames/frame_%05llu.png" : "build/frame_%05llu.png",
                 (unsigned long long)total_frames);
        renderer_save_texture_tex(b, path);
        // a series (SCREENSHOT_FROM) runs on until LARECOMP_WINDOW_SHOT exits
        if (getenv("LARECOMP_EXIT_AFTER_SHOT") && !shot_from) { fflush(stderr); _exit(0); }
    }
    double now = SDL_GetTicks() / 1000.0;
    static double fps_iv = -1, prev_present, max_gap;
    if (fps_iv < 0) fps_iv = getenv("LARECOMP_FPS_INTERVAL") ? atof(getenv("LARECOMP_FPS_INTERVAL")) : 2.0;
    if (prev_present > 0 && now - prev_present > max_gap) max_gap = now - prev_present;
    prev_present = now;
    if (now - last_fps_time >= fps_iv) {
        extern const char *game_level_name(void);
        uint64_t st0 = SDL_GetTicksNS();
        if (last_fps_time > 0)
            LOG("[vk] t=%.1f frame %llu %.1f fps max %.0fms level %s (%s)\n", now, (unsigned long long)total_frames,
                frames / (now - last_fps_time), max_gap * 1000.0, game_level_name(), renderer_stats());
        static int ntime;
        if (getenv("LARECOMP_TICK_LOG") && ntime++ < 20) LOG("[vk] (stats took %.2f ms)\n", (SDL_GetTicksNS() - st0) / 1e6);
        max_gap = 0;
        frames = 0;
        last_fps_time = now;
    }
}

// ================================================================== UI thread
void vk_exec_init(void);
void vk_shaders_init(void);

// The window closed: the game's render thread stops at its next frame before exit() begins (issue #160: exit() had taken
// Steam's overlay layer down while the game still presented through it - a crash report at every close on a Deck).
static _Atomic int g_closing;  // 1: asked, 2: stopped
static void stop_at_close(void) {  // (the render thread, holding nothing)
    if (!g_closing) return;
    g_closing = 2;
    for (;;) SDL_Delay(1000);
}

// The refresh rate of the display the window is on, for "Frame rate: Match display" (runtime/hle/game.c): looked up once a
// second, which catches a window moved to another display, a mode changed in the system's settings and a TV that wakes up
// at another rate alike. (The UI thread: SDL's display functions belong to it.)
void display_rate_update(SDL_Window *w) {  // (the start screen's loop too: runtime/ui/launcher.mm)
    extern void game_set_display_rate(float hz);
    static uint64_t next;
    uint64_t now = SDL_GetTicksNS();
    if (!w || now < next) return;
    next = now + 1000000000ull;
    const SDL_DisplayMode *dm = SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(w));
    if (dm) game_set_display_rate(dm->refresh_rate_denominator ? (float)dm->refresh_rate_numerator / (float)dm->refresh_rate_denominator
                                                               : dm->refresh_rate);
}

static void close_game(void) {
    g_closing = 1;
    for (int i = 0; i < 100 && g_closing != 2; i++) SDL_Delay(5);  // (half a second at most: it may be stuck itself)
    exit(0);
}

// exit() from any thread: let the GPU finish, keep the pipeline cache, then end the process without the DLL
// teardown (driver / validation-layer threads can stall it for minutes while the game's threads still run).
static void quick_exit_handler(void) {
    static int trace = -1;
    if (trace < 0) trace = getenv("LARECOMP_VK_TRACE") != NULL;
    if (trace) LOG("[vk] exit: waiting for the GPU\n");
    if (g_vk.dev) {
        vkDeviceWaitIdle(g_vk.dev);
        if (trace) LOG("[vk] exit: saving the pipeline cache\n");
        vk_pipeline_cache_save();
        vk_preload_exit();
    }
    recomp_saves_finish();  // (save sync: a save that changed goes up - a few seconds at most; runtime/save_sync.c)
    if (trace) LOG("[vk] exit: terminating\n");
    fflush(stdout);
    fflush(stderr);
    plat_terminate();
}

#ifdef VKGL
// Video > Graphics API (or LARECOMP_RENDERER=vulkan|opengl): Vulkan where the system has a loader and a Vulkan 1.1 GPU
// (a throwaway instance says), else OpenGL through runtime/nvn/gl. Decided before the window is made: its kind differs.
static void choose_api(void) {
    const char *e = getenv("LARECOMP_RENDERER");
    int want = e ? (!strcmp(e, "opengl") || !strcmp(e, "gl") ? RENDERER_OPENGL : !strcmp(e, "vulkan") ? RENDERER_VULKAN : RENDERER_AUTO)
                 : g_settings.renderer;
    char why[256] = "";
    if (want != RENDERER_OPENGL) {
        bool ok = vkfn_load_vulkan();
        if (!ok) snprintf(why, sizeof why, "no Vulkan loader");
        else {
            VkApplicationInfo app = {.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO, .apiVersion = VK_API_VERSION_1_1};
            VkInstanceCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO, .pApplicationInfo = &app};
            VkInstance inst = VK_NULL_HANDLE;
            VkResult r = vkCreateInstance(&ci, NULL, &inst);
            uint32_t best = 0, n = 0;
            if (r == VK_SUCCESS) {
                vkfn_load_instance(inst);
                vkEnumeratePhysicalDevices(inst, &n, NULL);
                VkPhysicalDevice pd[16];
                if (n > 16) n = 16;
                vkEnumeratePhysicalDevices(inst, &n, pd);
                for (uint32_t i = 0; i < n; i++) {
                    VkPhysicalDeviceProperties p;
                    vkGetPhysicalDeviceProperties(pd[i], &p);
                    if (p.apiVersion > best) best = p.apiVersion;
                }
                vkDestroyInstance(inst, NULL);
            }
            ok = r == VK_SUCCESS && best >= VK_API_VERSION_1_1;
            if (r != VK_SUCCESS) snprintf(why, sizeof why, "no Vulkan driver (vkCreateInstance: %d)", r);
            else if (!ok) snprintf(why, sizeof why, n ? "the GPU's Vulkan driver is older than 1.1" : "no Vulkan GPU");
        }
        if (ok || want == RENDERER_VULKAN) {
            LOG("[vk] graphics API: Vulkan%s%s\n", ok ? "" : " (chosen in Graphics > Graphics API, though: ", ok ? "" : why);
            if (!ok) LOG(")\n");
            return;
        }
    }
    g_vk.gl = true;
    vkfn_load_gl();
    LOG("[vk] graphics API: OpenGL (%s)\n", want == RENDERER_OPENGL ? (e ? "LARECOMP_RENDERER" : "chosen in Graphics > Graphics API") : why);
}
#endif

#if defined(__linux__) && !defined(__ANDROID__) && !defined(VKGL)
// The Vulkan loader finds the GPU's driver through its manifest files (/usr/share/vulkan/icd.d and the like); finding
// none, it offers no window surfaces and the window can't be made: "Installed Vulkan doesn't implement the
// VK_KHR_surface extension" (#193: a Steam Deck in Desktop Mode, where vulkaninfo found the driver - a test run with
// VK_DRIVER_FILES naming no file gives the same message). Then what the loader was given goes in the log, and two ways
// of hiding the driver are undone for this run: driver variables that lead to none, a data path without /usr/share.
static bool vk_driver_found(void) {
    uint32_t n = 0;
    if (vkEnumerateInstanceExtensionProperties(NULL, &n, NULL) != VK_SUCCESS || !n) return false;
    VkExtensionProperties *e = calloc(n, sizeof *e);
    bool found = false;
    if (vkEnumerateInstanceExtensionProperties(NULL, &n, e) >= VK_SUCCESS)
        for (uint32_t i = 0; i < n && !found; i++) found = !strcmp(e[i].extensionName, VK_KHR_SURFACE_EXTENSION_NAME);
    free(e);
    return found;
}

static void vk_find_driver(void) {
    if (vk_driver_found()) return;
    char lib[512] = "?";  // (the loader this process has: its line in the memory map)
    FILE *maps = fopen("/proc/self/maps", "r");
    for (char line[1024]; maps && fgets(line, sizeof line, maps);) {
        char *p = strstr(line, "libvulkan"), *path = strchr(line, '/');
        if (p && path && path < p) {
            line[strcspn(line, "\n")] = 0;
            snprintf(lib, sizeof lib, "%s", path);
            break;
        }
    }
    if (maps) fclose(maps);
    uint32_t v = VK_API_VERSION_1_0;  // (a 1.0 loader has no vkEnumerateInstanceVersion)
    PFN_vkEnumerateInstanceVersion eiv = (PFN_vkEnumerateInstanceVersion)vkGetInstanceProcAddr(NULL, "vkEnumerateInstanceVersion");
    if (eiv) eiv(&v);
    LOG("[vk] the Vulkan loader (%s, %u.%u.%u) finds no GPU driver. What it was given:\n",
        lib, VK_API_VERSION_MAJOR(v), VK_API_VERSION_MINOR(v), VK_API_VERSION_PATCH(v));
    static const char *vars[] = {"VK_DRIVER_FILES", "VK_ICD_FILENAMES", "VK_ADD_DRIVER_FILES", "VK_LOADER_DRIVERS_SELECT",
                                 "VK_LOADER_DRIVERS_DISABLE", "XDG_DATA_DIRS", "XDG_CONFIG_DIRS", "LD_LIBRARY_PATH", "LD_PRELOAD"};
    for (size_t i = 0; i < sizeof vars / sizeof *vars; i++)
        LOG("[vk]   %s=%s\n", vars[i], getenv(vars[i]) ? getenv(vars[i]) : "(not set)");
    static const char *dirs[] = {"/usr/share/vulkan/icd.d", "/usr/local/share/vulkan/icd.d", "/etc/vulkan/icd.d"};
    for (size_t i = 0; i < sizeof dirs / sizeof *dirs; i++) {
        DIR *d = opendir(dirs[i]);
        if (!d) continue;
        char names[512] = "";
        for (struct dirent *e; (e = readdir(d));)
            if (strstr(e->d_name, ".json")) snprintf(names + strlen(names), sizeof names - strlen(names), " %s", e->d_name);
        closedir(d);
        LOG("[vk]   %s:%s\n", dirs[i], names[0] ? names : " (no driver files)");
    }
    static const char *drv[] = {"VK_DRIVER_FILES", "VK_ICD_FILENAMES", "VK_LOADER_DRIVERS_SELECT", "VK_LOADER_DRIVERS_DISABLE"};
    bool set = false;
    for (size_t i = 0; i < sizeof drv / sizeof *drv; i++) set |= getenv(drv[i]) != NULL;
    if (set) {
        for (size_t i = 0; i < sizeof drv / sizeof *drv; i++) unsetenv(drv[i]);
        if (vk_driver_found()) {
            LOG("[vk] a driver is found without VK_DRIVER_FILES, VK_ICD_FILENAMES and VK_LOADER_DRIVERS_*: left out for this run\n");
            return;
        }
    }
    const char *x = getenv("XDG_DATA_DIRS");
    char *was = x ? strdup(x) : NULL, path[4096];
    snprintf(path, sizeof path, "%s%s/usr/local/share:/usr/share", was && *was ? was : "", was && *was ? ":" : "");
    setenv("XDG_DATA_DIRS", path, 1);
    if (vk_driver_found()) LOG("[vk] a driver is found with /usr/share added to XDG_DATA_DIRS: added for this run\n");
    else {
        if (was) setenv("XDG_DATA_DIRS", was, 1);
        else unsetenv("XDG_DATA_DIRS");
        LOG("[vk] still no GPU driver\n");
    }
    free(was);
}
#endif

void ui_window_init(void) {
    if (window) return;
    atexit(quick_exit_handler);
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    settings_load();
    { extern void kernel_set_memory_layout(int gb); kernel_set_memory_layout(g_settings.game_memory); }  // (once)
    { extern void discord_start(void); discord_start(); }  // (the Discord status: runtime/discord.c)
    { extern void ra_start(void); ra_start(); }  // (RetroAchievements: runtime/retroach.c)
    // reprimed.ini steam_controller_direct = 1: SDL drives a Steam Controller itself (its gyro too: Steam Input's
    // virtual pad has none) - for Steam Input turned off for this game (runtime/hle/motion.c)
    if (g_settings.steam_controller_direct) SDL_SetHint(SDL_HINT_JOYSTICK_HIDAPI_STEAM, "1");
#ifdef __APPLE__
    {   // SDL opens a Vulkan library of its own by name for the window's surface: make it the loader this program is
        // linked to (Homebrew's or a Vulkan SDK's could come first - two loaders, the surface on the wrong one). The
        // driver: MoltenVK as shipped in the .app (Contents/Resources/vulkan/icd.d, tools/bundle_macos.sh) or in
        // build/deps (`make deps`), unless VK_DRIVER_FILES / VK_ICD_FILENAMES name another
        Dl_info di;
        if (dladdr((void *)vkGetInstanceProcAddr, &di) && di.dli_fname) SDL_SetHint(SDL_HINT_VULKAN_LIBRARY, di.dli_fname);
        char icd[1100];
        if (!getenv("VK_DRIVER_FILES") && !getenv("VK_ICD_FILENAMES") &&
            rt_resource("vulkan/icd.d/MoltenVK_icd.json", "build/deps/share/vulkan/icd.d/MoltenVK_icd.json", icd, sizeof icd))
            setenv("VK_DRIVER_FILES", icd, 1);
    }
#endif
#ifdef __ANDROID__
    // landscape only (either way up), as the manifest says: SDL otherwise turns a resizable window's activity to any
    // orientation, and a phone held upright rendered the game letterboxed in a 1080x2400 swapchain
    SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
#endif
    // never the system's on-screen keyboard: ours (runtime/ui/osk.mm) types for a controller. SDL brings up Steam's
    // whenever text input starts - on a Deck, each time a menu opened (menu.mm starts text input while it's up)
    SDL_SetHint(SDL_HINT_ENABLE_SCREEN_KEYBOARD, "0");
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) FATAL("SDL_Init: %s\n", SDL_GetError());
#ifdef __ANDROID__
    // SDL 3.4's SDL_WaitEventTimeout never sleeps on Android: it queues its own "polled" event at each look, and any event
    // queued wakes the wait it goes into next, so the event loop (ui_run) kept a whole core busy - more than half of the
    // processor time in play (Galaxy S23+, 2026-12-31: 4.6 billion cycles a second, 2.2 without). Nothing here needs it.
    SDL_SetEventEnabled(SDL_EVENT_POLL_SENTINEL, false);
#endif
#ifdef VKGL
    choose_api();
#endif
    int win_w = 1280, win_h = 720;
    if (getenv("LARECOMP_WINDOW")) sscanf(getenv("LARECOMP_WINDOW"), "%dx%d", &win_w, &win_h);
    SDL_WindowFlags wflags = (g_vk.gl ? SDL_WINDOW_OPENGL : SDL_WINDOW_VULKAN) | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY;
    if (getenv("LARECOMP_HIDDEN")) wflags |= SDL_WINDOW_HIDDEN;
    {   // scripted test runs (user input ignored: runtime/hle/input.c input_user_blocked) open without taking the
        // keyboard focus from whatever the player is doing
        const char *v = getenv("LARECOMP_NO_USER_INPUT");
        bool scripted = v ? atoi(v) != 0 : (getenv("LARECOMP_INPUT") || getenv("LARECOMP_HOST_INPUT") || getenv("LARECOMP_BIND_TEST"));
        if (scripted) SDL_SetHint(SDL_HINT_WINDOW_ACTIVATE_WHEN_SHOWN, "0");
    }
#if defined(__linux__) && !defined(__ANDROID__) && !defined(VKGL)
    vk_find_driver();
#endif
    window = SDL_CreateWindow("Reprimed", win_w, win_h, wflags);
    if (!window && strstr(SDL_GetError(), "VK_KHR_surface"))
        FATAL("Vulkan finds no graphics driver (SDL_CreateWindow: %s): the [vk] lines above say what it was given\n", SDL_GetError());
    if (!window) FATAL("SDL_CreateWindow: %s\n", SDL_GetError());
    rt_window_icon(window);
    // the Fullscreen setting applies from the start screen on (not only once the game runs); test windows stay windows
    if (g_settings.fullscreen && !getenv("LARECOMP_WINDOW") && !getenv("LARECOMP_HIDDEN")) SDL_SetWindowFullscreen(window, true);
    create_instance();
#ifdef VKGL
    if (g_vk.gl) {
        if (!vkgl_create_surface(window, &g_vk.surface))
            FATAL("OpenGL 4.5 isn't available on this computer, and Vulkan wasn't either: update the graphics driver\n");
    } else
#endif
    if (getenv("LARECOMP_VK_HEADLESS")) {  // (speed tests) frames go to no display: macOS shows a hidden or covered window
                                            // at the display's rate at most, V-Sync off or not, and the game waits for it
        VkHeadlessSurfaceCreateInfoEXT hi = {.sType = VK_STRUCTURE_TYPE_HEADLESS_SURFACE_CREATE_INFO_EXT};
        PFN_vkCreateHeadlessSurfaceEXT make = (PFN_vkCreateHeadlessSurfaceEXT)vkGetInstanceProcAddr(g_vk.inst, "vkCreateHeadlessSurfaceEXT");
        if (!make || make(g_vk.inst, &hi, NULL, &g_vk.surface) != VK_SUCCESS) FATAL("LARECOMP_VK_HEADLESS: no headless surface\n");
        LOG("[vk] headless: frames are not shown\n");
    } else if (!SDL_Vulkan_CreateSurface(window, g_vk.inst, NULL, &g_vk.surface)) FATAL("SDL_Vulkan_CreateSurface: %s\n", SDL_GetError());
    pick_device();
    create_device();
    create_swapchain();
    vk_exec_init();
    vk_shaders_init();
    vk_astc_gpu_selftest();  // (LARECOMP_ASTC_SELFTEST only)
    pthread_t t;
    pthread_create(&t, NULL, pc_saver, NULL);
    pthread_detach(t);
    vk_shader_record_init();
    texmods_init();
}

SDL_Window *ui_window(void) { return window; }

void backend_init(void) {
    while (!atomic_load(&ui_ready)) SDL_Delay(1);
    LOG("[vk] %s, swapchain %ux%u\n", g_vk.props.deviceName, g_vk.sc_extent.width, g_vk.sc_extent.height);
}

// ---- in-place reboot (runtime/main.c teardown; main thread, guest threads stopped)
void backend_reset(void) {
    if (!g_vk.dev) return;
    vkDeviceWaitIdle(g_vk.dev);
    extern void vk_textures_reset(void);
    extern void vk_exec_reset(void);
    vk_textures_reset();
    vk_exec_reset();
    g_last_presented = NULL;
}
void backend_guest_memory_reset(void) {}  // (exec.c re-imports the heap on first use)
void backend_clear_window(void) {
    static const float black[4] = {0, 0, 0, 1};
    if (g_vk.dev && vk_frame_begin(black)) vk_frame_end(NULL);
}

int ui_run(void) {
    ui_window_init();
    vk_preload_start();  // (started without the start screen: beside the game; else done there, runtime/ui/launcher.mm)
    atomic_store(&ui_ready, true);
    for (;;) {
        if (rt_reboot_requested()) return rt_reboot_requested();  // (runtime/main.c tears the game down)
        SDL_Event e;
        // the events waiting, then the rest of the loop: a pad streaming events (the Steam Deck's controller) kept a
        // wait-until-quiet loop from ever ending - no reboot (Quit to Start Screen), rumble or mouse capture updates
        int nev = 0;
        // (a step of this loop taking long - SDL's event pump, rumble, the mouse capture - holds up the controls, and
        // with SDL's joystick lock held anything else asking SDL about a controller: the play log says which, and
        // when the window gains or loses focus)
        static int nslow;
        uint64_t t0 = SDL_GetTicksNS();
        bool got = SDL_WaitEventTimeout(&e, 16);
        uint64_t t1 = SDL_GetTicksNS();
        if (t1 - t0 > 100000000ull && nslow++ < 40)
            LOG("[slow] event loop: SDL took %llu ms to give the next event\n", (unsigned long long)((t1 - t0) / 1000000));
        if (got) do {
            if (e.type == SDL_EVENT_QUIT) {
                LOG("window closed\n");
                close_game();
            }
            if (e.type == SDL_EVENT_WINDOW_FOCUS_LOST || e.type == SDL_EVENT_WINDOW_FOCUS_GAINED)
                LOG("[window] focus %s (frame %llu)\n", e.type == SDL_EVENT_WINDOW_FOCUS_LOST ? "lost" : "gained",
                    (unsigned long long)vk_frame_counter());
            extern bool input_user_blocked(const SDL_Event *e);
            if (input_user_blocked(&e)) continue;  // scripted test runs: the real keyboard / mouse / pads do nothing
            extern void input_pointer_event(const SDL_Event *e);
            input_pointer_event(&e);  // (runtime/hle/input.c: the pointer hidden while a controller is played with)
            if (menu_handle_event(&e)) continue;
            input_handle_event(&e);
        } while (++nev < 256 && SDL_PollEvent(&e));
        display_rate_update(window);
        uint64_t t2 = SDL_GetTicksNS();
        extern void input_rumble_pump(void);
        input_rumble_pump();
        uint64_t t3 = SDL_GetTicksNS();
        menu_apply_window_requests(window);
        extern void input_mouse_frame(SDL_Window *w);
        input_mouse_frame(window);  // (runtime/hle/input.c: mouse aim captures the mouse while playing)
        uint64_t t4 = SDL_GetTicksNS();
        if ((t2 - t1 > 100000000ull || t3 - t2 > 100000000ull || t4 - t3 > 100000000ull) && nslow++ < 40)
            LOG("[slow] event loop: %d events %llu ms, rumble %llu ms, window and mouse %llu ms\n", nev,
                (unsigned long long)((t2 - t1) / 1000000), (unsigned long long)((t3 - t2) / 1000000),
                (unsigned long long)((t4 - t3) / 1000000));
    }
}
