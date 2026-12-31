#include "MetroidPrime/Components/CPickupGOC.hpp"

#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/TOptionalToken.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CPlayerState.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Components/CAnimationMountRiderGOC.hpp"
#include "MetroidPrime/Components/CExplosionGOC.hpp"
#include "MetroidPrime/Components/CRenderGOC.hpp"
#include "MetroidPrime/Components/CTouchGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NDamageUtil.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/NLightLoaders.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPickup.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRender.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/IPrimitiveShapeData.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"
#include "rstl/algorithm.hpp"

// The names are guesses.
static const NScriptMsg::EScriptAction skSA_ActivateComponent = {'ACMP'};
static const NScriptMsg::EScriptAction skSA_DeactivateComponent = {'ICMP'};
static const NScriptMsg::EScriptAction skSA_ActivateGameObject = {'ACTV'};
static const NScriptMsg::EScriptAction skSA_DeactivateGameObject = {'ICTV'};
static const NScriptMsg::EScriptEvent skSE_Loaded = {0xf03b2578};
static const NScriptMsg::EScriptEvent skSE_Respawning = {0xe2d1f9ba};
static const NScriptMsg::EScriptEvent skSE_TimeUp = {0x69405ae7};
static const NScriptMsg::EScriptEvent skSE_Touched = {0x375ab3a5};
static const NScriptMsg::EScriptEvent skSE_AcquireStarted = {0xa8886588};
static const NScriptMsg::EScriptEvent skSE_Acquired = {0xd73d05f2};
static const NScriptMsg::EScriptLink skSL_RenderObject = {0xeea46192};
static const NScriptMsg::EScriptLink skSL_TouchObject = {0x341d0e35};
static const NScriptMsg::EScriptLink skSL_DamageObject = {0xbdd7381d};
static const EComponentInterfaceType skTouchable = EComponentInterfaceType(0x3f069be4);
static const EComponentInterfaceType skTakeDamage = EComponentInterfaceType(0xbde4ab05);
static const EComponentInterfaceType skMountRider = EComponentInterfaceType(0x5453c979);

static const float skHeightAbovePlayer = 2.5f;

static inline CParticleExternalData* NewExternalData() {
  return new (CMemoryPooled::AllocPooled(0x34, true, IAllocator::ECategory(15), nullptr)) CParticleExternalData();
}

// The name is a guess.
static inline bool IsPlayerRiding(const CEntityGOC& mount, const CStateManager& mgr) {
  const CAnimationMountRiderGOC* const riders =
      CAnimationMountRiderGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(
          mount.GetFirstComponentByInterfaceType(mgr.GetObjectManager(), skMountRider)));
  if (riders != nullptr) {
    for (const TUniqueId rider : riders->GetRiderIds()) {
      if (NGOCUtils::IsPlayer(rider, mgr)) {
        return true;
      }
    }
  }
  return false;
}

namespace {
// Hands an object's damage to its pickup: shooting it takes it.
class CPickupDamageHook : public CTakeDamageGOC::ITakeDamageHook {
public:
  inline CPickupDamageHook(CPickupGOC& pickup)
  : mPickup(&pickup) {}
  void ApplyDamage(CStateManager& mgr, const NDamageUtil::SDamageParameters& parms, const CDamageInfo& info,
                   CDamageResult& result) override {
    if (IsHurtBy(mgr, info)) {
      mPickup->ApplyDamage(mgr, parms, info, result);
    }
  }
  void Heal(CStateManager& mgr, int amount) override {}
  void DeflectDamage(CStateManager& mgr, const NDamageUtil::SDamageParameters& parms, const CDamageInfo& info) override {}
  bool IsHurtBy(const CStateManager& mgr, const CDamageDescriptor& damage) const override { return true; }
  bool CanReflect(const CStateManager& mgr, const CDamageDescriptor& damage) const override { return false; }
  int GetRemainingHP(const CStateManager& mgr) const override { return 0; }
  int GetMaxHP(const CStateManager& mgr) const override { return 0; }
  bool IsAlive(const CStateManager& mgr) const override { return true; }

private:
  CPickupGOC* mPickup;
};
} // namespace

COMPONENT_CASTS_SOURCE(CPickupGOC, 0x481ea5af)

COMPONENT_TYPE_SOURCE(CPickupGOC, 0x481ea5af)

COMPONENT_INTERFACE_SOURCE(CPickupGOC, 0x481ea5af)

void CPickupGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xa621bda:
    OnAction_DisableTouch(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x47a98d52:
    OnAction_EnableTouch(mgr, msg);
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
  case 0x7c75197e:
    OnAction_ActivateAndSpawn(mgr, msg);
    break;
  case 0xac51683c:
    OnAction_FadeOut(mgr, msg);
    break;
  case 0xcb5fe618:
    OnAction_ForcePickedUp(mgr, msg);
    break;
  }
}

void CPickupGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
  EntityGOC()->GetArea()->RenderState().Connect(mUpdateRenderStateSlot);
  mUpdateRenderStateSlot.SetActive(IsReallyActive());
}

CPickupGOC::CPickupGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CPickupGOC::Think)
, mUpdateRenderStateSlot(*this, &CPickupGOC::UpdateRenderState)
, mTouchable(nullptr)
, mFadeState(AsReal(Properties< SLdrPickup >().mPickupData.xa0_) > 0.f ? kFS_In : kFS_Idle)
, mAcquiredPosition(CVector3f::skZeroVector)
, mTimeUntilRespawn(0.f)
, mAge(0.f)
, mLifetime(AsReal(Properties< SLdrPickup >().mPickupData.x9c_))
, mFadeInTime(AsReal(Properties< SLdrPickup >().mPickupData.xa0_))
, mTimeUntilVisible(AsReal(Properties< SLdrPickup >().mPickupData.xa8_))
, mTimeUntilTouchable(AsReal(Properties< SLdrPickup >().mPickupData.xb0_))
, mIdleEffectData(NewExternalData())
, mRenderGOC(nullptr)
, mMovementState(kMS_None)
, mStartPosition(CVector3f::skZeroVector)
, mForcePickup(kIFP_No)
, mMovementTime(0.f)
, mMovementHeight(skHeightAbovePlayer)
, x1d8_(0)
, x1dc_(CVector3f::skZeroVector)
, x1e8_(CVector3f::skZeroVector)
, x1f4_(CVector3f::skOneVector)
, mAcquirer(kInvalidUniqueId)
, mAcquired(false)
, mGenerated(false)
, mCanBeTouched(true)
, x210_{0, 0} {
  UpdateStateFromScriptData(Properties< SLdrPickup >());
}

CPickupGOC::~CPickupGOC() {}

void CPickupGOC::UpdateStateFromScriptData(const SLdrPickup& data) {
  mAge = 0.f;
  mLifetime = AsReal(data.mPickupData.x9c_);
  mFadeInTime = AsReal(data.mPickupData.xa0_);
  mFadeState = AsReal(data.mPickupData.xa0_) > 0.f ? kFS_In : kFS_Idle;
}

void CPickupGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mGenerated = info.mGenerated;
}

void CPickupGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mMovementSound = TOptionalToken< CAudioSoundEffect >::GetObjLocked(
      *gpResourceStore, Properties< SLdrPickup >().mPickupData.x7c_, EntityGOC()->GetAreaAssetId());
  mRenderGOC = CRenderGOC::CastToPtr(
      mgr.ObjectManager().ComponentById(FindLinkedObject(mgr.ObjectManager(), skSL_RenderObject)));
  EntityLoaded_SharedWithGenerationReset(mgr);
}

void CPickupGOC::EntityLoaded_SharedWithGenerationReset(CStateManager& mgr) {
  mStartPosition = EntityGOC()->Placement().mTranslation;
}

void CPickupGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  SetupIdleEffect(mgr);
  SetupTouchBounds(mgr);
  if (CGameObjectComponent* const damage = mgr.ObjectManager().ComponentById(
          FindLinkedComponent(mgr.ObjectManager(), skSL_DamageObject, skTakeDamage))) {
    mDamageHook = rstl::make_strong< CPickupDamageHook, CPickupDamageHook >(*this);
    static_cast< CTakeDamageGOC* >(damage)->ConnectDamageHook(*mDamageHook);
  }
  AreaEntitiesLoaded_SharedWithGenerationReset(mgr);
}

void CPickupGOC::AreaEntitiesLoaded_SharedWithGenerationReset(CStateManager& mgr) {
  if (mTimeUntilVisible > 0.f) {
    SetVisible(mgr, false);
  }
  QueueScriptMsgs(skSE_Loaded, mgr);
}

