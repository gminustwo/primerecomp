#include "Kyoto/Basics/NHardwareContext.hpp"

namespace NHardwareContext {

SClockRates::SClockRates() : mProcessor(0), mGraphics(0), mMemory(0) {}

SClockRates::SClockRates(uint processor, uint graphics, uint memory)
: mProcessor(processor), mGraphics(graphics), mMemory(memory) {}

SHardwareCode::SHardwareCode(char mode, char performance)
: mMode(mode), mPerformance(performance) {}

} // namespace NHardwareContext
