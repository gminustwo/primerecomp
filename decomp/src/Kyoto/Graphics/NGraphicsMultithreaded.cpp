#include "Kyoto/Graphics/NGraphicsMultithreaded.hpp"

#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"

bool NGraphicsMultithreaded::allowed_by_driver() { return CGraphicsServerDevice::CheckCapability(kGC_1); }
