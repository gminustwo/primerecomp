#pragma once

#include "nn/os.hpp"
#include "types.h"

// The console's screen, as far as the engine uses it.
namespace nn {
namespace vi {

class Display;
class Layer;

void Initialize();
void Finalize();
Result OpenDefaultDisplay(Display** display);
void CloseDisplay(Display* display);
Result CreateLayer(Layer** layer, Display* display);
void DestroyLayer(Layer* layer);
Result GetNativeWindow(void** window, Layer* layer);

} // namespace vi
} // namespace nn
