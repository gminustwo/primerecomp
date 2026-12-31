#include "MetroidPrime/Weapons/CPlasmaProjectileMP1.hpp"

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/Graphics/CStreamedGeometrySceneNodeProxy.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CColor4i.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Particles/CElectricDescription.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CManagedEmitterEffectModule.hpp"
#include "Kyoto/Particles/CParticleElectric2.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Particles/CWeaponDescription.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArchitectureSupport.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CPostFXManager.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/ScriptObjects/CHUDBillboardEffectMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CBeamInfoMP1.hpp"
#include "MetroidPrime/Weapons/CBeamProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponAssetInfoMP1.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/string.hpp"

const int CPlasmaProjectileMP1::kMaxPlasmaLights = 2;
const float CPlasmaProjectileMP1::kPositionBias = 0.001f;
const float CPlasmaProjectileMP1::kContactFxDelayTime = 1.f / 16.f;
const float CPlasmaProjectileMP1::kEffectTimerDelay = 0.75f;

static const CVector2f skNoUV(0.f, 0.f);
static const CColor4i skWhite8(uchar(0xff), uchar(0xff), uchar(0xff), uchar(0xff));
static const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);

CPlasmaProjectileMP1::CPlasmaProjectileMP1(
    CStateManager& mgr, const CEntityInfoMP1& info, const TToken< CWeaponDescription >& desc,
    CGameArea& area, const CObjectId& areaId, const rstl::string& name, EWeaponType type,
    const CBeamInfoMP1& beamInfo, const CTransform4f& xf, EMaterialTypesMP1 excludeMaterial,
    const CDamageInfoMP1& damage, TUniqueId owner, const CWeaponAssetInfoMP1& assetInfo,
    CObjectId electricBeam, CGuid expansionVariable, bool growingBeam, uint attribs,
    NPlasmaProjectileMP1::ERenderMotionBlurWithBeamOverride motionBlur)
: CBeamProjectileMP1(mgr, info, desc, area, name, type, xf, beamInfo.GetLength(),
                     beamInfo.GetRadius(), beamInfo.GetTravelSpeed(), excludeMaterial, damage,
                     owner, attribs, growingBeam)
, mBeamAttributes(beamInfo.GetBeamAttributes())
, mLifeTime(beamInfo.GetLifeTime())
, mPulseSpeed(beamInfo.GetPulseSpeed())
, mShutdownTime(beamInfo.GetShutdownTime())
, mExpansionSpeed(beamInfo.GetExpansionSpeed())
, x5bc_(beamInfo.GetLength() * (1 / 32.f))
, mInnerColor(beamInfo.GetInnerColor())
, mOuterColor(beamInfo.GetOuterColor())
, mInnerColorLinear(CGraphicsMath::SRGB_To_Linear(beamInfo.GetInnerColor()))
, mOuterColorLinear(CGraphicsMath::SRGB_To_Linear(beamInfo.GetOuterColor()))
, mExpansionState(kES_Inactive)
, mInitialDamage(0.f)
, mBeamWidth(0.f)
, mLifeTimer(0.f)
, mExpansionT(0.f)
, mExpansion(0.f)
, mBeamAngle(0.f)
, mEnergyPulseStart(0.f)
, mShutdownTimer(0.f)
, mContactPulseTimer(0.f)
, mEnergyPulseTimer(0.f)
, mPlayerEffectPulseTimer(0.f)
, mPlayerDamageDuration(0.f)
, mPlayerDamageTimer(0.f)
, mContactFxDesc(
      beamInfo.GetContactFXId() != gkInvalidAssetId
          ? rstl::optional_object< TLockedToken< CGenDescription > >(
                NParticleUtilsMP1::build_gen_description(beamInfo.GetContactFXId(), areaId))
          : rstl::optional_object< TLockedToken< CGenDescription > >())
, mPulseFxDesc(beamInfo.GetPulseFXId() != gkInvalidAssetId
                   ? rstl::optional_object< TLockedToken< CGenDescription > >(
                         NParticleUtilsMP1::build_gen_description(beamInfo.GetPulseFXId(), areaId))
                   : rstl::optional_object< TLockedToken< CGenDescription > >())
