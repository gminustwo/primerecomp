#include "Kyoto/Graphics/NVNUtil.hpp"

extern "C" int vsnprintf(char* buf, size_t len, const char* format, __builtin_va_list args);

namespace {

const int kMaxMessage = 0x801;

// Nothing prints the text in this build.
void format_message(const char* prefix, ulong prefixLength, const char* format,
                    __builtin_va_list args) {
  char text[kMaxMessage];
  __builtin_memcpy(text, prefix, prefixLength);
  vsnprintf(text + prefixLength, kMaxMessage - prefixLength, format, args);
}

} // namespace

void rs_nvn_log(const char* format, ...) {
  __builtin_va_list args;
  __builtin_va_start(args, format);
  format_message("NVN:", 4, format, args);
  __builtin_va_end(args);
}

void rs_nvn_warning(const char* format, ...) {
  __builtin_va_list args;
  __builtin_va_start(args, format);
  format_message("NVN Warning: ", 12, format, args);
  __builtin_va_end(args);
}

void rs_nvn_error(const char* format, ...) {
  __builtin_va_list args;
  __builtin_va_start(args, format);
  format_message("NVN Error:", 10, format, args);
  __builtin_va_end(args);
}

namespace NVNUtil {
namespace {

struct SAccessAlignment {
  EAccess mAccess;
  int mAlignment;
};

// The largest first.
const SAccessAlignment kAlignments[] = {
    {kA_1, 0x100}, {kA_13, 0x100}, {kA_2, 0x20}, {kA_6, 0x10}, {kA_9, 0x10},
    {kA_0, 0x10},  {kA_3, 4},      {kA_10, 4},   {kA_11, 4},
};
const int kDefaultAlignment = 0x200;

} // namespace

bool is_sync_complete(const NVNsync& sync) {
  const int result = pfnc_nvnSyncWait(&sync, 0);
  return result == 0 || result == 1;
}

bool wait_until_sync_complete(const NVNsync& sync) {
  int result;
  do {
    result = pfnc_nvnSyncWait(&sync, ~0ul);
  } while (result == 2);
  return result == 0 || result == 1;
}

int get_device_integer(const NVNdevice& device, NVNdeviceInfo info) {
  int value = 0;
  pfnc_nvnDeviceGetInteger(&device, info, &value);
  return value;
}

int get_buffer_alignment(EAccess access) {
  for (const SAccessAlignment& entry : kAlignments) {
    if (ushort(entry.mAccess) == ushort(access)) {
      return entry.mAlignment;
    }
  }
  return kDefaultAlignment;
}

int get_buffer_alignment(TAccess access) {
  for (const SAccessAlignment& entry : kAlignments) {
    if (access.Has(entry.mAccess)) {
      return entry.mAlignment;
    }
  }
  return kDefaultAlignment;
}

uint get_mem_flags_for_sequential_cpu_access(ulong) { return 0x22; }

uint get_mem_flags_for_random_cpu_access(ulong size) { return size >= 0x2000 ? 0x24 : 0x22; }

uint get_mem_flags_for_no_cpu_access(ulong) { return 0x21; }

uint get_mem_flags_for_descriptor_pool() { return 0x22; }

uint get_mem_flags_for_virtual_memory_pool() { return 0x221; }

uint get_mem_flags_for_physical_memory_pool() { return 0x10c; }

NVNcopyRegion build_copy_region(uint x, uint y, uint z, uint width, uint height, uint depth) {
  NVNcopyRegion region;
  region.mX = x;
  region.mY = y;
  region.mZ = z;
  region.mWidth = width;
  region.mHeight = height;
  region.mDepth = depth;
  return region;
}

} // namespace NVNUtil