void CPickupGOC::SetupIdleEffect(CStateManager& mgr) {
  const bool active = IsReallyActive();
  const NScriptEffect::STransformEffectInfo info = {1, false};
  mIdleEffect.reset(CManagedEmitterEffectModule::Create(Properties< SLdrPickup >().mPickupData.x5c_,
                                                        EntityGOC()->GetAreaAssetId(), info,
                                                        CParticleSystemParms::GetEngineParticleRenderNodeBuilder()));
  if (mIdleEffect.get() != nullptr) {
    if (const CRenderGOC* const render = CRenderGOC::CastToPtr(
            mgr.ObjectManager().ComponentById(FindLinkedObject(mgr.ObjectManager(), skSL_RenderObject)))) {
      mIdleEffect->SetLightingInfo(render->GetModelLighting());
    }
    mIdleEffect->SetScale(EntityGOC()->Placement().mScale);
    mIdleEffect->Start(*EntityGOC(), mgr, NScriptEffect::kSB_Unknown2, mIdleEffectData, 1);
    mIdleEffect->OnActivationStateChange(active);
  }
}

void CPickupGOC::SetupTouchBounds(CStateManager& mgr) {
  CGameObjectComponent* touchable =
      mgr.ObjectManager().ComponentById(FindLinkedObject(mgr.ObjectManager(), skSL_TouchObject));
  if (touchable != nullptr && touchable->GetInterfaceType() != skTouchable) {
    touchable = nullptr;
  }
  mTouchable = static_cast< ITouchableGOC* >(touchable);
  mTouchSlot = mTouchable->ConnectTouchCallback(
      TFunctorR< void, CStateManager&, ITouchableGOC&, ITouchableGOC& >(this, &CPickupGOC::Touch));
  if (Properties< SLdrPickup >().xd0_) {
    BuildPrimitiveShapeList();
  }
}

void CPickupGOC::BuildPrimitiveShapeList() {
  CTouchGOC* const touch = CTouchGOC::CastToPtr(mTouchable);
  if (touch == nullptr) {
    return;
  }
  TPrimitiveShapeList shapes;
  const rstl::auto_ptr< IPrimitiveShapeData > shape =
      IPrimitiveShapeData::BuildFromScriptData(InterfaceOf< SLdrIPrimitiveShapeData >(Properties< SLdrPickup >().xd0_));
  shapes.push_back(shape.owns() ? rstl::ncrc_ptr< IPrimitiveShapeData >(shape.release())
                                : rstl::ncrc_ptr< IPrimitiveShapeData >());
  touch->SetPrimitiveShapeList(rstl::move(shapes));
}

void CPickupGOC::SetVisible(CStateManager& mgr, bool visible) {
  const NScriptMsg::EScriptAction action = visible ? skSA_ActivateComponent : skSA_DeactivateComponent;
  const TUniqueId object = FindLinkedObject(mgr.ObjectManager(), skSL_RenderObject);
  if (object != kInvalidUniqueId) {
    QueueScriptMsg(CScriptMsg::Create(action, GetUniqueId(), object, rstl::rc_ptr< const SLdrActionPayload >(),
                                      NScriptMsg::skNoEvent));
  }
  if (mIdleEffect.get() != nullptr) {
    if (visible) {
      mIdleEffect->Start(*EntityGOC(), mgr, NScriptEffect::kSB_Continue, mIdleEffectData, 1);
    } else {
      mIdleEffect->Stop(NScriptEffect::EStopBehavior(2));
    }
  }
}

void CPickupGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  mThinkSlot.SetActive(active);
  mUpdateRenderStateSlot.SetActive(active);
  if (mIdleEffect.get() != nullptr) {
    mIdleEffect->OnActivationStateChange(active);
  }
  if (Properties< SLdrPickup >().mPickupData.xc3_) {
    SetupMovementEffects(mgr);
  }
  if (!active) {
    mSpawnEffect.reset();
  }
}

