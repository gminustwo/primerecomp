#include "Kyoto/Alloc/CMemPoolSystem.hpp"

// The game keeps this with the functions in CMemoryPooled.cpp. It is on its own here because the
// checker only fills variables a unit doesn't define.
CMemPoolSystem sDefault("Default", false);
