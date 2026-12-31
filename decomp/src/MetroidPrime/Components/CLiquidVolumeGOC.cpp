#include "MetroidPrime/Components/CLiquidVolumeGOC.hpp"

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CDamageInfo.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CApplyDamageGOC.hpp"
#include "MetroidPrime/Components/CLiquidInhabitantGOC.hpp"
#include "MetroidPrime/Components/CPhaseRelayGOC.hpp"
#include "MetroidPrime/Components/CTouchableTriggerGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/IProjectileGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLiquidVolume.hpp"

#include <float.h>

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_Trigger = {0x4f71e042};
static const NScriptMsg::EScriptLink skSL_ApplyDamage = {0x4c0e3815};
static const NScriptMsg::EScriptLink skSL_PhaseRelay = {0xd264b925};
static const EGOComponentType skLiquidInhabitantType = EGOComponentType(0x3449a5df);

COMPONENT_CASTS_SOURCE(CLiquidVolumeGOC, 0xe1e1c49c)

CLiquidVolumeGOC::CLiquidVolumeGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CLiquidVolumeGOC::Think)
, mTrigger(nullptr)
, mPhaseRelay(kInvalidUniqueId) {}

COMPONENT_TYPE_SOURCE(CLiquidVolumeGOC, 0xe1e1c49c)

COMPONENT_INTERFACE_SOURCE(CLiquidVolumeGOC, 0xe1e1c49c)

void CLiquidVolumeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CLiquidVolumeGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

CLiquidVolumeGOC::~CLiquidVolumeGOC() {}

void CLiquidVolumeGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (CTouchableTriggerGOC* const trigger = CTouchableTriggerGOC::CastToPtr(
          mgr.ObjectManager().ComponentById(FindLinkedObject(mgr.GetObjectManager(), skSL_Trigger)))) {
    mTrigger = trigger;
    mFilterConnection = trigger->AddObjectFilter(
        TFunctorR< const NTouchableTriggerUtils::EInhabitantType, const CStateManager&, const ITouchableGOC&,
                   const CDataEnumValue&, const NTouchableTriggerUtils::EInhabitantContext >(
            this, &CLiquidVolumeGOC::CanTouchObject));
    mAddedConnection =
        trigger->AddObjectAddedCallback(TFunctorR< void, CStateManager&, const TUniqueId&, CTouchableTriggerGOC& >(
            this, &CLiquidVolumeGOC::InhabitantAdded));
    mRemovedConnection =
        trigger->AddObjectRemovedCallback(TFunctorR< void, CStateManager&, const TUniqueId&, CTouchableTriggerGOC& >(
            this, &CLiquidVolumeGOC::InhabitantRemoved));
  }
  if (Properties< SLdrLiquidVolume >().mLiquidVolumeData.x80_) {
    if (CApplyDamageGOC* const damage = CApplyDamageGOC::CastToPtr(
            mgr.ObjectManager().ComponentById(FindLinkedObject(mgr.GetObjectManager(), skSL_ApplyDamage)))) {
      damage->SetModifyDamageInfoFunctor(
          TFunctorR< void, CStateManager&, const TUniqueId, CDamageInfo& >(this, &CLiquidVolumeGOC::ModifyDamageInfo));
    }
  }
}

void CLiquidVolumeGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mPhaseRelay = FindLinkedComponent(mgr.GetObjectManager(), skSL_PhaseRelay, EComponentInterfaceType(0x25d40ac3));
  if (CPhaseRelayGOC* const relay = CPhaseRelayGOC::CastToPtr(mgr.ObjectManager().ComponentById(mPhaseRelay))) {
    relay->SetExternallyDriven(mgr, IPhaseResponderGOC::kED_Yes, CDataEnumValue::Invalid(), -1,
                               IPhaseResponderGOC::TTags());
    mThinkSlot.SetActive(ShouldThink());
  }
  if (IsReallyActive()) {
    EntityGOC()
        ->GetArea()
        ->GameObjectSmallList(NGameObjectList::kSL_LiquidVolumes)
        ->AddObject(mgr.GetObjectManager(), *this, false);
  }
}

void CLiquidVolumeGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IGameObjectSmallList* const volumes = EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_LiquidVolumes);
  if (IsReallyActive()) {
    volumes->UpdateObjectInList(mgr.GetObjectManager(), *this, NGameObjectList::kU_OnlyAdd);
  } else {
    volumes->RemoveObject(*this);
  }
  mThinkSlot.SetActive(ShouldThink());
}

void CLiquidVolumeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_LiquidVolumes)->RemoveObject(*this);
  mThinkSlot.Disconnect();
}

bool CLiquidVolumeGOC::ShouldThink() const {
  return IsReallyActive() && mPhaseRelay != kInvalidUniqueId;
}

void CLiquidVolumeGOC::Think(CStateManager& mgr, float dt) {
  if (CPhaseRelayGOC* const relay = CPhaseRelayGOC::CastToPtr(mgr.ObjectManager().ComponentById(mPhaseRelay))) {
    float depth = 0.f;
    if (mTrigger != nullptr) {
      for (const CTouchableTriggerGOC::SInhabitant& inhabitant : mTrigger->GetInhabitants()) {
        if (inhabitant.mIsPlayer) {
          const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(inhabitant.mEntityId);
          if (component != nullptr && component->EntityGOC() != nullptr) {
            if (const CLiquidInhabitantGOC* const liquid =
                    NEntityUtils::GetLiquidInhabitantGOC(mgr, *component->EntityGOC())) {
              depth = CMath::FastMax(depth, liquid->GetDepth(mgr));
            }
          }
        }
      }
    }
    const float phase =
        CMath::FastMin(CMath::FastMax(0.f, depth / Properties< SLdrLiquidVolume >().mLiquidVolumeData.x7c_), 1.f);
    relay->SetPhase(mgr, phase, OriginatorOf(*this), CDataEnumValue::Invalid(), -1, IPhaseResponderGOC::TTags());
  }
}