, mContactXf(CTransform4f::skIdentity)
, mPulseGen(mPulseFxDesc.valid()
                ? NParticleUtilsMP1::elementgen_build(
                      area.GetSceneProxy(), *mPulseFxDesc,
                      NParticleUtilsMP1::build_params(mgr, area, &info, mParticleData.mData))
                : nullptr)
, mVisorParticleDesc(
      assetInfo.mData[3] != gkInvalidAssetId
          ? rstl::optional_object< TToken< CGenDescription > >(
                static_cast< const TToken< CGenDescription >& >(
                    NParticleUtilsMP1::build_gen_description(assetInfo.mData[3], areaId)))
          : rstl::optional_object< TToken< CGenDescription > >())
, mElectricSfx(assetInfo.mData[5])
, mFrozenData(assetInfo.mData[0], assetInfo.mData[6], assetInfo.mData[4], assetInfo.mData[1])
, mElectricBeamId(electricBeam)
, mElectricBeamDesc(static_cast< CParticleElectric2Description* >(nullptr))
, mExpansionVariable(CParticleVariablesDescription::CreateInvalidHandleInternal())
, mXRayGhost(false)
, mEnableEnergyPulse(true)
, mFiring(false)
, mDrawOwnerFirst(growingBeam)
, mPlayerDamaged(false)
, mHasInitialDamage(false)
, mInitialDamagePending(false)
, mMotionBlurWithBeam(motionBlur) {
  if (beamInfo.GetTextureId() != CObjectId::Invalid()) {
    mTexture =
        gpResourceStore->GetObj(NTextureFormat::build_texture_tag(beamInfo.GetTextureId(), areaId));
    mTexture->Lock();
  }
  if (beamInfo.GetGlowTextureId() != CObjectId::Invalid()) {
    mGlowTexture = gpResourceStore->GetObj(
        NTextureFormat::build_texture_tag(beamInfo.GetGlowTextureId(), areaId));
    mGlowTexture->Lock();
  }
  if (mContactFxDesc.valid()) {
    NScriptEffect::STransformEffectInfo effect;
    effect.mTransformType = 1;
    effect.x4_0_ = false;
    mContactEffect.reset(new (CMemoryPooled::AllocPooled(sizeof(CManagedEmitterEffectModule), true,
                                                         IAllocator::ECategory(0xf), nullptr))
                             CManagedEmitterEffectModule(*mContactFxDesc, effect, nullptr));
    mContactEffect->SetScale(beamInfo.GetContactFxScale() * CVector3f(1.f, 1.f, 1.f));
  }
  const CObjectId& electric = assetInfo.mData[2];
  if (electric != gkInvalidAssetId) {
    if (gpResourceFactory->GetTypeById(electric) == CElectricDescription::ResType()) {
      mVisorElectricDesc = static_cast< const TToken< CElectricDescription >& >(
          NParticleUtilsMP1::electric_build_description(electric, areaId));
    } else {
      mVisorElectric2Desc = static_cast< const TToken< CParticleElectric2Description >& >(
          TLockedToken< CParticleElectric2Description >(gpResourceStore->GetObj(
              CObjectTag(CParticleElectric2::StaticResType(), electric, areaId, nullptr))));
    }
  }
  mGeometry.reset(CStreamedGeometrySceneNodeProxy::Build(
      area.GetSceneProxy(), "CBeamProjectileMP1_StreamedGeoProxy", CTransform4f::skIdentity, true,
      CStreamedGeometrySceneNodeProxy::kDS_Sort1));
  if (mElectricBeamId != CObjectId::Invalid()) {
    mElectricBeamDesc =
        TLockedToken< CParticleElectric2Description >(gpResourceStore->GetObj(CObjectTag(
            CParticleElectric2::StaticResType(), mElectricBeamId, area.GetAssetId(), nullptr)));
    mElectricBeam.reset(static_cast< CParticleElectric2* >(NParticleUtilsMP1::electric2_build(
        area.GetSceneProxy(), mElectricBeamDesc,
        NParticleUtilsMP1::build_params(mgr, area, &info, mParticleData.mData), false)));
    if (mElectricBeam.get()) {
      mElectricBeam->SetParticleEmission(false, CParticleGen::kR_Yes);
      mElectricBeam->SetModulationColor(skWhite8, true);
      if (expansionVariable != CGuid::skInvalidGuidBase) {
        if (const CParticleVariablesDescription* variables =
                mElectricBeam->mParticleVariables.GetDescription()) {
          mExpansionVariable = variables->GetReal32Handle(expansionVariable);
        }
      }
    }
  }
  if (mPulseGen.get()) {
    NParticleUtilsMP1::elementgen_set_global_scale(*mPulseGen, beamInfo.GetPulseFxScale() *
                                                                   CVector3f(1.f, 1.f, 1.f));
    mPulseGen->SetParticleEmission(false, CParticleGen::kR_Yes);
  }
}