void CPickupGOC::SetupMovementEffects(CStateManager& mgr) {
  const bool active = IsReallyActive();
  if (active && mMovementState == kMS_Moving) {
    if (Properties< SLdrPickup >().mPickupData.x6c_ != gkInvalidAssetId && mMovementEffect.get() == nullptr) {
      rstl::intrusive_ptr< CParticleExternalData > data(NewExternalData());
      mMovementEffectData.take(data);
      const CModelLightingData lighting =
          mRenderGOC != nullptr ? mRenderGOC->GetModelLighting() : CModelLightingData::Default();
      if (Properties< SLdrPickup >().mPickupData.x6c_ != gkInvalidAssetId) {
        mMovementEffect.reset(NEffectUtils::construct_effect(Properties< SLdrPickup >().mPickupData.x6c_, mgr, *this,
                                                             mMovementEffectData, &lighting,
                                                             NRenderGOC::ERenderTargetScene(0)));
      }
      if (mMovementEffect.get() != nullptr) {
        const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
        NEffectUtils::update_effect_transform(*mMovementEffect, placement.mTransform, placement.mScale);
      }
    }
  } else if (mMovementState == kMS_Arrived) {
    if (mMovementEffect.get() != nullptr) {
      mMovementEffect->SetParticleEmission(false, CParticleGen::kR_Yes);
    }
  }
  if (active && mMovementState == kMS_Moving) {
    if (mMovementSound.valid() && !(mMovementSoundHandle.IsValid() && mMovementSoundHandle.IsPlaying())) {
      mMovementSoundHandle = NEntityUtils::Play3DSound(*EntityGOC(), ***mMovementSound, 1.f);
    }
  } else {
    StopMovementSound();
  }
}

inline void CPickupGOC::StopMovementSound() {
  if (mMovementSoundHandle.IsValid() && mMovementSoundHandle.IsPlaying()) {
    mMovementSoundHandle.Stop();
  }
}

inline void CPickupGOC::DestroyMovementEffect() {
  if (mMovementEffect.get() != nullptr) {
    mMovementEffect->DestroyEffect();
    mMovementEffect.reset();
  }
}

NGeneration::EResetResult CPickupGOC::ResetForGeneration(CStateManager& mgr,
                                                         const NGeneration::SGenerateOptions& options) {
  const SLdrPickup& props = Properties< SLdrPickup >();
  UpdateStateFromScriptData(props);
  mTimeUntilRespawn = 0.f;
  mTimeUntilVisible = AsReal(props.mPickupData.xa8_);
  mTimeUntilTouchable = AsReal(props.mPickupData.xb0_);
  DestroyMovementEffect();
  StopMovementSound();
  mAcquiredPosition = CVector3f::skZeroVector;
  mMovementState = kMS_None;
  mStartPosition = EntityGOC()->Placement().mTranslation;
  mForcePickup = kIFP_No;
  mMovementTime = 0.f;
  mMovementHeight = skHeightAbovePlayer;
  x1d8_ = 0;
  x1dc_ = CVector3f::skZeroVector;
  x1e8_ = CVector3f::skZeroVector;
  x1f4_ = CVector3f::skOneVector;
  mAcquirer = kInvalidUniqueId;
  mAcquired = false;
  mCanBeTouched = true;
  mSpawnEffect.reset();
  EntityLoaded_SharedWithGenerationReset(mgr);
  AreaEntitiesLoaded_SharedWithGenerationReset(mgr);
  if (mTimeUntilVisible <= 0.f) {
    SetVisible(mgr, true);
  }
  return NGeneration::EResetResult(0);
}

void CPickupGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  mTouchSlot.reset();
  mUpdateRenderStateSlot.Disconnect();
  mSpawnEffect.reset();
  mIdleEffect = rstl::rc_ptr< CEffectModule >();
  DestroyMovementEffect();
  StopMovementSound();
  if (CGameObjectComponent* const damage = mgr.ObjectManager().ComponentById(
          FindLinkedComponent(mgr.ObjectManager(), skSL_DamageObject, skTakeDamage))) {
    static_cast< CTakeDamageGOC* >(damage)->DisconnectDamageHook();
  }
}

void CPickupGOC::OnAction_ForcePickedUp(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && !mAcquired) {
    const CGameObjectComponent* const originator = mgr.GetObjectManager().GetComponentById(msg.GetOriginator().mId);
    MoveOrStartAcquireSequence(mgr, originator != nullptr ? originator->GetEntityUniqueId() : kInvalidUniqueId,
                               kIFP_Yes);
  }
}

void CPickupGOC::OnAction_EnableTouch(CStateManager& mgr, const CScriptMsg& msg) {
  mCanBeTouched = true;
}

void CPickupGOC::OnAction_DisableTouch(CStateManager& mgr, const CScriptMsg& msg) {
  mCanBeTouched = false;
}

