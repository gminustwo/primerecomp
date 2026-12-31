#include "MetroidPrime/NLiquidVolume.hpp"

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CTouchableTriggerGOC.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/TGameObjectIterator.hpp"

namespace NLiquidVolume {

bool BoundsOverlapWithAnyLiquidVolume(const CStateManager& mgr, const CAABox& bounds) {
  TGameObjectIterator< TLiquidVolumeList > it(
      mgr.GetObjectManager().GetGameObjectSmallList(NGameObjectList::kSL_LiquidVolumes));
  while (const CLiquidVolumeGOC* const volume = it.Next()) {
    const CTouchableTriggerGOC* const trigger = volume->GetTrigger();
    if (trigger != nullptr && NTouchableUtils::DoBoundsOverlap(bounds, *trigger, CVector3f::skZeroVector)) {
      return true;
    }
  }
  return false;
}

} // namespace NLiquidVolume
