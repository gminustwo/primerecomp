#include "MetroidPrime/NPlayerOrbitTarget.hpp"

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/COrbitTargetGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"

namespace NPlayerOrbitTarget {
TUniqueId FindClosestOrbitTarget(const CStateManager& mgr, const CVector3f& position) {
  TUniqueId closest = kInvalidUniqueId;
  float closestDistance = 3.4028235e+38f; // squared
  for (const rstl::ncrc_ptr< IGameObjectSmallList >& list :
       mgr.GetObjectManager().GetGameObjectSmallList(NGameObjectList::kSL_OrbitTargets)) {
    if (!list) {
      continue;
    }
    for (const COrbitTargetGOC* target = static_cast< const TOrbitTargetList& >(*list).GetObjects().first();
         target != nullptr; target = target->GetNextTarget()) {
      const float distance = (target->GetOrbitPosition(mgr, -1) - position).MagSquared();
      if (distance < closestDistance) {
        closest = target->GetUniqueId();
        closestDistance = distance;
      }
    }
  }
  return closest;
}
} // namespace NPlayerOrbitTarget
