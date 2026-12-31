#include "MetroidPrime/CTargetFilter.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/CCreatureChangePostureBehaviorGOC.hpp"
#include "MetroidPrime/Components/CLiquidInhabitantGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NEntityUtils.hpp"

// The filters: those in a liquid too, those out of it too, only those in one posture.
bool CTargetFilter::Passes(const CStateManager& mgr, const CEntityGOC& target) const {
  if (!mFilters.x0_ || !mFilters.x1_) {
    if (const CLiquidInhabitantGOC* const inhabitant = NEntityUtils::GetLiquidInhabitantGOC(mgr, target)) {
      if (!mFilters.x0_ && inhabitant->IsInLiquid()) {
        return false;
      }
      if (!mFilters.x1_ && !inhabitant->IsInLiquid()) {
        return false;
      }
    }
  }
  if (mFilters.x2_) {
    const TUniqueId id = target.GetFirstComponentByComponentType(EGOComponentType(0x97422c3f));
    if (id != kInvalidUniqueId) {
      const CCreatureChangePostureBehaviorGOC* const posture =
          static_cast< const CCreatureChangePostureBehaviorGOC* >(mgr.GetObjectManager().GetComponentById(id));
      if (posture != nullptr && posture->GetPosture() != NPosture::kP_Unknown1) {
        return false;
      }
    }
  }
  return true;
}
