#include "MetroidPrime/Weapons/CPowerBombMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaBakedLightingManager.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPerformanceHintManager.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Enemies/EListenNoiseType.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"

using NCameraFilterMP1::CCameraFilterPass;
using NCameraFilterMP1::SRadialGradientColorData;

static const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);
static const float kEndingTime = 4.25f;
static const float kResolutionScale = 0.85f;

static inline rstl::optional_object< CToken > GetTexture(const CObjectId& id, const CObjectId& owner) {
  const CObjectTag tag = NTextureFormat::build_texture_tag(id, owner);
  if (tag.GetId() == gkInvalidAssetId) {
    return rstl::optional_object< CToken >();
  }
  return gpResourceStore->GetObj(tag);
}

static inline void SetLightingModulation(CStateManager& mgr, const CColor4f& color) {
  for (const rstl::ncrc_ptr< CGameArea >& area : mgr.AreaManager()->GetLoadedAreas()) {
    area->BakedLightingManager().SetSecondaryBakedLightingModulationColor(color);
  }
}

CPowerBombMP1::CPowerBombMP1(CStateManager& mgr, const CEntityInfoMP1& info,
                             TToken< CGenDescription > particle, const CColor4f& color,
                             const CObjectId& texture, CGameArea& area, TUniqueId owner,
                             const CTransform4f& xf, const CDamageInfoMP1& damage,
                             TUniqueId explosion)
: CWeaponMP1(mgr, info, owner, kWT_PowerBomb, rstl::string_l("PowerBomb"), xf,
             CMaterialFilterMP1::MakeIncludeExclude(
                 CMaterialListMP1(kMT_Trigger, kMT_NonSolidDamageable, kMT_Immovable, kMT_Solid),
                 CMaterialListMP1(kMT_ProjectilePassthrough, kMT_Projectile, kMT_PowerBomb)),
             CMaterialListMP1(kMT_Projectile, kMT_PowerBomb), damage, kPA_PowerBombs,
             CModelDataMP1())
, mCanStartFilter(true)
, mFilterEnabled(false)
, mLowerResolution(true)
, mResolutionLowered(false)
, mLightingModulated(false)
, mNoDamage(false)
, mCurTime(0.f)
, mCurRadius(0.f)
, mRadiusIncrement(damage.GetRadius() / 2.5f)
, mParticle(NParticleUtilsMP1::elementgen_build(
      TLockedToken< CGenDescription >(particle), area.GetSceneProxy(),
      NParticleUtilsMP1::build_params(mgr, area, &info, mParticleData.mData)))
, mExplosion(explosion)
, mRadius(damage.GetRadius())
, mFadeColor(color)
, mFadeTexture(GetTexture(texture, area.GetAssetId()))
, mResolutionHint(NEW SPerformanceHint) {
  if (mFadeTexture.valid()) {
    mFadeTexture->Lock();
  }
  mResolutionHint->mDynamicResolution.mMode = NDynamicResolution::kM_Explicit;
  mResolutionHint->mDynamicResolution.mExplicit.mTransition = 1;
}

CPowerBombMP1::~CPowerBombMP1() {}

void CPowerBombMP1::ApplyDynamicDamage(const CVector3f& pos, CStateManager& mgr) {
  if (!mNoDamage) {
    GameLogicMP1(mgr).ApplyDamageToWorld(mgr, GetOwnerId(), *this, pos, GetCurrentDamageInfo(),
                                         GetFilter());
  }
}

void CPowerBombMP1::UpdateDynamicResolutionScaling(CStateManager& mgr) {
  mResolutionHint->mDynamicResolution.mExplicit.mScale = kResolutionScale;
  if (mResolutionLowered != mLowerResolution) {
    mResolutionLowered = mLowerResolution;
    CPerformanceHintManager& hints = mgr.GameData()->PerformanceHintManager();
    if (mLowerResolution) {
      hints.AddPerformanceHint(*mResolutionHint);
    } else {
      hints.RemovePerformanceHint(*mResolutionHint);
    }
  }
}

void CPowerBombMP1::UpdateBakedLightingColorModulation(CStateManager& mgr) {
  float amount;
  if (!(mCurTime >= 1.75f)) {
    amount = 0.f;
  } else if (mCurTime <= 3.5f) {
    amount = (mCurTime - 1.75f) / 1.75f;
  } else if (!(mCurTime >= 4.f)) {
    amount = 1.f;
  } else {
    amount = mCurTime <= 4.5f ? 1.f - (mCurTime - 4.f) * 2.f : 0.f;
  }
  const bool wasModulated = mLightingModulated;
  mLightingModulated = amount != 0.f;
  if (amount != 0.f || wasModulated) {
    const CColor4f glow(1.f, 164.f / 255.f, 76.f / 255.f, 1.f);
    SetLightingModulation(mgr, CColor4f::Lerp(skWhite, CColor4f::ScaleRGB(glow, 35.f), amount));
  }
}