CPlasmaProjectileMP1::~CPlasmaProjectileMP1() {}

void* CPlasmaProjectileMP1::TypesMatch(int type) const {
  if (type == kTI_CPlasmaProjectileMP1) {
    return const_cast< CPlasmaProjectileMP1* >(this);
  }
  return CBeamProjectileMP1::TypesMatch(type);
}

void CPlasmaProjectileMP1::Touch(CActorMP1&, CStateManager&) {}

float CPlasmaProjectileMP1::UpdateBeamState(float dt, CStateManager& mgr) {
  switch (mExpansionState) {
  case kES_Attack:
    if (mExpansionT > 0.5f) {
      mExpansionT = 0.5f;
      mExpansionState = kES_Sustain;
    } else {
      mExpansionT += mExpansionSpeed * dt;
    }
    break;
  case kES_Sustain:
    if (mBeamAttributes & 4) {
      if (mLifeTimer > mLifeTime) {
        mExpansionState = kES_Release;
      } else {
        mLifeTimer += dt;
      }
    }
    break;
  case kES_Release:
    mExpansionT += mExpansionSpeed * dt;
    if (mExpansionT > 1.f) {
      mExpansionT = 1.f;
      mExpansionState = kES_Done;
      mEnableEnergyPulse = false;
    }
    break;
  case kES_Done:
    mShutdownTimer += dt;
    if (mShutdownTimer > mShutdownTime && (!mContactEffect.get() || mContactEffect->IsFinished())) {
      mExpansionState = kES_Inactive;
      ResetBeam(mgr, true);
    }
    break;
  default:
    break;
  }
  if (mElectricBeam.get() &&
      CParticleVariablesDescription::IsHandleValidInternal(mExpansionVariable.mIdx)) {
    const float expansion = mExpansionT <= 0.5f ? mExpansionT * FastReciprocalF(0.5f)
                                                : 1.f - (mExpansionT - 0.5f) * FastReciprocalF(0.5f);
    mElectricBeam->mParticleVariables.BindReal32(mExpansionVariable, expansion);
  }
  return -4.f * mExpansionT * (mExpansionT - 1.f);
}

void CPlasmaProjectileMP1::CreateVisorEffect(
    const rstl::optional_object< TToken< CGenDescription > >& particle,
    const rstl::optional_object< TToken< CElectricDescription > >& electric,
    const rstl::optional_object< TToken< CParticleElectric2Description > >& electric2,
    CStateManager& mgr) {
  CHUDBillboardEffectMP1::CreateHUDBillboardEffect(mgr, particle, electric, electric2, skWhite,
                                                   CHUDBillboardEffectMP1::EScaleType(1));
}

