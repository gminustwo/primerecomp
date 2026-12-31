#pragma once

#include "MetroidPrime/CDamageInfo.hpp"

struct SLdrDamageInfo;

CDamageInfo LdrToDamageInfo(const SLdrDamageInfo& ldr);
