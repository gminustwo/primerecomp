#include "MetroidPrime/Components/CBeamGOC.hpp"

#include "Collision/CPassAllCollisionFilter.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "Kyoto/TOptionalToken.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CApplyDamageGOC.hpp"
#include "MetroidPrime/Components/CTouchableTriggerGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/SGOComponentInfo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBeam.hpp"
#include "MetroidPrime/Typedefs/CollisionFilterType/ICollisionFilterType.hpp"

static const NScriptMsg::EScriptEvent skFinished = {0x403f0f53};

static const float skSmall = 0.00001f;

COMPONENT_CASTS_SOURCE(CBeamGOC, 0x392dcdf1)

COMPONENT_TYPE_SOURCE(CBeamGOC, 0x392dcdf1)

COMPONENT_INTERFACE_SOURCE(CBeamGOC, 0x392dcdf1)

void CBeamGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xd89dfbd3:
    OnAction_Stop(mgr, msg);
    break;
  }
}

void CBeamGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
}

CBeamGOC::CBeamGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CBeamGOC::Think)
, mApplyDamageId(kInvalidUniqueId)
, mTouchableTriggerId(kInvalidUniqueId)
, mIgnoredId(kInvalidUniqueId)
, mState(kS_Starting)
, mTimeInState(0.f)
, mWantedLength(0.f)
, mLength(0.f)
, mRadius(0.f) {}

CBeamGOC::~CBeamGOC() {}

void CBeamGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  mObjectIdleSlot.reset();
}

void CBeamGOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetState(kS_Stopping);
  }
}

void CBeamGOC::Think(CStateManager& mgr, float dt) {
  const float oldLength = mLength;
  const float oldRadius = mRadius;
  mTimeInState += dt;
  switch (mState) {
  case kS_Starting:
    UpdateLength(mgr);
    UpdateRadius();
    if (mTimeInState >=
        CMath::FastMax(Properties< SLdrBeam >().x8_.GetDuration(), Properties< SLdrBeam >().x40_.GetDuration())) {
      SetState(kS_On);
    }
    break;
  case kS_On:
    UpdateLength(mgr);
    if (Properties< SLdrBeam >().xd4_ && mTimeInState >= Properties< SLdrBeam >().xd0_) {
      SetState(kS_Stopping);
    }
    break;
  case kS_Stopping:
    UpdateLength(mgr);
    UpdateRadius();
    if (mTimeInState >= Properties< SLdrBeam >().x78_.GetDuration()) {
      QueueScriptMsgs(skFinished, mgr);
      mgr.ObjectManager().DeleteEntityRequest(*this);
    }
    break;
  }
  if (!close_enough(oldLength, mLength, skSmall) || !close_enough(oldRadius, mRadius, skSmall)) {
    BuildPrimitiveShapeList(mgr);
  }
  UpdateFx(dt);
}

void CBeamGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const CGameObjectComponent* const creator = mgr.ObjectManager().GetComponentById(info.x4_);
  mIgnoredId = creator != nullptr ? creator->GetEntityUniqueId() : kInvalidUniqueId;
}

void CBeamGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (!CacheRequiredComponents()) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  BuildCollisionFilter();
  UpdateLength(mgr);
  UpdateRadius();
  mShapeData = rstl::make_ncrc_ptr< CCappedCylinderShapeData >(CalculateCappedCylinderShape());
  BuildPrimitiveShapeList(mgr);
  mEffectDescription = TOptionalToken< CParticleElectric2Description >::GetObjLocked(
      *gpResourceStore, Properties< SLdrBeam >().xc0_, EntityGOC()->GetAreaAssetId());
  if (mEffectDescription.valid()) {
    CGameArea& area = *EntityGOC()->GetArea();
    CParticleSystemParms parms(CParticleSystemParms::kSI_Default);
    parms.mExternalData = mgr.GameData()->GetParticleExternalData();
    parms.mAreaAssetId = area.GetAssetId();
    parms.mSeed = area.Random().GetSeed();
    area.Random().Next();
    mEffect.reset(NEW CParticleElectric2(EntityGOC()->GetArea()->GetSceneProxy(), *mEffectDescription, parms, false));
  }
}

bool CBeamGOC::CacheRequiredComponents() {
  const CEntityGOC& entity = *EntityGOC();
  mApplyDamageId = entity.GetFirstComponentByComponentType(EGOComponentType(0x3175df36));
  const bool damage = kInvalidUniqueId != mApplyDamageId;
  mTouchableTriggerId = entity.GetFirstComponentByComponentType(EGOComponentType(-0x6819a223));
  return damage && kInvalidUniqueId != mTouchableTriggerId;
}

