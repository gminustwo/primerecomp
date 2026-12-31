#pragma once

#include "types.h"

// The memory of the console's graphics driver.
namespace nv {

void SetGraphicsAllocator(void* (*allocate)(ulong size, ulong alignment, void* user),
                          void (*free)(void* memory, void* user),
                          void* (*reallocate)(void* memory, ulong size, void* user), void* user);
// The same for the tools that look at the driver.
void SetGraphicsDevtoolsAllocator(void* (*allocate)(ulong size, ulong alignment, void* user),
                                  void (*free)(void* memory, void* user),
                                  void* (*reallocate)(void* memory, ulong size, void* user), void* user);
void InitializeGraphics(void* memory, ulong size);
void FinalizeGraphics();

} // namespace nv