void CPlasmaProjectileMP1::PlayerResponse(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  CPlayerMP1& player = *gameLogic.GetPlayer();
  mPlayerEffectPulseTimer -= dt;
  if ((mExpansionState == kES_Attack || mExpansionState == kES_Sustain) &&
      GetDamageType() == kDT_Actor && GetCollisionActorId() == player.GetUniqueId()) {
    if (mHasInitialDamage && mInitialDamagePending) {
      CDamageInfoMP1 damage = GetCurrentDamageInfo();
      damage.SetDamage(mInitialDamage);
      gameLogic.ApplyDamage(mgr, GetUniqueId(), player.GetUniqueId(), GetOwnerId(), damage,
                            GetFilter(), NStateManagerLogicDefaults::default_knockback_dir(),
                            rstl::optional_object< CVector3f >(), true);
      mInitialDamagePending = false;
    }
    if (mPlayerEffectPulseTimer <= 0.f) {
      if ((mBeamAttributes & 8) && !mPlayerDamaged) {
        mPlayerDamaged = true;
        mPlayerDamageTimer = 0.f;
        player.PushSustainedDamage(mgr);
      }
      switch (GetType()) {
      case kWT_Power:
      case kWT_Plasma:
      case kWT_Lava:
        if (mVisorParticleDesc.valid()) {
          CreateVisorEffect(
              mVisorParticleDesc, rstl::optional_object< TToken< CElectricDescription > >(),
              rstl::optional_object< TToken< CParticleElectric2Description > >(), mgr);
        }
        break;
      case kWT_Ice:
        player.SetFrozenState(mgr, mFrozenData, GetOwnerGOC()->EntityGOC()->GetAreaAssetId());
        break;
      case kWT_Wave:
        if (mVisorElectricDesc.valid() || mVisorElectric2Desc.valid()) {
          CreateVisorEffect(rstl::optional_object< TToken< CGenDescription > >(),
                            mVisorElectricDesc, mVisorElectric2Desc, mgr);
          NMP1AudioUtils::CSfxManager::SfxStart(mElectricSfx, *GetOwnerGOC(), 0x7f, 0x40, false,
                                                0x7f, false, 0);
          gameLogic.GetPlayer()->SetHudDisable(3.f, 0.5f, 2.5f, CPlayerMP1::EHudDisableType(0));
          gameLogic.GetPlayer()->TryToBreakOrbit(gameLogic.GetPlayer()->GetOrbitTargetId(),
                                                 CPlayerMP1::kOB_ActivateOrbitSource, mgr);
          gameLogic.PlayerState()->StaticInterference().AddSource(GetUniqueId(), 0.2f, 3.f);
        }
        break;
      default:
        break;
      }
      mPlayerEffectPulseTimer = kEffectTimerDelay;
    }
  }
  if (mPlayerDamaged) {
    gameLogic.ApplyDamage(mgr, GetUniqueId(), player.GetUniqueId(), GetOwnerId(),
                          mSustainedDamage.MakeScaledForTime(dt), GetFilter(),
                          NStateManagerLogicDefaults::default_knockback_dir(),
                          rstl::optional_object< CVector3f >(), true);
    mPlayerDamageTimer += dt;
    if (mPlayerDamageTimer >= mPlayerDamageDuration) {
      player.PopSustainedDamage(mgr);
      mPlayerDamageTimer = 0.f;
      mPlayerDamaged = false;
    }
  }
}

void CPlasmaProjectileMP1::ResetElectricBeam() {
  mElectricBeam->Beam_Reset();
  mElectricBeam->SetParticleEmission(false, CParticleGen::kR_Yes);
  mElectricBeam->Update(CGameArchitectureSupport::GetSimulationTimeStep(),
                        NParticle::TUpdateFlags(1));
  mElectricBeam->ResetSystemTimeRecursive();
}

void CPlasmaProjectileMP1::UpdateFx(const CTransform4f& xf, float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  CauseDamage(mExpansionState == kES_Attack || mExpansionState == kES_Sustain);
  CBeamProjectileMP1::UpdateFx(xf, dt, mgr);
  PlayerResponse(dt, mgr);
  if (mBeamAttributes & 1) {
    rstl::reserved_vector< CVector3f, 8 >& cache = PointCache();
    for (int i = 7; i > 0; --i) {
      cache[i] = cache[i - 1];
    }
    cache[0] = GetCurrentPos();
  }
  const bool contact = GetDamageType() != kDT_None && mEnableEnergyPulse;
  if (mContactEffect.get()) {
    mContactPulseTimer -= dt;
    if (contact && mContactPulseTimer <= 0.f) {
      const CVector3f pos = GetCurrentPos() + kPositionBias * GetSurfaceNormal();
      mContactXf = CTransform4f::LookAt(pos, pos + GetSurfaceNormal(), CVector3f::skUpVector,
                                        1.9073486e-06f);
      mContactEffect->Start(*GetOwnerGOC()->EntityGOC(), mgr, NScriptEffect::kSB_Restart,
                            mParticleData.mData, 2);
      mContactPulseTimer = kContactFxDelayTime;
    } else {
      mContactEffect->Stop(NScriptEffect::kSB_Reset);
    }
    mContactEffect->Update(dt, mContactXf, mgr);
  }
  const float expansion = UpdateBeamState(dt, mgr);
  UpdateEnergyPulse(dt);
  mExpansion = expansion;
  mBeamAngle += dt * 720.f;
  if (mBeamAngle > 360.f) {
    mBeamAngle = 0.f;
  }
  mBeamWidth = expansion * GetMaxRadius();
  mEnergyPulseStart += mPulseSpeed * dt;
  if (mEnergyPulseStart > 5.f) {
    mEnergyPulseStart = 0.f;
  }
  if (mElectricBeamId != CObjectId::Invalid() && mElectricBeam.get()) {
    if (mExpansionState >= kES_Attack && mExpansionState <= kES_Release) {
      const CVector3f start = GetBeamTransform().GetTranslation();
      const CVector3f end = start + GetCurrentLength() * GetBeamTransform().GetColumn(2);
      mElectricBeam->SetParticleEmission(mElectricBeam->Beam_AllowEmission(), CParticleGen::kR_Yes);
      mElectricBeam->Beam_SetStartAndEndLocationAndUpdateExistingParticle(start, end);
      mElectricBeam->Update(dt, NParticle::TUpdateFlags(1));
    } else if (mElectricBeam->GetEmitterTimeSeconds() > 0.0) {
      ResetElectricBeam();
    }
  }
}

