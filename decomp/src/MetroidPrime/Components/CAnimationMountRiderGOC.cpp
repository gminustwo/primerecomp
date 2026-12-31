#include "MetroidPrime/Components/CAnimationMountRiderGOC.hpp"

#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/SGOComponentInfo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimationMountRider.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/new.hpp"

static const EComponentInterfaceType skMountRiderInterface = EComponentInterfaceType(0x5453c979);

COMPONENT_CASTS_SOURCE(CAnimationMountRiderGOC, 0x5453c979)

COMPONENT_TYPE_SOURCE(CAnimationMountRiderGOC, 0x5453c979)

COMPONENT_INTERFACE_SOURCE(CAnimationMountRiderGOC, 0x5453c979)

void CAnimationMountRiderGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

void CAnimationMountRiderGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CAnimationMountRiderGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  ClearRiders(mgr);
  EntityGOC()->ClearHasMountRider();
}

CAnimationMountRiderGOC::CAnimationMountRiderGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mAnimationController(nullptr)
, mMountId(kInvalidUniqueId)
, mLastMountId(kInvalidUniqueId) {}

CAnimationMountRiderGOC::~CAnimationMountRiderGOC() {}

CAnimationMountRiderGOC* CAnimationMountRiderGOC::CreateAnimationMountRiderGOC(CStateManager& mgr,
                                                                               CEntityGOC& entity) {
  const TUniqueId id = mgr.ObjectManager().AllocateUniqueId();
  rstl::vector< SConnection, SScriptAllocator > connections;
  SScriptLinkList links;
  static const SLdrAnimationMountRider skProperties;
  SGOComponentInfo info(id, kInvalidEditorId, entity.GetAreaAssetId(), SGOComponentInfo::kAOC_Yes,
                        rstl::move(connections), rstl::move(links),
                        rstl::auto_ptr< const SGOComponentProperties >(&skProperties, false));
  CAnimationMountRiderGOC* const added = NEW CAnimationMountRiderGOC(info);
  if (added != nullptr) {
    mgr.ObjectManager().RegisterComponent(*added);
    entity.AddComponentRequest(mgr, *added);
  }
  return added;
}

void CAnimationMountRiderGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  EntityGOC()->SetHasMountRider();
}

void CAnimationMountRiderGOC::AddRider(CStateManager& mgr, CAnimationMountRiderGOC& rider) {
  if (HasRiderId(rider.GetUniqueId())) {
    return;
  }
  mRiderIds.push_back(rider.GetUniqueId());
  rider.SetMountId(mgr, GetUniqueId());
  mAddedRider.Send(mgr, rider.GetEntityUniqueId());
}

bool CAnimationMountRiderGOC::HasRiderId(TUniqueId id) const {
  return rstl::find(mRiderIds.begin(), mRiderIds.end(), id) != mRiderIds.end();
}

void CAnimationMountRiderGOC::SetMountId(CStateManager& mgr, TUniqueId id) {
  if (mMountId != id) {
    mLastMountId = mMountId;
    mMountId = id;
    mMountChanged.Send(mgr, mLastMountId, id);
  }
}

TUniqueId* CAnimationMountRiderGOC::RemoveRider(CStateManager& mgr, CAnimationMountRiderGOC& rider) {
  TUniqueId* const it = rstl::find(mRiderIds.begin(), mRiderIds.end(), rider.GetUniqueId());
  if (it != mRiderIds.end()) {
    mRiderIds.erase(it, it + 1);
    rider.SetMountId(mgr, kInvalidUniqueId);
    mRemovedRider.Send(mgr, rider.GetEntityUniqueId());
  }
  return it;
}

void CAnimationMountRiderGOC::ClearRiders(CStateManager& mgr) {
  for (TUniqueId* it = mRiderIds.begin(); it != mRiderIds.end();) {
    if (CAnimationMountRiderGOC* const rider = CastToPtr(mgr.ObjectManager().ComponentById(*it))) {
      it = RemoveRider(mgr, *rider);
    } else {
      ++it;
    }
  }
  mRiderIds.clear();
}

void CAnimationMountRiderGOC::NotifyRiderDied(CStateManager& mgr, CAnimationMountRiderGOC& rider) const {
  mRiderDied.Send(mgr, rider.GetEntityUniqueId());
  const CStateManagerObject& objects = mgr.GetObjectManager();
  const CGameObjectComponent* const mount = objects.GetComponentById(mMountId);
  if (mount == nullptr || mount->EntityGOC() == nullptr) {
    return;
  }
  const TUniqueId next = mount->EntityGOC()->GetFirstComponentByInterfaceType(objects, skMountRiderInterface);
  if (const CAnimationMountRiderGOC* const component = CastToConstPtr(objects.GetComponentById(next))) {
    component->NotifyRiderDied(mgr, rider);
  }
}

void CAnimationMountRiderGOC::GetRiderIdHierarchy(const CStateManager& mgr,
                                                  rstl::reserved_vector< TUniqueId, 6 >& riders) const {
  if (mRiderIds.empty()) {
    return;
  }
  riders = rstl::reserved_vector< TUniqueId, 6 >(mRiderIds);
  for (int i = 0; i < riders.size(); ++i) {
    if (const CAnimationMountRiderGOC* const rider =
            CastToConstPtr(mgr.GetObjectManager().GetComponentById(riders[i]))) {
      if (!rider->mRiderIds.empty()) {
        riders.insert(riders.end(), rider->mRiderIds.begin(), rider->mRiderIds.end());
      }
    }
  }
}

void CAnimationMountRiderGOC::GetAnimRiderIdHierarchy(const CStateManager& mgr,
                                                      rstl::reserved_vector< TUniqueId, 6 >& riders) const {
  for (const TUniqueId& id : mRiderIds) {
    const CAnimationMountRiderGOC* const rider = CastToConstPtr(mgr.GetObjectManager().GetComponentById(id));
    if (rider != nullptr && rider->mAnimationController != nullptr &&
        rider->mAnimationController->AcceptsSlaveAnimations()) {
      riders.push_back(id);
      rider->GetAnimRiderIdHierarchy(mgr, riders);
    }
  }
}

rstl::single_ptr< ISlot > CAnimationMountRiderGOC::AttachAddedRiderCallback(
    const TFunctorR< void, CStateManager&, const TUniqueId >& callback) {
  return mAddedRider.Connect(callback);
}

rstl::single_ptr< ISlot > CAnimationMountRiderGOC::AttachRemovedRiderCallback(
    const TFunctorR< void, CStateManager&, const TUniqueId >& callback) {
  return mRemovedRider.Connect(callback);
}

rstl::single_ptr< ISlot > CAnimationMountRiderGOC::AttachRiderDiedCallback(
    const TFunctorR< void, CStateManager&, const TUniqueId >& callback) {
  return mRiderDied.Connect(callback);
}

rstl::single_ptr< ISlot > CAnimationMountRiderGOC::AttachMountChangedCallback(
    const TFunctorR< void, CStateManager&, const TUniqueId, const TUniqueId >& callback) {
  return mMountChanged.Connect(callback);
}

COMPONENT_CONSTRUCT(CAnimationMountRiderGOC)
COMPONENT_SIZE(CAnimationMountRiderGOC)
