#include "MetroidPrime/NAIGeneratorSelector.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAIGeneratorSelectorGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAIGeneratorSelector.hpp"

NAIGeneratorSelector::SSortByAIGeneratorSelectorPriority::SSortByAIGeneratorSelectorPriority(CStateManager& mgr)
: mMgr(&mgr) {}

bool NAIGeneratorSelector::SSortByAIGeneratorSelectorPriority::operator()(const TUniqueId& a,
                                                                          const TUniqueId& b) const {
  const CAIGeneratorSelectorGOC* const first =
      CAIGeneratorSelectorGOC::CastToPtr(mMgr->ObjectManager().ComponentById(a));
  const CAIGeneratorSelectorGOC* const second =
      CAIGeneratorSelectorGOC::CastToPtr(mMgr->ObjectManager().ComponentById(b));
  if (first == nullptr) {
    return second != nullptr;
  }
  return second != nullptr && first->GetProperties().x4c_ < second->GetProperties().x4c_;
}