void CPlasmaProjectileMP1::UpdateEnergyPulse(float dt) {
  if (!mPulseGen.get()) {
    return;
  }
  if (GetDamageType() != kDT_None && mEnableEnergyPulse) {
    mEnergyPulseTimer -= dt;
    if (mEnergyPulseTimer <= 0.f) {
      mEnergyPulseTimer = 2.f * dt;
      mPulseGen->SetParticleEmission(true, CParticleGen::kR_Yes);
      const float count = GetCurrentLength() / GetMaxLength();
      for (float i = 0.f; i <= count; i += 0.1f) {
        const float z = i * GetMaxLength() + mEnergyPulseStart;
        if (z > GetCurrentLength()) {
          continue;
        }
        NParticleUtilsMP1::elementgen_set_translation(*mPulseGen, CVector3f(-0.f, 0.f, z));
        NParticleUtilsMP1::elementgen_force_particle_creation_after_external_transform_data_was_set(
            *mPulseGen, 1);
      }
      NParticleUtilsMP1::elementgen_set_global_orientation_and_translation(*mPulseGen,
                                                                           GetBeamTransform());
      mPulseGen->SetParticleEmission(false, CParticleGen::kR_Yes);
    }
  }
  mPulseGen->Update(dt, NParticle::TUpdateFlags(1));
}

bool CPlasmaProjectileMP1::CanRenderUnsorted(const CStateManager&) const { return false; }

void CPlasmaProjectileMP1::AddToRenderer(const CFrustumPlanes&, const CStateManager& mgr) const {
  if (GetActive()) {
    CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
    if (mContactEffect.get()) {
      NParticleUtilsMP1::add_effect_module_to_renderer(gameLogic, *mContactEffect);
    }
    if (mPulseGen.get() && (mBeamAttributes & 2)) {
      gameLogic.AddParticleGen(*mPulseGen, 0.f);
    }
    if (mElectricBeam.get()) {
      gameLogic.AddParticleGen(*mElectricBeam, 0.f);
    }
  }
  const CVector3f pos = GetBeamTransform().GetTranslation();
  EnsureRendered(mgr, pos, GetSortingBounds(mgr));
}

void CPlasmaProjectileMP1::Render(const CStateManager& mgr) const {
  if (!GetActive()) {
    return;
  }
  CTransform4f xf = GetBeamTransform();
  const CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  const bool xRay = gameLogic.GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_XRay;
  if (!(mBeamAttributes & 1)) {
    xf.AddTranslation(gameLogic.GetCameraManager()->GetGlobalCameraTranslation(mgr));
  }
  if ((mElectricBeamId == CObjectId::Invalid() || mMotionBlurWithBeam) && (mBeamAttributes & 1) &&
      mEnableEnergyPulse && mExpansionState != kES_Attack) {
    RenderMotionBlur(mgr);
  }
  if (mElectricBeamId == CObjectId::Invalid()) {
    const int flags = xRay ? 0x10 : 0;
    static const CColor4f skCoreColor =
        CGraphicsMath::SRGB_To_Linear(CColor4f(1.f, 1.f, 1.f, 0.3f));
    RenderBeam(mgr, xf, 3, 0.25f * mBeamWidth, skCoreColor, flags | 4);
    RenderBeam(mgr, xf * CTransform4f::RotateZ(CRelAngle::FromDegrees(mBeamAngle)), 4,
               0.5f * mBeamWidth, mInnerColorLinear, flags | 1);
    RenderBeam(mgr, xf * CTransform4f::RotateZ(CRelAngle::FromDegrees(-mBeamAngle)), 8, mBeamWidth,
               mOuterColorLinear, flags | 3);
    RenderBeam(mgr, xf, 6, 1.25f * mBeamWidth, mOuterColorLinear, flags | 0xd);
  }
}