void CPickupGOC::OnAction_FadeOut(CStateManager& mgr, const CScriptMsg& msg) {
  const SLdrPickup& props = Properties< SLdrPickup >();
  if (props.mPickupData.xa4_ > 0.f) {
    mFadeState = kFS_Out;
    mLifetime = props.mPickupData.xa4_;
    mAge = 0.f;
  }
}

void CPickupGOC::OnAction_ActivateAndSpawn(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    EntityGOC()->GetArea()->QueueScriptMsg(
        CScriptMsg::Create(skSA_ActivateGameObject, GetUniqueId(), EntityGOC()->GetUniqueId(),
                           rstl::rc_ptr< const SLdrActionPayload >(), NScriptMsg::skNoEvent));
  }
  if (Properties< SLdrPickup >().mPickupSpawnData.x10_ != CObjectId::Invalid()) {
    NEntityUtils::PlaySoundByObjectId(*EntityGOC(), Properties< SLdrPickup >().mPickupSpawnData.x10_, 1.f, 0.f);
  }
  if (Properties< SLdrPickup >().mPickupSpawnData.x0_ != CObjectId::Invalid() && mSpawnEffect.get() == nullptr) {
    mSpawnEffect.reset(NEffectUtils::construct_effect(Properties< SLdrPickup >().mPickupSpawnData.x0_, mgr, *this,
                                                      mMovementEffectData, nullptr, NRenderGOC::ERenderTargetScene(0)));
    NEffectUtils::update_effect_transform(*mSpawnEffect, EntityGOC()->Placement().mTransform, CVector3f(1.f, 1.f, 1.f));
  }
}

void CPickupGOC::Think(CStateManager& mgr, float dt) {
  if (mTimeUntilRespawn > 0.f) {
    mTimeUntilRespawn = rstl::max_val(mTimeUntilRespawn - dt, 0.f);
    if (mTimeUntilRespawn > 0.f) {
      UpdateMovementParticle(mgr, dt);
      return;
    }
    mTimeUntilVisible = AsReal(Properties< SLdrPickup >().mPickupData.xa8_);
    QueueScriptMsgs(skSE_Respawning, mgr);
  }
  if (mTimeUntilVisible > 0.f) {
    mTimeUntilVisible = rstl::max_val(0.f, mTimeUntilVisible - dt);
    if (mTimeUntilVisible == 0.f) {
      SetVisible(mgr, true);
      RespawnCleanup();
    }
    UpdateMovementParticle(mgr, dt);
    return;
  }
  if (!mgr.DisplayManager()->GetCameraManager()->IsInCinematicCamera() || mAge < mFadeInTime) {
    mAge += dt;
  }
  mTimeUntilTouchable = CMath::FastMax(0.f, mTimeUntilTouchable - dt);
  if (mAcquired && (mMovementEffect.get() == nullptr || mMovementEffect->IsSystemDeletable())) {
    DestroyMovementEffect();
    QueueScriptMsgToGameObject(skSA_DeactivateGameObject, rstl::rc_ptr< const SLdrActionPayload >());
  }
  const bool canMove = Properties< SLdrPickup >().mPickupData.xc3_;
  if (mLifetime > 0.f && mAge > mLifetime && (!canMove || mMovementState != kMS_Moving)) {
    QueueScriptMsgs(skSE_TimeUp, mgr);
    DeleteObjectRequest(mgr);
    return;
  }
  if (Properties< SLdrPickup >().mPickupData.xc3_ && mMovementState == kMS_Moving) {
    UpdateMovement(mgr, dt);
  }
  UpdateMovementParticle(mgr, dt);
  UpdatePickupFade(mgr);
  if (mIdleEffect.get() != nullptr) {
    mIdleEffect->Update(dt, EntityGOC()->Placement().mTransform, mgr);
  }
  if (mSpawnEffect.get() != nullptr) {
    mSpawnEffect->Update(dt, NEffectUtils::get_update_flags(mgr));
    if (mSpawnEffect->IsSystemDeletable()) {
      mSpawnEffect.reset();
    }
  }
}

void CPickupGOC::UpdateRenderState(const CStateManager& mgr) {
  if (mMovementEffect.get() != nullptr) {
    const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
    NEffectUtils::update_effect_transform(*mMovementEffect, placement.mTransform, placement.mScale);
  }
}

void CPickupGOC::UpdateMovementParticle(const CStateManager& mgr, float dt) {
  if (mMovementEffect.get() != nullptr) {
    mMovementEffect->Update(dt, NEffectUtils::get_update_flags(mgr));
    if (mMovementEffect->IsSystemDeletable()) {
      mMovementEffect.reset();
    }
  }
}

