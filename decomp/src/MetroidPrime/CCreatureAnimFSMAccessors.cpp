#include "MetroidPrime/CCreatureAnimFSMAccessors.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationMountRiderGOC.hpp"

bool CCreatureAnimFSMAccessors::IsRider(const CStateManager& mgr) const {
  const CAnimationMountRiderGOC* mountRider =
      CAnimationMountRiderGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mMountRider));
  return mountRider != nullptr && mountRider->GetMountId() != kInvalidUniqueId;
}

void CCreatureAnimFSMAccessors::GetAnimCtrlRiderHierarchy(CStateManager& mgr, THierarchy& riders) const {
  const CAnimationMountRiderGOC* mountRider =
      CAnimationMountRiderGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mMountRider));
  if (mountRider != nullptr) {
    rstl::reserved_vector< TUniqueId, 6 > ids;
    mountRider->GetAnimRiderIdHierarchy(mgr, ids);
    for (rstl::reserved_vector< TUniqueId, 6 >::iterator it = ids.begin(); it != ids.end(); ++it) {
      if (CAnimationMountRiderGOC* rider =
              CAnimationMountRiderGOC::CastToPtr(mgr.ObjectManager().ComponentById(*it))) {
        riders.push_back(rider->AnimationController());
      }
    }
  }
}
