#pragma once

#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"

class CConvergence;

// Without data it gets there at once. It belongs to the caller.
CConvergence* LdrToConvergence(const SLdrConvergence& data);