void CPickupGOC::RespawnCleanup() {
  EntityGOC()->SetTranslation(mStartPosition);
  mTimeUntilTouchable = AsReal(Properties< SLdrPickup >().mPickupData.xb0_);
  mMovementState = kMS_None;
  mMovementTime = 0.f;
  mMovementHeight = skHeightAbovePlayer;
}

void CPickupGOC::DeleteObjectRequest(CStateManager& mgr) {
  mgr.ObjectManager().DeleteEntityRequest(*this);
}

void CPickupGOC::MoveOrStartAcquireSequence(CStateManager& mgr, TUniqueId acquirer, EIsForcePickup force) {
  mForcePickup = force;
  QueueScriptMsgs(skSE_Touched, mgr, NScriptMsg::SOriginator(mAcquirer));
  const SLdrPickup& props = Properties< SLdrPickup >();
  if (props.mPickupData.xc3_) {
    mAcquirer = acquirer;
    if (mMovementState == kMS_None) {
      mMovementState = kMS_Moving;
      if (props.mPickupData.mPickupMovement == ELdrPickupMovement(1)) {
        if (const CEntityGOC* const player = mgr.GameData()->GetPlayer()) {
          const float playerY = player->Placement().mTransform.Get(1, 3);
          const float y = EntityGOC()->Placement().mTransform.Get(1, 3);
          if (playerY > y) {
            mMovementHeight = playerY + skHeightAbovePlayer - y;
          }
        }
      }
    }
    SetupMovementEffects(mgr);
    mStartedMovement.Send(EntityGOC()->GetUniqueId());
  } else {
    StartAcquireSequence(mgr, acquirer, force);
  }
}

bool CPickupGOC::IsLive() const {
  if (mTimeUntilVisible > 0.f) {
    return false;
  }
  if (mTimeUntilRespawn > 0.f) {
    return false;
  }
  return !mAcquired;
}

void CPickupGOC::UpdateMovement(CStateManager& mgr, float dt) {
  const CEntityGOC* const player = mgr.GameData()->GetPlayer();
  if (player == nullptr) {
    return;
  }
  CVector3f moved = CVector3f::skZeroVector;
  // At first it rises, slower and slower.
  if (Properties< SLdrPickup >().mPickupData.mPickupMovement == ELdrPickupMovement(1) && mMovementTime <= 0.5f) {
    const float end = mMovementTime + dt;
    const float speed = mMovementHeight * 2.f * 2.f;
    const float startSpeed = speed + mMovementTime * 2.f * (0.f - speed);
    const float endSpeed = speed + CMath::FastFSel(end - 0.5f, 1.f, end * 2.f) * (0.f - speed);
    moved = CVector3f::skUpVector * (endSpeed * dt + (startSpeed - endSpeed) * dt * 0.5f);
  }
  const CVector3f target = NEntityUtils::CalculateAimTargetPosition(mgr, *player, -1, 0.f);
  const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
  const CVector3f toTarget = target - (moved + placement.mTranslation);
  bool arrived = false;
  if (toTarget.IsNormalizable() &&
      (Properties< SLdrPickup >().mPickupData.mPickupMovement == ELdrPickupMovement(0) || mMovementTime >= 0.2f)) {
    const rstl::optional_object< CAABox > bounds = NEntityUtils::GetTouchBounds(*player, mgr);
    if (bounds.valid()) {
      const CVector3f size = bounds->GetMaxPoint() - bounds->GetMinPoint();
      const float radius = CMath::FastMin(size.GetX(), CMath::FastMin(size.GetY(), size.GetZ())) * 0.5f;
      float speed = 1.f;
      if (Properties< SLdrPickup >().mPickupData.mPickupMovement == ELdrPickupMovement(1)) {
        const float time = CMath::FastMax(0.f, mMovementTime - 0.2f);
        const float part = CMath::FastMax(0.f, time - 0.3f >= 0.f ? 1.f : time / 0.3f);
        speed = CMath::FastFSel(part - 1.f, 1.f, part + 0.f);
      }
      const float distance = toTarget.Magnitude() - radius;
      const float step = speed * Properties< SLdrPickup >().mPickupData.xb4_ * dt;
      arrived = step >= distance;
      moved += toTarget.AsNormalized() * (arrived ? CMath::FastFSel(distance, distance, 0.f) : step);
    }
  }
  EntityGOC()->SetTranslation(placement.mTranslation + moved);
  if (mMovementSoundHandle.IsValid()) {
    mMovementSoundHandle.SetTransformAndFrameDelta(EntityGOC()->Placement().mTransform, moved, dt);
  }
  if (arrived) {
    mMovementState = kMS_Arrived;
    SetupMovementEffects(mgr);
    StartAcquireSequence(mgr, mAcquirer, mForcePickup);
  }
  mMovementTime += dt;
}

