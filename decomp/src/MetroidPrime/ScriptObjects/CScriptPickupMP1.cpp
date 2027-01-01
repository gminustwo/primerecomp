#include "MetroidPrime/ScriptObjects/CScriptPickupMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CChozoArtifactsMP1.hpp"
#include "MetroidPrime/CGameArchitectureSupport.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CFirstPersonCameraMP1.hpp"
#include "MetroidPrime/Components/CExplosionMP1GOC.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Player/CPlayerGunMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Tweaks/CTweakGameMP1.hpp"

extern "C" float cosf(float x);

const float CScriptPickupMP1::kFadeTime = 2.f;
float CScriptPickupMP1::sSuckDistance = 30.f;

// The rows of the messages about new extras.
static const uint skNewLogBookExtra = 0x918e5d6f;
static const uint skQuarterOfItems = 0x573783ba;
static const uint skHalfOfItems = 0x7bb6e017;
static const uint skThreeQuartersOfItems = 0x1da0c6f5;
static const uint skAllItems = 0xb3933086;

static constexpr CColor4f skWhite(1.f, 1.f, 1.f, 1.f);
static const NGalleryItemsMP1::EGalleryItemState skSelectable = NGalleryItemsMP1::EGalleryItemState(1);

CScriptPickupMP1::CScriptPickupMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
                                   const CActorParametersMP1& actor, const CAABox& box, int itemType, int amount,
                                   int capacity, float possibility, float lifeTime, float fadeInTime, float startDelay,
                                   CObjectId pickupEffect, CVector3f effectOffset, bool writeDepthFirst, bool generated)
: CActorMP1(info, xf, model, CMaterialListMP1(), actor, kInvalidUniqueId)
, mItemType(CPlayerStateMP1::EItemType(itemType))
, mAmount(amount)
, mCapacity(capacity)
, mPossibility(possibility)
, mFadeInTime(fadeInTime)
, mLifeTime(lifeTime)
, mCurTime(0.f)
, mTractorTime(0.f)
, mDelayTimer(startDelay)
, mBounds(box)
, mVelocity(CVector3f::skZeroVector)
, mEffectOffset(effectOffset)
, mGenerated(generated)
, mInTractor(false)
, mTractorTest(false)
, mWriteDepthFirst(writeDepthFirst) {
  if (pickupEffect != gkInvalidAssetId) {
    mPickupEffect = TCachedToken< CGenDescription >(NParticleUtilsMP1::build_unlocked_gen_description(
        pickupEffect, GetOwnerGOC()->EntityGOC()->GetAreaAssetId()));
    mPickupEffect->Lock();
  }
  if (HasAnimation()) {
    AnimationData()->SetAnimation(CAnimPlaybackParmsMP1(0, CAnimPlaybackParmsMP1::kL_Default, false));
  }
  if (mFadeInTime != 0.f) {
    SetModelFlags(CModelFlagsMPT::AlphaBlended(0.f).DepthCompareUpdate(true, false));
  }
}

void CScriptPickupMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  if (mDelayTimer >= 0.f) {
    Stop();
    mDelayTimer -= dt;
    return;
  }

  mCurTime += dt;
  if (mCurTime > CGameArchitectureSupport::GetSimulationTimeStep()) {
    // In a room that can't be seen it only waits for its end.
    const rstl::ncrc_ptr< const CAreaGameLogicMP1 > logic = GetOwnerGOC()->EntityGOC()->GetArea()->GameLogicMP1();
    if (logic.get() != nullptr && logic->GetOcclusionTime() > 0.f) {
      if (mLifeTime != 0.f && mCurTime > mLifeTime) {
        GameLogicMP1(mgr).DeleteObjectRequest(*this);
      }
      return;
    }
  }
  if (mInTractor && mLifeTime - mCurTime < kFadeTime) {
    mCurTime = rstl::max_val(mCurTime - 2.f * dt, mLifeTime - kFadeTime - 1.1920929e-07f);
  }

  CModelFlagsMPT flags = CModelFlagsMPT::Normal();
  if (mFadeInTime != 0.f) {
    if (mCurTime < mFadeInTime) {
      const float alpha = mCurTime / mFadeInTime;
      if (alpha < 1.f) {
        flags = CModelFlagsMPT::AlphaBlended(alpha).DepthCompareUpdate(true, false);
      }
    } else {
      mFadeInTime = 0.f;
    }
  } else if (mLifeTime != 0.f) {
    float alpha = 1.f;
    if (mLifeTime < kFadeTime) {
      alpha = 1.f - mLifeTime / mCurTime;
    } else if (mLifeTime - mCurTime < kFadeTime) {
      alpha = (mLifeTime - mCurTime) * 0.5f;
    }
    if (alpha < 1.f) {
      flags = CModelFlagsMPT::AlphaBlended(alpha).DepthCompareUpdate(true, false);
      if (HasAnimation()) {
        AnimationData()->SetModulationColorAllActiveEffects(CColor4f(1.f, 1.f, 1.f, __builtin_fmaxf(alpha, 0.f)));
      }
    }
  }
  if (mWriteDepthFirst || flags.GetTrans() >= CModelFlagsMPT::ETrans(5)) {
    flags = flags.SetWriteZBufferBeforeRender(true, false);
  }
  SetModelFlags(flags);

  if (HasAnimation()) {
    const CAdvancementDeltas deltas = UpdateAnimation(dt, mgr, true);
    MoveToOR(deltas.mPosDelta);
    RotateToOR(deltas.mRotDelta);
  }

  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (mInTractor) {
    CVector3f velocity = logic.GetPlayer()->GetTranslation() + 2.f * CVector3f::skUpVector - GetTranslation();
    mTractorTime += dt;
    const float speed = __builtin_fminf(mTractorTime, 2.f) * 0.5f * 20.f;
    velocity = velocity.AsNormalized() * speed;
    if (mTractorTest) {
      const CPlayerGunMP1& gun = *logic.GetPlayer()->GetPlayerGun();
      if (gun.GetChargePercentage() < gun.GetChargeTriggeredPercentage()) {
        mInTractor = false;
        mTractorTest = false;
        velocity = CVector3f(0.f, 0.f, 0.f);
      }
    }
    SetVelocityWR(velocity);
  } else if (mGenerated) {
    const CPlayerGunMP1& gun = *logic.GetPlayer()->GetPlayerGun();
    if (gun.GetChargePercentage() > gun.GetChargeTriggeredPercentage()) {
      const CTransform4f& camera = logic.GetCameraManager()->GetFirstPersonCamera()->GetTransform();
      const CVector3f delta = GetTranslation() - camera.GetTranslation();
      const CVector3f front = camera.GetColumn(2);
      if (CVector3f::Dot(front, delta.AsNormalized()) >
              cosf(CAbsAngle::FromDegrees(gpTweakGame->GetFirstPersonFOV()).AsRadians()) &&
          delta.MagSquared() < sSuckDistance * sSuckDistance) {
        mInTractor = true;
        mTractorTest = true;
        mTractorTime = 0.f;
      }
    }
  }
  SetTranslation(mVelocity * dt + GetTranslation());
  if (mLifeTime != 0.f && mCurTime > mLifeTime) {
    logic.DeleteObjectRequest(*this);
  }
}

void CScriptPickupMP1::Stop() { mVelocity = CVector3f::skZeroVector; }

void CScriptPickupMP1::MoveToOR(const CVector3f& offset) { SetTranslation(GetTransform() * offset); }

void CScriptPickupMP1::RotateToOR(const CQuaternion& rotation) {
  SetTransform(CQuaternion::Multiply(rotation, CQuaternion::FromMatrix(GetTransform())).BuildTransform4f(GetTranslation()));
}

void CScriptPickupMP1::SetVelocityWR(const CVector3f& velocity) { mVelocity = velocity; }