void CPlasmaProjectileMP1::RenderMotionBlur(const CStateManager& mgr) const {
  const CVector3f origin = GetBeamTransform().GetTranslation();
  mGeometry->BeginDrawRequest(kPrim_TriangleStrip, 16, kCM_None, SBlendModeState(kBM_Alpha),
                              SDepthModeState(kDM_Test), CTransform4f::skIdentity,
                              rstl::optional_object< CToken >());
  const float exposure = mgr.SceneManager()->GetPostFXManager()->GetInverseExposure(kEU_Auto);
  const CColor4f end =
      CColor4f::ScaleRGB(CColor4f(mOuterColorLinear.GetRed(), mOuterColorLinear.GetGreen(),
                                  mOuterColorLinear.GetBlue(), 0.f),
                         exposure);
  const CColor4f start =
      CColor4f::ScaleRGB(CColor4f(mOuterColorLinear.GetRed(), mOuterColorLinear.GetGreen(),
                                  mOuterColorLinear.GetBlue(), 63.f / 255.f),
                         exposure);
  const rstl::reserved_vector< CVector3f, 8 >& cache = GetPointCache();
  for (int i = 0; i < 8; ++i) {
    const CColor4f color = CColor4f::Lerp(start, end, i / 8.f);
    mGeometry->AddVertex(origin, skNoUV, color);
    mGeometry->AddVertex(cache[i], skNoUV, color);
  }
  mGeometry->EndDrawRequest();
}

void CPlasmaProjectileMP1::RenderBeam(const CStateManager& mgr, const CTransform4f& xf, int subdivs,
                                      float width, const CColor4f& color, int flags) const {
  rstl::optional_object< CToken > texture;
  if (flags & 1) {
    texture = flags & 8 ? mGlowTexture : mTexture;
    if (!texture.valid() || !texture->HasLoaded()) {
      return;
    }
  }
  const float length = GetCurrentLength();
  const float pulseStart = mEnergyPulseStart;
  const float uvLength = (flags & 3) == 3 ? 2.f : 0.5f * length;
  const CColor4f modColor = CColor4f::ScaleRGB(
      color, mgr.SceneManager()->GetPostFXManager()->GetInverseExposure(kEU_Auto));
  const SBlendModeState blend = flags & 4 ? SBlendModeState(kBM_Additive)
                                : flags & 0x10
                                    ? SBlendModeState(kBE_Equation4, kBF_One, kBF_One,
                                                      kBE_Equation4, kBF_One, kBF_One, modColor)
                                    : SBlendModeState(kBM_Add);
  mGeometry->BeginDrawRequest(kPrim_TriangleStrip, 2 * subdivs + 2, kCM_None, blend,
                              SDepthModeState(kDM_Test), xf, texture);
  mGeometry->SetTextureModColor(modColor);
  mGeometry->SetTextureWrapMode(ETextureWrap(1));
  const float angleStep = 6.2831855f / subdivs;
  const float uvStart = -0.0625f * pulseStart;
  float angle = 0.f;
  if (flags & 8) {
    for (int i = 0; i <= subdivs; ++i) {
      const float x = CMath::FastCosR(angle);
      const float y = CMath::FastSinR(angle);
      const CVector3f start(-x * width, y * width, 0.f);
      mGeometry->AddVertex(start, CVector2f(0.5f * y, uvStart), modColor);
      mGeometry->AddVertex(start + CVector3f(-0.f, 0.f, length),
                           CVector2f(0.5f * y, uvStart + uvLength), modColor);
      angle += angleStep;
    }
  } else {
    bool flip = false;
    for (int i = 0; i <= subdivs; ++i) {
      const float x = CMath::FastCosR(angle);
      const float y = CMath::FastSinR(angle);
      const CVector3f start(-x * width, y * width, 0.f);
      const float u = flip ? width : 0.f;
      mGeometry->AddVertex(start, CVector2f(u, uvStart), modColor);
      mGeometry->AddVertex(start + CVector3f(-0.f, 0.f, length), CVector2f(u, uvStart + uvLength),
                           modColor);
      angle += angleStep;
      flip = !flip;
    }
  }
  mGeometry->EndDrawRequest();
}