void CPickupGOC::UpdatePickupFade(CStateManager& mgr) {
  switch (mFadeState) {
  case kFS_In:
    HandlePickupFadeIn(mgr);
    break;
  case kFS_Idle:
    HandlePickupFadeIdle(mgr);
    break;
  case kFS_Out:
    HandlePickupFadeOut(mgr);
    break;
  }
}

void CPickupGOC::HandlePickupFadeIn(CStateManager& mgr) {
  if (mAge < mFadeInTime) {
    SetObjectOpacity(mgr, mAge * FastReciprocalF(mFadeInTime));
  } else {
    mFadeInTime = 0.f;
    mFadeState = kFS_Idle;
    HandlePickupFadeIdle(mgr);
  }
}

void CPickupGOC::HandlePickupFadeIdle(CStateManager& mgr) {
  if (mLifetime > 0.f) {
    const float fadeOutTime = Properties< SLdrPickup >().mPickupData.xa4_;
    if (fadeOutTime > 0.f && mAge + fadeOutTime >= mLifetime) {
      mFadeState = kFS_Out;
      HandlePickupFadeOut(mgr);
    }
  }
}

void CPickupGOC::HandlePickupFadeOut(CStateManager& mgr) {
  const SLdrPickup& props = Properties< SLdrPickup >();
  const float lifetime = mLifetime;
  const float fadeOutTime = props.mPickupData.xa4_;
  const float age = mAge < lifetime ? mAge : lifetime;
  float opacity;
  if (lifetime < fadeOutTime) {
    opacity = 1.f - lifetime * FastReciprocalF(age);
  } else if (lifetime - age < fadeOutTime) {
    opacity = (lifetime - age) * FastReciprocalF(fadeOutTime);
  } else {
    opacity = 1.f;
  }
  // It flickers.
  if (props.mPickupData.xbc_ && uint(mgr.GetFrameCount()) % 6 > 2) {
    opacity = 1.f;
  }
  SetObjectOpacity(mgr, opacity);
}

void CPickupGOC::SetObjectOpacity(CStateManager& mgr, float opacity) {
  const CColor4f color(1.f, 1.f, 1.f, opacity);
  if (CRenderGOC* const render = CRenderGOC::CastToPtr(
          mgr.ObjectManager().ComponentById(FindLinkedObject(mgr.ObjectManager(), skSL_RenderObject)))) {
    SetRenderGOCModulateColor(*render, color);
  }
}

void CPickupGOC::SetRenderGOCModulateColor(CRenderGOC& render, const CColor4f& color) {
  if (IRenderMethod* const method = render.RenderMethod()) {
    method->SetColorEffect(IRenderMethod::kCE_Effect3, color);
  }
}

inline bool CPickupGOC::CanBeAcquired() const {
  return mCanBeTouched && !(mTimeUntilTouchable > 0.f) && !(mTimeUntilVisible > 0.f) && !(mTimeUntilRespawn > 0.f) &&
         !mAcquired && mMovementState != kMS_Moving;
}

void CPickupGOC::Touch(CStateManager& mgr, ITouchableGOC& self, ITouchableGOC& other) {
  if (!CanBeAcquired()) {
    return;
  }
  const TUniqueId id = other.GetEntityUniqueId();
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
  if (component == nullptr) {
    return;
  }
  const CEntityGOC* const entity = component->GetEntityGOC();
  if (entity == nullptr) {
    return;
  }
  if (entity->IsPlayer() || (entity->HasAnyFlag(0x1000) && IsPlayerRiding(*entity, mgr))) {
    MoveOrStartAcquireSequence(mgr, id, kIFP_No);
  }
}

void CPickupGOC::ApplyDamage(CStateManager& mgr, const NDamageUtil::SDamageParameters& parms, const CDamageInfo& info,
                             CDamageResult& result) {
  result.mTargetId = GetEntityUniqueId();
  result.mResult = CDamageResult::kR_None;
  result.mDamage = 0.f;
  if (CanBeAcquired()) {
    MoveOrStartAcquireSequence(mgr, parms.mOriginatorId, kIFP_No);
  }
}

