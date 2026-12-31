#pragma once

#include "nn/vi.hpp"
#include "types.h"

// The console's window. The names of the structure's fields are guesses.
namespace NRenderContext_VI {

struct SContextInfo {
  nn::vi::Display* mDisplay;
  nn::vi::Layer* mLayer;
  void* mWindow;
};
CHECK_SIZEOF(SContextInfo, 0x18);

// False when the console can't.
bool create_context(SContextInfo& info);
bool context_attach(SContextInfo& info);
bool context_detach(SContextInfo& info);
bool context_destroy(SContextInfo& info);

} // namespace NRenderContext_VI