void CPlasmaProjectileMP1::Fire(const CTransform4f& xf, CStateManager&, bool xRayGhost) {
  SetActive(true);
  mXRayGhost = xRayGhost;
  mEnableEnergyPulse = true;
  mFiring = true;
  mInitialDamagePending = mHasInitialDamage;
  mExpansionState = kES_Attack;
  if (mBeamAttributes & 1) {
    rstl::reserved_vector< CVector3f, 8 >& cache = PointCache();
    for (int i = 0; i < 8; ++i) {
      cache[i] = xf.GetTranslation();
    }
  }
}

void CPlasmaProjectileMP1::ResetBeam(CStateManager& mgr, bool fullReset) {
  if (fullReset) {
    CBeamProjectileMP1::ResetBeam(mgr, true);
    SetActive(false);
    mExpansionState = kES_Inactive;
    mLifeTimer = 0.f;
    mExpansionT = 0.f;
    mBeamAngle = 0.f;
    mShutdownTimer = 0.f;
    mContactPulseTimer = 0.f;
    mEnergyPulseTimer = 0.f;
    mPlayerEffectPulseTimer = 0.f;
    mFiring = false;
    if (mContactEffect.get()) {
      mContactEffect->Stop(NScriptEffect::EStopBehavior(2));
    }
    if (mPulseGen.get()) {
      mPulseGen->SetParticleEmission(false, CParticleGen::kR_Yes);
    }
    if (mElectricBeam.get() && mElectricBeam->GetEmitterTimeSeconds() > 0.0) {
      ResetElectricBeam();
    }
    if (mPlayerDamaged) {
      GameLogicMP1(mgr).GetPlayer()->PopSustainedDamage(mgr);
      mPlayerDamageTimer = 0.f;
      mPlayerDamaged = false;
    }
  } else {
    mFiring = false;
    mExpansionState = kES_Release;
    if (mContactEffect.get()) {
      mContactEffect->Stop(NScriptEffect::kSB_Reset);
    }
    if (mPulseGen.get()) {
      mPulseGen->SetParticleEmission(false, CParticleGen::kR_Yes);
    }
  }
}

void CPlasmaProjectileMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                           CStateManager& mgr) {
  CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  switch (msg) {
  case kSM_Registered: {
    SetThermalFlags(kTF_Hot);
    const TLockedToken< CWeaponDescription > desc = Projectile().GetWeaponDescription();
    if (desc->Get_x100().valid()) {
      const rstl::ncrc_ptr< CSceneProxy >& scene = Area()->GetSceneProxy();
      const TLockedToken< CGenDescription > gen = *desc->Get_x100();
      x710_.reset(NParticleUtilsMP1::elementgen_build(
          scene, gen, NParticleUtilsMP1::build_params(mgr, *Area(), this, mParticleData.mData)));
    }
    const TUniqueId owner = GetOwnerId();
    if (mDrawOwnerFirst) {
      SetDrawParent(owner);
    }
    gameLogic.AddWeaponId(owner, GetType());
    break;
  }
  case kSM_Deleted:
    gameLogic.RemoveWeaponId(GetOwnerId(), GetType());
    if (mPlayerDamaged) {
      gameLogic.GetPlayer()->PopSustainedDamage(mgr);
      mPlayerDamaged = false;
    }
    mGeometry.reset();
    break;
  default:
    break;
  }
  CGameProjectileMP1::AcceptScriptMsg(msg, sender, mgr);
}

void CPlasmaProjectileMP1::SetPlayerSustainedDamage(float duration, const CDamageInfoMP1& damage) {
  if (duration > 0.f) {
    mPlayerDamageDuration = duration;
    mBeamAttributes |= 8;
    mSustainedDamage = damage;
  } else {
    mBeamAttributes &= ~8;
  }
}

void CPlasmaProjectileMP1::SetInitialDamage(float damage) {
  mInitialDamage = damage;
  mHasInitialDamage = damage > 0.f;
}
