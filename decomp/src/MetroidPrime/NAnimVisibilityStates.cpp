#include "MetroidPrime/NAnimVisibilityStates.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/CAnimVisibilityStateGroupManagerGOC.hpp"

// In place of a bit; the names are guesses.
static const int skNotLookedUp = -1;
static const int skUnknownState = -2;

static inline CAnimVisibilityStateGroupManagerGOC* GetManager(CStateManager& mgr, const CEntityGOC& entity) {
  CStateManagerObject& objects = mgr.ObjectManager();
  return CAnimVisibilityStateGroupManagerGOC::CastToPtr(
      objects.ComponentById(entity.GetFirstComponentByInterfaceType(objects, EComponentInterfaceType(0xd34ab306))));
}

namespace NAnimVisibilityStates {
void SetVisibilityState(CStateManager& mgr, const CEntityGOC& entity, const rstl::string& state, int& bit, int& group) {
  CAnimVisibilityStateGroupManagerGOC* const manager = GetManager(mgr, entity);
  if (manager == nullptr) {
    return;
  }
  if (bit == skNotLookedUp) {
    manager->GetVisibilityStateBitAndGroupIndexForStateName(state, bit, group);
    if (bit < 0) {
      bit = skUnknownState;
    }
  }
  if (bit >= 0) {
    manager->SetVisibilityStateBit(mgr, bit, group);
  }
}

void ClearVisibilityState(CStateManager& mgr, const CEntityGOC& entity, const rstl::string& state, int& bit, int& group) {
  CAnimVisibilityStateGroupManagerGOC* const manager = GetManager(mgr, entity);
  if (manager == nullptr) {
    return;
  }
  if (bit == skNotLookedUp) {
    manager->GetVisibilityStateBitAndGroupIndexForStateName(state, bit, group);
    if (bit < 0) {
      bit = skUnknownState;
    }
  }
  if (bit >= 0) {
    manager->ClearVisibilityStateBit(mgr, bit, group);
  }
}
} // namespace NAnimVisibilityStates