void CBeamGOC::BuildCollisionFilter() {
  const rstl::rc_ptr< SLdrICollisionFilterType >& data =
      InterfaceOf< SLdrICollisionFilterType >(Properties< SLdrBeam >().xb0_);
  if (data.get() != nullptr) {
    mCollisionFilter = ICollisionFilterType::BuildFromScriptData(data)->BuildFilter();
  } else {
    mCollisionFilter = rstl::make_rc_ptr< CPassAllCollisionFilter >();
  }
}

void CBeamGOC::UpdateLength(const CStateManager& mgr) {
  const CMayaSpline& spline = Properties< SLdrBeam >().x8_;
  switch (mState) {
  case kS_Starting:
    mWantedLength = spline.EvaluateAt(mTimeInState, nullptr);
    break;
  case kS_On:
  case kS_Stopping:
    mWantedLength = spline.EvaluateAt(spline.GetMaxTime(), nullptr);
    break;
  }
  mLength = mWantedLength;
  if (close_enough(mWantedLength, 0.f, skSmall)) {
    return;
  }
  const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
  const CVector3f start = placement.mTranslation;
  const CVector3f end = start + placement.mTransform.GetColumn(2) * mWantedLength;
  NPhysicsCollision::SRayResult result;
  if (NPhysicsCollision::RayIntersection(*mgr.PhysicsWorld(), CFixedLengthRay(start, end), *mCollisionFilter, result) !=
      NCollisionRayCast::kRR_Miss) {
    mLength = result.mDistance;
  }
}

void CBeamGOC::UpdateRadius() {
  switch (mState) {
  case kS_Starting:
    mRadius = Properties< SLdrBeam >().x40_.EvaluateAt(mTimeInState, nullptr);
    break;
  case kS_On: {
    const CMayaSpline& spline = Properties< SLdrBeam >().x40_;
    mRadius = spline.EvaluateAt(spline.GetMaxTime(), nullptr);
    break;
  }
  case kS_Stopping:
    mRadius = Properties< SLdrBeam >().x78_.EvaluateAt(mTimeInState, nullptr);
    break;
  }
}

CCappedCylinderShape CBeamGOC::CalculateCappedCylinderShape() const {
  return CCappedCylinderShape(CVector3f::skZeroVector, CVector3f::skForwardVector * mLength, CTransform4f::skIdentity,
                              mRadius, IPrimitiveShape::kOS_Local);
}

void CBeamGOC::BuildPrimitiveShapeList(CStateManager& mgr) {
  TPrimitiveShapeList shapes;
  if (!close_enough(mLength, 0.f, skSmall) && !close_enough(mRadius, 0.f, skSmall)) {
    mShapeData->SetShape(CalculateCappedCylinderShape());
    shapes.push_back(mShapeData);
  }
  GetTouchableTriggerGOC(mgr)->SetPrimitiveShapeList(shapes);
}

void CBeamGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  const bool active = IsReallyActive();
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(active);
  mObjectIdleSlot = GetTouchableTriggerGOC(mgr)->AddObjectIdleCallback(
      TFunctorR< void, CStateManager&, const TUniqueId&, CTouchableTriggerGOC&, const float >(this,
                                                                                              &CBeamGOC::OnObjectIdle));
}

void CBeamGOC::OnObjectIdle(CStateManager& mgr, const TUniqueId& id, CTouchableTriggerGOC& trigger, const float dt) {
  if (id != mIgnoredId) {
    GetApplyDamageGOC(mgr)->ApplyDamage(mgr, id, kInvalidUniqueId, rstl::optional_object< CTransform4f >());
  }
}

void CBeamGOC::SetState(EState state) {
  mState = state;
  mTimeInState = 0.f;
}

void CBeamGOC::UpdateFx(float dt) {
  if (mEffect.get() == nullptr) {
    return;
  }
  const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
  const CVector3f start = placement.mTranslation;
  const CVector3f end = start + placement.mTransform.GetColumn(2) * mLength;
  mEffect->SetParticleEmission(mEffect->Beam_AllowEmission(), CParticleGen::kR_Yes);
  mEffect->Beam_SetStartAndEndLocationAndUpdateExistingParticle(start, end);
  mEffect->Update(dt, NParticle::TUpdateFlags(1));
}

CApplyDamageGOC* CBeamGOC::GetApplyDamageGOC(const CStateManager& mgr) const {
  return const_cast< CApplyDamageGOC* >(
      CApplyDamageGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mApplyDamageId)));
}

CTouchableTriggerGOC* CBeamGOC::GetTouchableTriggerGOC(const CStateManager& mgr) const {
  return const_cast< CTouchableTriggerGOC* >(
      CTouchableTriggerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTouchableTriggerId)));
}

COMPONENT_CONSTRUCT(CBeamGOC)
COMPONENT_SIZE(CBeamGOC)
