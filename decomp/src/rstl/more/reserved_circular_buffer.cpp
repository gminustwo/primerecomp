// The game has these wherever they were first used.
#include "MetroidPrime/NProductionMetrics.hpp"
#include "rstl/reserved_circular_buffer.hpp"
#include "rstl/reserved_vector.hpp"

template rstl::reserved_circular_buffer<NProductionMetrics::SFrameTimes, 60>::reserved_circular_buffer(rstl::ERV_DefaultConstructAll);
