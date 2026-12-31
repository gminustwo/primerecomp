#include "MetroidPrime/Components/CAudioBusDriverInteractorGOC.hpp"

#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CComponentSpatialLookupManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CAudioBusDriverGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioBusDriverInteractor.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CSphereShapeData.hpp"
#include "rstl/algorithm.hpp"

static const CGuid skBusDriverLookup(0xf43b9daf, 0x2948, 0x4220, 0xad, 0x1f, 0x05, 0xc9, 0x6b, 0x2c, 0xdb, 0xd2);

COMPONENT_CASTS_SOURCE(CAudioBusDriverInteractorGOC, 0x2c9918ae)

COMPONENT_TYPE_SOURCE(CAudioBusDriverInteractorGOC, 0x2c9918ae)

COMPONENT_INTERFACE_SOURCE(CAudioBusDriverInteractorGOC, 0x2c9918ae)

static inline CAudioBusDriverGOC* DriverOf(CStateManager& mgr, TUniqueId id) {
  CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id);
  return component != nullptr && component->GetInterfaceType() == EComponentInterfaceType(0xd515e89d)
             ? static_cast< CAudioBusDriverGOC* >(component)
             : nullptr;
}

CAudioBusDriverInteractorGOC::CAudioBusDriverInteractorGOC(SGOComponentInfo& info)
: CGameObjectComponent(info), mThinkSlot(*this, &CAudioBusDriverInteractorGOC::Think), mEnabled(false) {
  const float range = Properties< SLdrAudioBusDriverInteractor >().x8_;
  mShapes.push_back(
      rstl::make_ncrc_ptr< CSphereShapeData >(CSphere(CVector3f::skZeroVector, __builtin_fmaxf(range, 0.1f))));
}

CAudioBusDriverInteractorGOC::~CAudioBusDriverInteractorGOC() {}

void CAudioBusDriverInteractorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mEnabled = Properties< SLdrAudioBusDriverInteractor >().xc_;
}

void CAudioBusDriverInteractorGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive() && mEnabled);
}

void CAudioBusDriverInteractorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive() && mEnabled);
}

void CAudioBusDriverInteractorGOC::OnAction_Enable(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mEnabled = true;
    mThinkSlot.SetActive(true);
  }
}

void CAudioBusDriverInteractorGOC::OnAction_Disable(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mEnabled = false;
    mThinkSlot.SetActive(false);
  }
}

void CAudioBusDriverInteractorGOC::Think(CStateManager& mgr, float dt) {
  UpdateCurrentDrivers(mgr);
  if (mDrivers.empty()) {
    return;
  }
  const CVector3f position = EntityGOC()->Placement().mTransform.GetTranslation();
  for (const TUniqueId& id : mDrivers) {
    if (CAudioBusDriverGOC* const driver = DriverOf(mgr, id)) {
      const CVector3f offset = driver->EntityGOC()->Placement().mTransform.GetTranslation() - position;
      driver->DriveValue(mgr, offset.Magnitude(), GetUniqueId());
    }
  }
}

// What is in the one and not in the other.
// Kept whole, as in the game, so that it can be compared on its own.
[[gnu::noinline, gnu::used]] static void FindMissing(const rstl::growable_reserved_vector< TUniqueId, 128 >& in,
                        const rstl::growable_reserved_vector< TUniqueId, 128 >& notIn,
                        rstl::growable_reserved_vector< TUniqueId, 128 >& out) {
  if (notIn.empty()) {
    out.insert(out.begin(), in.begin(), in.end());
    return;
  }
  for (const TUniqueId& id : in) {
    if (rstl::find(notIn.begin(), notIn.end(), id) == notIn.end()) {
      out.reserve(out.size() + 1);
      out.push_back(id);
    }
  }
}

void CAudioBusDriverInteractorGOC::UpdateCurrentDrivers(CStateManager& mgr) {
  rstl::growable_reserved_vector< TUniqueId, 128 > drivers;
  GetAudioBusDriversInRange(mgr, drivers);
  rstl::growable_reserved_vector< TUniqueId, 128 > left;
  rstl::growable_reserved_vector< TUniqueId, 128 > entered;
  FindMissing(mDrivers, drivers, left);
  FindMissing(drivers, mDrivers, entered);
  if (left.empty() && entered.empty()) {
    return;
  }
  for (const TUniqueId& id : left) {
    if (CAudioBusDriverGOC* const driver = DriverOf(mgr, id)) {
      driver->LeaveRegion(mgr, GetUniqueId());
    }
  }
  for (const TUniqueId& id : entered) {
    if (CAudioBusDriverGOC* const driver = DriverOf(mgr, id)) {
      driver->EnterRegion(mgr, GetUniqueId());
    }
  }
  mDrivers = rstl::move(drivers);
}

void CAudioBusDriverInteractorGOC::GetAudioBusDriversInRange(
    CStateManager& mgr, rstl::growable_reserved_vector< TUniqueId, 128 >& out) const {
  const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
  mgr.GameData()->GetComponentSpatialLookupManager()->GetComponentsInBounds(mgr, skBusDriverLookup, mShapes,
                                                                            placement.mTransform, placement.mScale, out);
}

void CAudioBusDriverInteractorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x595b2cf9:
    OnAction_Enable(mgr, msg);
    break;
  case 0xba3c4049:
    OnAction_Disable(mgr, msg);
    break;
  }
}

void CAudioBusDriverInteractorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

COMPONENT_CONSTRUCT(CAudioBusDriverInteractorGOC)
COMPONENT_SIZE(CAudioBusDriverInteractorGOC)