void CPowerBombMP1::RS14_UpdateAudioHandle(CStateManager& mgr, float dt) {
  if (mSfx.IsValid() && mSfx.IsPlaying()) {
    const CTransform4f& oldXf = mSfx.GetTransform();
    const CTransform4f& xf = GetTransform();
    mSfx.SetTransformAndFrameDelta(xf, xf.GetTranslation() - oldXf.GetTranslation(), dt);
  }
}

void CPowerBombMP1::Touch(CActorMP1& actor, CStateManager& mgr) {}

rstl::optional_object< CAABox > CPowerBombMP1::GetTouchBounds() const {
  return rstl::optional_object< CAABox >();
}

void CPowerBombMP1::AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const {
  GameLogicMP1(mgr).AddParticleGen(*mParticle, 0.f);
}

void CPowerBombMP1::Render(const CStateManager& mgr) const {}

void CPowerBombMP1::Think(float dt, CStateManager& mgr) {
  CWeaponMP1::Think(dt, mgr);
  CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  if (mCanStartFilter) {
    if (mCurTime > 1.f && !mFilterEnabled) {
      gameLogic.CameraFilterPass(CStateManagerGameLogicMP1::kCFS_Six)
          .SetFilter(CCameraFilterPass::kFT_Add, CCameraFilterPass::kFS_Fullscreen, 1.5f, mFadeColor,
                     mFadeTexture, rstl::optional_object< SRadialGradientColorData >());
      mFilterEnabled = true;
    }
    if (mCurTime > 2.5f) {
      mCanStartFilter = false;
    }
  } else {
    if (mCurTime > 3.75f && mFilterEnabled) {
      gameLogic.CameraFilterPass(CStateManagerGameLogicMP1::kCFS_Six).DisableFilter(0.5f);
      mFilterEnabled = false;
    }
    if (mCurTime > 4.3f && mLowerResolution) {
      mLowerResolution = false;
    }
    if (mCurTime > 7.f || mParticle->IsSystemDeletable()) {
      gameLogic.DeleteObjectRequest(GetUniqueId());
      return;
    }
  }

  if (mCurTime > 1.f && mCurTime < 4.f) {
    OrigDamageInfo().SetRadius(mCurRadius);
    ApplyDynamicDamage(GetTranslation(), mgr);
    mCurRadius += mRadiusIncrement * dt;
  }
  UpdateDynamicResolutionScaling(mgr);
  UpdateBakedLightingColorModulation(mgr);
  RS14_UpdateAudioHandle(mgr, dt);
  NParticleUtilsMP1::elementgen_set_global_translation(*mParticle, GetTranslation());
  mParticle->Update(dt, NParticle::TUpdateFlags(1));
  mCurTime += dt;
}

void CPowerBombMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  switch (msg) {
  case kSM_Registered:
    gameLogic.AddWeaponId(GetOwnerId(), GetType());
    OrigDamageInfo().SetRadius(0.f);
    if (gameLogic.GetPlayerState()->IsPlayerAlive()) {
      mSfx = NMP1AudioUtils::CSfxManager::AddEmitter(
          NMP1AudioSounds::SFXsam_a_powexpl_00_oneshot, *GetOwnerGOC(), GetTransform(),
          CVector3f::skZeroVector, true, false, 0x7f, 0);
      gameLogic.InformListeners(GetTranslation(), kLNT_BombExplode);
    } else {
      gameLogic.GetPlayer()->DoSfxEffects(NMP1AudioUtils::CSfxManager::SfxStart(
          NMP1AudioSounds::SFXsam_r_diemorph_00_oneshot, *GetOwnerGOC(), 0x7f, 0x40, false, 0xff,
          false, 0));
    }
    break;
  case kSM_Deleted:
    if (mLightingModulated) {
      mLightingModulated = false;
      SetLightingModulation(mgr, skWhite);
    }
    if (mCurTime <= 7.f) {
      gameLogic.CameraFilterPass(CStateManagerGameLogicMP1::kCFS_Six).DisableFilter(0.f);
    }
    gameLogic.RemoveWeaponId(GetOwnerId(), GetType());
    if (mResolutionLowered) {
      mResolutionLowered = false;
      mgr.GameData()->PerformanceHintManager().RemovePerformanceHint(*mResolutionHint);
    }
    break;
  default:
    break;
  }
  CWeaponMP1::AcceptScriptMsg(msg, sender, mgr);
}

bool CPowerBombMP1::IsEnding() const { return mCurTime > kEndingTime; }
