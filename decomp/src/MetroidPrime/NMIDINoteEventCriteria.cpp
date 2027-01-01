#include "MetroidPrime/NMIDINoteEventCriteria.hpp"

#include "MetroidPrime/ScriptLoader/SLdrMIDINoteEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDINoteEventCriteriaElement.hpp"

namespace NMIDINoteEventCriteria {

bool match_criterion_array(const rstl::vector< SLdrMIDINoteEventCriteriaElement, SLdrAllocator >& elements,
                           const CAudioMIDI::SNote& note) {
  for (const SLdrMIDINoteEventCriteriaElement& element : elements) {
    if (int(element.x0_) <= note.mKey && element.x4_ >= note.mKey && int(element.x8_) <= note.mVelocity &&
        element.xc_ >= note.mVelocity) {
      return true;
    }
  }
  return false;
}

bool match_criterion(const SLdrMIDINoteEventCriteria& criterion, const CAudioMIDI::SNote& note) {
  if (criterion.x30_ != 0 && criterion.x30_ != note.mChannel) {
    return false;
  }
  return match_criterion_array(criterion.x8_, note);
}

bool match_criteria(const rstl::vector< rstl::rc_ptr< SLdrMIDINoteEventCriteria >, SLdrAllocator >& criteria,
                    const CAudioMIDI::SNote& note) {
  if (criteria.empty()) {
    return true;
  }
  for (const rstl::rc_ptr< SLdrMIDINoteEventCriteria >& criterion : criteria) {
    if (criterion.get() != nullptr && match_criterion(*criterion, note)) {
      return true;
    }
  }
  return false;
}

} // namespace NMIDINoteEventCriteria
