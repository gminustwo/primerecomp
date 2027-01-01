#include "MetroidPrime/Typedefs/TargetSelector/CTargetSelectorActionListener.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"

CTargetSelectorActionListener::CTargetSelectorActionListener(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITargetSelector(properties) {}

CTargetSelectorActionListener::~CTargetSelectorActionListener() {}

TYPEDEF_CLASS_SOURCE(TargetSelectorActionListener, 0xe11ea3ca)
TYPEDEF_CLASS_BUILDS(TargetSelectorActionListener, TargetSelector)

void CTargetSelectorActionListener::Configure(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                                              const CEntityGOC& entity) {}

bool CTargetSelectorActionListener::IsTargetable(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                                                 const CEntityGOC& entity, const CEntityGOC& target) const {
  for (const CCreatureTargetingGOC::SBroadcast& broadcast : targeting.GetBroadcasts()) {
    const SLdrTargetSelectorActionListenerActionData* data = GetDataForAction(broadcast.mAction);
    if (!data) {
      continue;
    }
    const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(broadcast.mEntityId);
    const CEntityGOC* from = component ? component->EntityGOC() : nullptr;
    if (!from) {
      continue;
    }
    const CVector3f offset = entity.Placement().mTranslation - from->Placement().mTranslation;
    if (offset.GetX() * offset.GetX() + offset.GetY() * offset.GetY() + offset.GetZ() * offset.GetZ() >
        data->mMaxDistance * data->mMaxDistance) {
      continue;
    }
    if (data->mTargetSource && from->GetUniqueId() == target.GetUniqueId()) {
      return true;
    }
    if (data->mTargetItsTarget) {
      const TUniqueId id =
          from->GetFirstComponentByComponentType(EGOComponentType(0x2095a979)); // CCreatureTargetingGOC
      if (id != kInvalidUniqueId) {
        const CGameObjectComponent* other = const_cast< CStateManager& >(mgr).ObjectManager().ComponentById(id);
        if (other && static_cast< const CCreatureTargetingGOC* >(other)->GetTargetId() == target.GetUniqueId()) {
          return true;
        }
      }
    }
  }
  return false;
}

const SLdrTargetSelectorActionListenerActionData*
CTargetSelectorActionListener::GetDataForAction(NCreature::EBroadcastAction action) const {
  if (action != 0) {
    return nullptr;
  }
  return &GetData().mTargetSelectorActionListenerActionData;
}
