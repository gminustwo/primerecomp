#pragma once

#include "nvn/nvn.hpp"
#include "rstl/enum_bit_field.hpp"
#include "types.h"

void rs_nvn_log(const char* format, ...);
void rs_nvn_warning(const char* format, ...);
void rs_nvn_error(const char* format, ...);

namespace NVNUtil {

// What the graphics card uses memory for. The game has no names for the values.
enum EAccess : int {
  kA_0,
  kA_1,
  kA_2,
  kA_3,
  kA_4,
  kA_5,
  kA_6,
  kA_7,
  kA_8,
  kA_9,
  kA_10,
  kA_11,
  kA_12,
  kA_13,
  kA_Count
};
typedef rstl::enum_bit_field< EAccess, ushort, EAccess(14) > TAccess;

bool is_sync_complete(const NVNsync& sync);
bool wait_until_sync_complete(const NVNsync& sync);
int get_device_integer(const NVNdevice& device, NVNdeviceInfo info);

int get_buffer_alignment(EAccess access);
int get_buffer_alignment(TAccess access); // the largest one

uint get_mem_flags_for_sequential_cpu_access(ulong size);
uint get_mem_flags_for_random_cpu_access(ulong size);
uint get_mem_flags_for_no_cpu_access(ulong size);
uint get_mem_flags_for_descriptor_pool();
uint get_mem_flags_for_virtual_memory_pool();
uint get_mem_flags_for_physical_memory_pool();

NVNcopyRegion build_copy_region(uint x, uint y, uint z, uint width, uint height, uint depth);

} // namespace NVNUtil
