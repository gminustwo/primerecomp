#pragma once

#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrMIDINoteEventCriteria;
struct SLdrMIDINoteEventCriteriaElement;

// Which notes the listeners of a song care about.
namespace NMIDINoteEventCriteria {
// Whether one of the elements has both the key and how hard it was hit.
bool match_criterion_array(const rstl::vector< SLdrMIDINoteEventCriteriaElement, SLdrAllocator >& elements,
                           const CAudioMIDI::SNote& note);
bool match_criterion(const SLdrMIDINoteEventCriteria& criterion, const CAudioMIDI::SNote& note);
// Any note will do without criteria.
bool match_criteria(const rstl::vector< rstl::rc_ptr< SLdrMIDINoteEventCriteria >, SLdrAllocator >& criteria,
                    const CAudioMIDI::SNote& note);
} // namespace NMIDINoteEventCriteria