void CScriptPickupMP1::CheckItemForGalleryUnlock(CPlayerStateMP1::EItemType type, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CGameOptionsMP1& options = gpGameState->GameOptions();
  int items[2] = {-1, -1};
  switch (type) {
  case CPlayerStateMP1::kIT_IceBeam:
    items[0] = 18;
    break;
  case CPlayerStateMP1::kIT_WaveBeam:
    items[0] = 10;
    break;
  case CPlayerStateMP1::kIT_PlasmaBeam:
    items[0] = 14;
    break;
  case CPlayerStateMP1::kIT_Missiles:
    if (mCapacity > 0) {
      items[0] = 1;
    }
    break;
  case CPlayerStateMP1::kIT_MorphBallBombs:
    items[0] = 4;
    break;
  case CPlayerStateMP1::kIT_PowerBombs:
    items[0] = 17;
    break;
  case CPlayerStateMP1::kIT_Flamethrower:
    items[0] = 22;
    break;
  case CPlayerStateMP1::kIT_ThermalVisor:
    items[0] = 13;
    break;
  case CPlayerStateMP1::kIT_ChargeBeam:
    items[0] = 3;
    break;
  case CPlayerStateMP1::kIT_SuperMissile:
    items[0] = 11;
    break;
  case CPlayerStateMP1::kIT_GrappleBeam:
    items[0] = 7;
    break;
  case CPlayerStateMP1::kIT_XRayVisor:
    items[0] = 12;
    break;
  case CPlayerStateMP1::kIT_IceSpreader:
    items[0] = 19;
    break;
  case CPlayerStateMP1::kIT_SpaceJumpBoots:
    items[0] = 9;
    break;
  case CPlayerStateMP1::kIT_MorphBall:
    items[0] = 2;
    break;
  case CPlayerStateMP1::kIT_BoostBall:
    items[0] = 8;
    break;
  case CPlayerStateMP1::kIT_SpiderBall:
    items[0] = 16;
    break;
  case CPlayerStateMP1::kIT_GravitySuit:
    items[0] = 15;
    break;
  case CPlayerStateMP1::kIT_VariaSuit:
    items[0] = 6;
    break;
  case CPlayerStateMP1::kIT_PhazonSuit:
    items[0] = 5;
    items[1] = 21;
    break;
  case CPlayerStateMP1::kIT_Wavebuster:
    items[0] = 20;
    break;
  default:
    return;
  }
  for (const int item : items) {
    if (item != -1 && !options.IsGalleryItemSelectable(NGalleryItemsMP1::EGalleryItemsMP1(item))) {
      options.SetGalleryItemSelectable(NGalleryItemsMP1::EGalleryItemsMP1(item), skSelectable);
      if (gpGameState->GetGameOptions().GetIsExtrasAlertsOn()) {
        logic.SetMessageAfterScreenCounter(logic.GetHudMessageFrameCount() + 1, skNewLogBookExtra, 0.f,
                                           NMP1AudioSounds::SFXui_popup_extras_unlocked);
      }
    }
  }
}

CAABox CScriptPickupMP1::GetBoundingBox() const {
  const CVector3f pos = GetTranslation();
  return CAABox(pos + mBounds.GetMinPoint(), pos + mBounds.GetMaxPoint());
}