bool CLiquidVolumeGOC::BoundsOverlapWithVolume(const CAABox& box) const {
  return mTrigger != nullptr && NTouchableUtils::DoBoundsOverlap(box, *mTrigger, CVector3f::skZeroVector);
}

// The point above it, or false when nothing of the liquid is near.
bool CLiquidVolumeGOC::GetClosestSurfacePoint(const CStateManager& mgr, const CVector3f& position, CVector3f& point,
                                              CVector3f& normal) const {
  if (mTrigger == nullptr) {
    return false;
  }
  const TPrimitiveShapeList& shapes = mTrigger->CTouchableTriggerGOC::GetPrimitiveShapeList();
  const CEntityGOC& entity = *EntityGOC();
  const CEntityGOC::SPlacement& placement = entity.Placement();
  CVector3f closest = position;
  const CAABox bounds = NTouchableUtils::CalculatePrimitiveShapesBoundingBox(
      shapes, NTouchableUtils::SShapeTransformData(placement.mTransform, placement.mScale, CVector3f::skZeroVector));
  CVector3f above = position;
  if (above.GetY() < bounds.GetMaxPoint().GetY()) {
    above.SetY(bounds.GetMaxPoint().GetY());
  }
  bool found = false;
  float closestDistance = FLT_MAX;
  for (const rstl::ncrc_ptr< IPrimitiveShapeData >& shape : shapes) {
    CVector3f onShape;
    if (NTouchableUtils::GetClosestPositionOnShape(entity, *shape, above, &onShape)) {
      const float distance = (position - onShape).MagSquared();
      if (distance < closestDistance) {
        closest = onShape;
        found = true;
        closestDistance = distance;
      }
    }
  }
  point = closest;
  normal = CVector3f::skUpVector;
  return found;
}

const NTouchableTriggerUtils::EInhabitantType
CLiquidVolumeGOC::CanTouchObject(const CStateManager& mgr, const ITouchableGOC& other, const CDataEnumValue& tag,
                                 NTouchableTriggerUtils::EInhabitantContext context) const {
  const CEntityGOC& entity = *other.EntityGOC();
  const CLiquidInhabitantGOC* const inhabitant = NEntityUtils::GetLiquidInhabitantGOC(mgr, entity);
  if (inhabitant != nullptr && inhabitant->IsReallyActive()) {
    return NTouchableTriggerUtils::kIT_Object;
  }
  const IProjectileGOC* const projectile = NEntityUtils::GetProjectileGOC(mgr, entity);
  if (projectile != nullptr && projectile->IsReallyActive()) {
    return NTouchableTriggerUtils::kIT_Object;
  }
  return NTouchableTriggerUtils::kIT_None;
}

void CLiquidVolumeGOC::InhabitantAdded(CStateManager& mgr, const TUniqueId& id, CTouchableTriggerGOC& trigger) const {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
  if (component != nullptr && component->EntityGOC() != nullptr) {
    const CEntityGOC& entity = *component->EntityGOC();
    if (CLiquidInhabitantGOC* const inhabitant = NEntityUtils::LiquidInhabitantGOC(mgr, entity)) {
      inhabitant->EnterLiquidVolume(mgr, *this, Properties< SLdrLiquidVolume >().mLiquidVolumeData);
    }
    if (IProjectileGOC* const projectile = NEntityUtils::ProjectileGOC(mgr, entity)) {
      projectile->EnteredLiquid(mgr, GetUniqueId());
    }
  }
}

void CLiquidVolumeGOC::InhabitantRemoved(CStateManager& mgr, const TUniqueId& id, CTouchableTriggerGOC& trigger) const {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
  if (component != nullptr && component->EntityGOC() != nullptr) {
    if (CLiquidInhabitantGOC* const inhabitant = NEntityUtils::LiquidInhabitantGOC(mgr, *component->EntityGOC())) {
      inhabitant->ExitLiquidVolume(mgr, *this);
    }
  }
}

// What the liquid does to those in it depends on how deep they are.
void CLiquidVolumeGOC::ModifyDamageInfo(CStateManager& mgr, TUniqueId id, CDamageInfo& info) const {
  if (!Properties< SLdrLiquidVolume >().mLiquidVolumeData.x80_) {
    return;
  }
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
  if (component == nullptr || component->EntityGOC() == nullptr) {
    return;
  }
  const TUniqueId inhabitantId = component->EntityGOC()->GetFirstComponentByComponentType(skLiquidInhabitantType);
  if (inhabitantId == kInvalidUniqueId) {
    return;
  }
  const CLiquidInhabitantGOC* const inhabitant =
      static_cast< const CLiquidInhabitantGOC* >(mgr.ObjectManager().ComponentById(inhabitantId));
  if (inhabitant != nullptr && info.DamageOverTime().valid()) {
    NDamageUtil::CDamageOverTime& damage = *info.DamageOverTime();
    const float depth = inhabitant->GetDepth(mgr);
    const float amount = Properties< SLdrLiquidVolume >().mLiquidVolumeData.x8_.EvaluateAt(depth, nullptr);
    for (int i = 0; i < NDamageType::kDT_Count; ++i) {
      if (!(__builtin_fabsf(damage.Amount()[i]) < 0.00001f)) {
        damage.Amount()[i] = amount;
      }
    }
    damage.SetX70(Properties< SLdrLiquidVolume >().mLiquidVolumeData.x40_.EvaluateAt(depth, nullptr));
  }
}

COMPONENT_CONSTRUCT(CLiquidVolumeGOC)
COMPONENT_SIZE(CLiquidVolumeGOC)