void CPickupGOC::StartAcquireSequence(CStateManager& mgr, TUniqueId acquirer, EIsForcePickup force) {
  mAcquirer = acquirer;
  if (force == kIFP_Yes) {
    if (const CEntityGOC* const player = mgr.GameData()->GetPlayer()) {
      mAcquirer = player->GetUniqueId();
    }
  }
  const CEntityGOC& entity = *EntityGOC();
  CExplosionGOC::CreateExplosion(mgr, GetUniqueId(), entity.GetAreaId(), entity.Placement().mTransform,
                                 entity.Placement().mScale, Properties< SLdrPickup >().mPickupData.mExplosionData,
                                 rstl::optional_object< CModelLightingData >(), mAcquirer);
  SetVisible(mgr, false);
  mAcquiredPosition = entity.Placement().mTranslation;
  AcquirePickup(mgr);
  QueueScriptMsgs(skSE_AcquireStarted, mgr, NScriptMsg::SOriginator(mAcquirer));
}

void CPickupGOC::AcquirePickup(CStateManager& mgr) {
  PlayPickupSounds(mgr);
  GiveToPlayer(mgr, Properties< SLdrPickup >().mPickupData.x94_);
  if (AsReal(Properties< SLdrPickup >().mPickupData.x98_) <= 0.f) {
    mAcquired = true;
    if (mGenerated) {
      DeleteObjectRequest(mgr);
    } else if (mMovementEffect.get() == nullptr || mMovementEffect->IsSystemDeletable()) {
      DestroyMovementEffect();
      QueueScriptMsgToGameObject(skSA_DeactivateGameObject, rstl::rc_ptr< const SLdrActionPayload >());
    }
  } else {
    SetVisible(mgr, true);
    SetObjectOpacity(mgr, 0.f);
    mTimeUntilRespawn = AsReal(Properties< SLdrPickup >().mPickupData.x98_);
    mFadeState = kFS_In;
    mAge = 0.f;
    mFadeInTime = 0.25f;
  }
  QueueScriptMsgs(skSE_Acquired, mgr, NScriptMsg::SOriginator(mAcquirer));
}

void CPickupGOC::GiveToPlayer(CStateManager& mgr, int amount) {
  const CDataEnumValue item = ItemType();
  CPlayerState& player = mgr.GameState().PlayerState();
  if (Properties< SLdrPickup >().mPickupData.x8c_ != 0) {
    const int capacity = player.GetInventoryCapacityInt32(item);
    player.SetInventoryCapacity(item, int(Properties< SLdrPickup >().mPickupData.x8c_) + capacity);
  }
  player.AddToInventory(mgr, item, amount,
                        NPlayerState::EPlayAcquiredEffects(Properties< SLdrPickup >().mPlayAcquiredEffects),
                        EntityGOC()->Placement().mTransform);
}

CDataEnumValue CPickupGOC::ItemType() const {
  return Properties< SLdrPickup >().mPickupData.x0_;
}

void CPickupGOC::PlayPickupSounds(CStateManager& mgr) {
  const SLdrPickup& props = Properties< SLdrPickup >();
  const CObjectId sound = props.mPickupData.x3c_;
  const CObjectId secondSound = props.mPickupData.x4c_;
  if (props.mPickupData.xbd_) {
    NEntityUtils::Play3DSoundByObjectId(*EntityGOC(), sound, 1.f);
    NEntityUtils::Play3DSoundByObjectId(*EntityGOC(), secondSound, 1.f);
  } else if (NGOCUtils::IsPlayer(mAcquirer, mgr)) {
    PlayPickupSoundOnController(sound);
    PlayPickupSoundOnController(secondSound);
  }
}

void CPickupGOC::PlayPickupSoundOnController(CObjectId sound) {
  NEntityUtils::PlaySoundByObjectId(*EntityGOC(), sound, 1.f, 0.f);
}

rstl::single_ptr< ISlot > CPickupGOC::AddStartedMovementSignal(const TFunctorR< void, const TUniqueId& >& functor) {
  return mStartedMovement.Connect(functor);
}

COMPONENT_CONSTRUCT(CPickupGOC)
COMPONENT_SIZE(CPickupGOC)