void CScriptPickupMP1::Touch(CActorMP1& other, CStateManager& mgr) {
  if (!GetActive() || mDelayTimer >= 0.f || TCastToPtr< CPlayerMP1 >(other) == nullptr) {
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CPlayerStateMP1& player = *logic.PlayerState();
  const CPlayerStateMP1::EItemType type = mItemType;
  if (type >= CPlayerStateMP1::kIT_Truth && type <= CPlayerStateMP1::kIT_Newborn) {
    const CObjectId scan = CChozoArtifactsMP1::GetArtifactHintAssetId(type);
    if (scan != gkInvalidAssetId) {
      player.SetScanFraction(scan, 0.5f);
    }
  }
  CheckItemForGalleryUnlock(type, mgr);

  if (mPickupEffect.valid() && player.GetActiveVisor(mgr) != CPlayerStateMP1::kPV_Thermal) {
    const CVector3f offset = GetTransform().Rotate(mEffectOffset);
    const CTransform4f xf = GetTransform().AsTranslated(offset);
    CExplosionMP1GOC::CreateExplosionGameObject(mgr, TLockedToken< CGenDescription >(*mPickupEffect),
                                                *GetOwnerGOC()->EntityGOC()->GetArea(),
                                                rstl::string_l("Explosion - Pickup Effect"), xf, 0,
                                                CVector3f(1.f, 1.f, 1.f), skWhite);
  }
  player.AddPowerUp(type, mCapacity);
  player.IncrPickUp(type, mAmount);
  logic.DeleteObjectRequest(GetUniqueId());
  SendScriptMsgs(kSS_Arrived, mgr, kSM_None);

  if (mCapacity > 0) {
    if (player.GetCurrNumPercentageItems() == player.GetMaxNumPercentageItems()) {
      gpGameState->SystemState().SetIsAllPickupsFound(true);
    }
    const int percentage = player.GetCurrItemPercentage();
    static const struct {
      int mPercentage;
      int mItems[2];
      uint mMessage;
    } skExtras[] = {
        {25, {36, 48}, skQuarterOfItems},
        {50, {37, 49}, skHalfOfItems},
        {75, {38, 50}, skThreeQuartersOfItems},
        {100, {39, 51}, skAllItems},
    };
    // The first that isn't there yet
    for (const auto& extra : skExtras) {
      if (percentage < extra.mPercentage) {
        break;
      }
      if (!gpGameState->GetGameOptions().IsGalleryItemSelectable(NGalleryItemsMP1::EGalleryItemsMP1(extra.mItems[0]))) {
        gpGameState->GameOptions().SetGalleryItemSelectable(NGalleryItemsMP1::EGalleryItemsMP1(extra.mItems[0]),
                                                            skSelectable);
        gpGameState->GameOptions().SetGalleryItemSelectable(NGalleryItemsMP1::EGalleryItemsMP1(extra.mItems[1]),
                                                            skSelectable);
        if (gpGameState->GetGameOptions().GetIsExtrasAlertsOn()) {
          logic.SetMessageAfterScreenCounter(logic.GetHudMessageFrameCount() + 1, extra.mMessage, 0.f,
                                             NMP1AudioSounds::SFXui_popup_extras_unlocked);
        }
        break;
      }
    }
  }
  if (type == CPlayerStateMP1::kIT_PhazonSuit) {
    logic.GetPlayer()->AsyncLoadSuit(mgr);
  } else if (type == CPlayerStateMP1::kIT_PowerBombs) {
    CSystemStateMP1& state = gpGameState->SystemState();
    if (state.ArePowerBombPickupMessagesStillEnabled()) {
      state.IncNumPowerBombPickupMessages();
    }
  }
}

rstl::optional_object< CAABox > CScriptPickupMP1::GetTouchBounds() const { return GetBoundingBox(); }

CVector3f CScriptPickupMP1::GetOrbitPosition(const CStateManager&) const { return GetBoundingBox().GetCenterPoint(); }

void CScriptPickupMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);
  if (msg == kSM_Registered) {
    SetMaterialFilter(mgr, CMaterialFilterMP1::MakeIncludeExclude(CMaterialListMP1(), CMaterialListMP1()));
  }
}

CPlayerStateMP1::EItemType CScriptPickupMP1::GetItem() const { return mItemType; }

float CScriptPickupMP1::GetPossibility() const { return mPossibility; }

void CScriptPickupMP1::SetWasGenerated() { mGenerated = true; }

CScriptPickupMP1::~CScriptPickupMP1() {}

void* CScriptPickupMP1::TypesMatch(int type) const {
  return type == kTI_CScriptPickupMP1 ? const_cast< CScriptPickupMP1* >(this) : CActorMP1::TypesMatch(type);
}
