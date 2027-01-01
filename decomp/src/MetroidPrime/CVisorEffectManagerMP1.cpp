#include "MetroidPrime/CVisorEffectManagerMP1.hpp"

#include "Kyoto/Basics/COsContext.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CParticleElectric2.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArchitectureSupport.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGameRenderCommandState.hpp"
#include "MetroidPrime/CPerformanceHintManager.hpp"
#include "MetroidPrime/CPortalFrustumManagerMP1.hpp"
#include "MetroidPrime/CPostFXManager.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CFirstPersonCameraMP1.hpp"
#include "MetroidPrime/Components/CExplosionMP1GOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NRenderLooseData.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/SPerformanceHint.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderLooseDataMP1.hpp"
#include "MetroidPrime/ScriptObjects/CHUDBillboardEffectMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_by_doubling.hpp"

// How many times a quarter of the screen a splat of goo covers when its effect doesn't say.
static const float skMinSplatSize = 1.4f;
static const float skMaxSplatSize = 2.1f;
static const CObjectId skCostlyEffect(CGuid("534b0bdf-8432-4d82-b1a1-5024c41b05ad"));
static const CGuid skGooSizeVariable("0c7177e8-ec26-4794-b8f3-64e9517fa245");

const CColor4f CVisorEffectManagerMP1::CDamageTintColor::skDefaultColor(0.f, 0.f, 0.f, 0.f);
const TUniqueId CVisorEffectManagerMP1::skInvalidEffectId = kInvalidUniqueId;

// How many of the pixels there are when the picture has so many lines.
static inline float ResolutionScale(float lines) {
  const float scale = lines / 1080.f;
  return scale * scale;
}

static inline uint GetScreenPixels() { return uint(COsContext::GetScreenWidth() * COsContext::GetScreenHeight()); }

static inline void GetSplatSizes(CParticleGen& gen, float& min, float& max) {
  const SVisorEffectDataResult data = gen.MPT_GetVisorEffectData();
  if (data.valid()) {
    min = CMath::FastMin(data->mSplatSize1, data->mSplatSize2);
    max = CMath::FastMax(data->mSplatSize1, data->mSplatSize2);
  } else {
    min = skMinSplatSize;
    max = skMaxSplatSize;
  }
}

static inline void LowerScale(SPerformanceHint& hint, float scale) {
  hint.mDynamicResolution.mExplicit.mScale = CMath::FastMin(hint.mDynamicResolution.mExplicit.mScale, scale);
}

void CVisorEffectManagerMP1::CDamageTintColor::Update(float t) {
  mCurrent = CColor4f::Add(CColor4f::Scale(mFrom, 1.f - t), CColor4f::Scale(mTo, t));
}

void CVisorEffectManagerMP1::CDamageTintColor::SetTargetColor(const CColor4f& color, ETransitionType transition) {
  if (transition == kTT_FromCurrent) {
    mFrom = mCurrent;
  }
  mTo = color;
}

void CVisorEffectManagerMP1::CInterpolatedValue::Update(float t) { mCurrent = (1.f - t) * mFrom + mTo * t; }

void CVisorEffectManagerMP1::CInterpolatedValue::SetTargetValue(float value, ETransitionType transition) {
  if (transition == kTT_FromCurrent) {
    mFrom = mCurrent;
  }
  mTo = value;
}

CVisorEffectManagerMP1::SBillboardEffectInfo::SBillboardEffectInfo(const TUniqueId& id, float time)
: mId(id), mLastParticleTime(time), mPriority(kME_Count) {}

CVisorEffectManagerMP1::SVisorGooEntry::SVisorGooEntry(uint pixels, const CVector3f& position)
: mPixels(pixels), mPosition(position) {}

CVisorEffectManagerMP1::CVisorEffectManagerMP1()
: mManagedEffects{skInvalidEffectId, skInvalidEffectId, skInvalidEffectId, skInvalidEffectId, skInvalidEffectId}
, mManagedEffectRefCounts{0, 0, 0, 0, 0}
, mGooPixels(0)
, mElectricTicks(0)
, mGooSizeVariable(0)
, mReflectionFadeTime(0.f)
, mReflectionFade(kRF_None)
, mPerformanceHintActive(false)
, mPerformanceHint(NEW SPerformanceHint())
, mTime(0.f)
, mTintEffect(skInvalidEffectId)
, mTintTransitionTime(0.f)
, mTintTime(0.f)
, mOuterTint(CDamageTintColor::skDefaultColor)
, mInnerTint(CDamageTintColor::skDefaultColor)
, mTint(CColor4f(1.f, 1.f, 1.f, 1.f))
, mBloomScale(1.f) {
  mBillboardEffects.reserve(8);
  mExplosions.reserve(8);
  mFaceReflectionData.reset(NEW SLdrSamusFaceReflectionLooseData());
  {
    SLdrRenderLooseDataMP1 data;
    if (NRenderLooseDataMP1::load_render_data(data, *gpResourceFactoryImpl, *gpResourceStore)) {
      *mFaceReflectionData = rstl::move(data.mSamusFaceReflectionLooseData);
    }
  }
  mPerformanceHint->mDynamicResolution.mMode = NDynamicResolution::kM_Explicit;
  mPerformanceHint->mDynamicResolution.mExplicit.mScale = 0.8f;
  mPerformanceHint->mDynamicResolution.mExplicit.mTransition = 1;
}

CVisorEffectManagerMP1::~CVisorEffectManagerMP1() {}

void CVisorEffectManagerMP1::Shutdown(CStateManager& mgr) {
  if (mPerformanceHintActive) {
    mgr.GameData()->PerformanceHintManager().RemovePerformanceHint(*mPerformanceHint);
  }
}

void CVisorEffectManagerMP1::Update(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (logic.GetGameState() == CStateManagerGameLogicMP1::kGS_SoftPaused) {
    return;
  }
  mReflectionFadeTime = CMath::FastMax(0.f, mReflectionFadeTime - dt);
  if (mReflectionFadeTime == 0.f) {
    mReflectionFade = kRF_None;
  }

  if (mManagedEffects[kME_WaterRunoff] != skInvalidEffectId && logic.GetCameraManager()->GetInsideFluid(mgr)) {
    if (CGameObjectComponent* effect = mgr.ObjectManager().GetComponentById(mManagedEffects[kME_WaterRunoff])) {
      mgr.ObjectManager().DeleteEntityRequest(*effect->EntityGOC());
    }
  }
  if (mManagedEffects[kME_WaterRunoff] != skInvalidEffectId &&
      logic.GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Thermal) {
    if (CGameObjectComponent* effect = mgr.ObjectManager().GetComponentById(mManagedEffects[kME_WaterRunoff])) {
      mgr.ObjectManager().DeleteEntityRequest(*effect->EntityGOC());
    }
  }

  bool costly = false;
  bool veryCostly = false;
  if (mBillboardEffects.empty()) {
    mTime = 0.f;
  } else {
    mTime += dt;
    for (const SBillboardEffectInfo& info : mBillboardEffects) {
      const CHUDBillboardEffectMP1* const effect = TCastToConstPtr< CHUDBillboardEffectMP1 >(logic.GetObjectById(info.mId));
      if (effect == nullptr) {
        continue;
      }
      if (effect->IsCostly()) {
        costly |= effect->GetParticleGen()->HasAnyParticlesRecursive();
      }
      veryCostly |= effect->GetParticleGen()->GetAssetId() == skCostlyEffect;
    }
  }

  const bool manyEffects =
      GetNumActiveManagedEffects() != 0 || veryCostly || costly || uint(mBillboardEffects.size()) > 2;
  const bool unmorphed = logic.GetPlayer()->GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphed;
  const float drainTime = logic.GetPlayer()->GetEnergyDrain().GetEnergyDrainTime();
  const bool explosions = mExplosions.size() > 0;
  const float interference = logic.GetPlayerState()->GetStaticInterference().GetTotalInterference();
  const bool effects = unmorphed && (manyEffects || drainTime > 0.f || explosions || interference > 0.f);
  const bool metroids = AreTooManyMetroidsTooClose(mgr);
  const bool active = metroids || effects;
  if (active) {
    SPerformanceHint& hint = *mPerformanceHint;
    NDynamicResolution::SDesc& resolution = hint.mDynamicResolution;
    resolution.mExplicit.mTransition =
        mManagedEffects[kME_Electric] == skInvalidEffectId && mManagedEffects[kME_WaterRunoff] == skInvalidEffectId &&
        !veryCostly && !costly && mManagedEffects[kME_Projectile] == skInvalidEffectId;
    hint.mPriority = 10;
    resolution.mMode = NDynamicResolution::kM_Explicit;
    resolution.mExplicit.mScale = 1.f;
    if (drainTime > 0.f) {
      LowerScale(hint, 0.8f);
    }
    if (interference > 0.f) {
      static const float skInterferenceScale = ResolutionScale(768.f);
      LowerScale(hint, skInterferenceScale);
      hint.mPriority = 1000;
    }
    if (costly) {
      LowerScale(hint, 0.8f);
    }
    if (veryCostly) {
      LowerScale(hint, 0.7f);
    }
    if (mManagedEffects[kME_Projectile] != skInvalidEffectId) {
      LowerScale(hint, IsAtMaxVisorGoo(mgr) ? 0.8f : 0.9f);
    }
    if (mManagedEffects[kME_WaterRunoff] != skInvalidEffectId) {
      LowerScale(hint, 0.9f);
    }
    if (metroids && !effects) {
      resolution.mMode = NDynamicResolution::kM_Monitor;
      resolution.mMonitor.x8_ = 0.9f;
      resolution.mMonitor.mScale = 1.f;
      resolution.mMonitor.x0_ = 2.666f;
    } else if (metroids) {
      resolution.mExplicit.mScale =
          CMath::FastMax(NRenderDebugDefaults::skDynamicResolutionMinimumScale, resolution.mExplicit.mScale * 0.9f);
    }
    if (resolution.mExplicit.mScale == 1.f) {
      resolution.mExplicit.mScale = 0.8f;
    }
  }
  if (mPerformanceHintActive != active) {
    mPerformanceHintActive = active;
    CPerformanceHintManager& hints = mgr.GameData()->PerformanceHintManager();
    if (active) {
      hints.AddPerformanceHint(*mPerformanceHint);
    } else {
      hints.RemovePerformanceHint(*mPerformanceHint);
    }
  }
  UpdateVisorEffectOverrides(mgr, dt);
}

bool CVisorEffectManagerMP1::HasActiveManagedEffect(EManagedEffectType type) const {
  return mManagedEffects[type] != skInvalidEffectId;
}

TUniqueId CVisorEffectManagerMP1::GetManagedEffectId(EManagedEffectType type) const { return mManagedEffects[type]; }

uint CVisorEffectManagerMP1::GetNumActiveManagedEffects() const {
  uint count = 0;
  for (const TUniqueId& id : mManagedEffects) {
    if (id != skInvalidEffectId) {
      ++count;
    }
  }
  return count;
}

bool CVisorEffectManagerMP1::AreTooManyMetroidsTooClose(const CStateManager& mgr) const {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CTransform4f& camera = mgr.DisplayManager()->GetCurrentCameraTransform(mgr);
  const CVector3f forward = camera.GetColumn(2);
  const CVector3f position = camera.GetColumn(3);
  int count = 0;
  for (TMP1ObjectIterator< TListeningAiMP1List > it(logic.GetGameObjectSmallList(kGOL_ListeningAi));
       IMP1EntityBaseGOC* const object = it.Next();) {
    const CEntityMP1* const entity = object->GetEntityMP1();
    if (TCastToConstPtr< CMetroidMP1 >(*entity) == nullptr && TCastToConstPtr< CMetroidBetaMP1 >(*entity) == nullptr) {
      continue;
    }
    const CVector3f offset = object->EntityGOC()->Placement().mTransform.GetColumn(3) - position;
    if (offset.MagSquared() > 144.f) {
      continue;
    }
    if (CVector3f::Dot(forward, offset.AsNormalizedOrZero()) < 0.25f) {
      continue;
    }
    ++count;
  }
  return count > 1;
}

bool CVisorEffectManagerMP1::IsAtMaxVisorGoo(CStateManager& mgr) {
  if (mManagedEffects[kME_Projectile] == skInvalidEffectId) {
    return false;
  }
  const CHUDBillboardEffectMP1* const effect =
      TCastToConstPtr< CHUDBillboardEffectMP1 >(GameLogicMP1(mgr).GetObjectById(mManagedEffects[kME_Projectile]));
  if (effect == nullptr || !effect->IsElementGen()) {
    return false;
  }
  CElementGen& gen = static_cast< CElementGen& >(*effect->GetParticleGen());
  if (gen.GetParticleCountRecursive() >= kMaxVisorGoo) {
    return true;
  }
  float min;
  float max;
  GetSplatSizes(gen, min, max);
  const float pixels = GetScreenPixels();
  return min < 0.01f || (pixels * 1.5f - mGooPixels) / (pixels * 0.25f) < min;
}

void CVisorEffectManagerMP1::UpdateVisorEffectOverrides(CStateManager& mgr, float dt) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  TUniqueId active = skInvalidEffectId;
  if (logic.GetPlayer()->GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphed) {
    for (const SBillboardEffectInfo& info : mBillboardEffects) {
      const CHUDBillboardEffectMP1* const effect = TCastToPtr< CHUDBillboardEffectMP1 >(logic.ObjectById(info.mId));
      if (effect == nullptr) {
        continue;
      }
      const SVisorEffectDataResult data = effect->GetParticleGen()->MPT_GetVisorEffectData();
      bool over = true;
      if (data.valid() && data->mDuration != 0) {
        over = data->mDuration != -1 && data->mDuration * (1.f / 60.f) < mTime - info.mLastParticleTime;
      }
      const bool hasParticles = effect->GetParticleGen()->HasAnyParticlesRecursive();
      if (over || !hasParticles) {
        continue;
      }
      active = info.mId;
      if (active != mTintEffect) {
        SetDamageTintTransitionTime(0.1f);
        mOuterTint.SetTargetColor(data->mOuterTint, kTT_FromCurrent);
        mInnerTint.SetTargetColor(data->mInnerTint, kTT_FromCurrent);
        mTint.SetTargetColor(data->mTint, kTT_FromCurrent);
        mBloomScale.SetTargetValue(data->mBloomScale, kTT_FromCurrent);
      }
      break;
    }
  }

  if (active == skInvalidEffectId) {
    if (mTintEffect != active) {
      SetDamageTintTransitionTime(0.25f);
      mOuterTint.SetTargetColor(CDamageTintColor::skDefaultColor, kTT_FromCurrent);
      mInnerTint.SetTargetColor(CDamageTintColor::skDefaultColor, kTT_FromCurrent);
      mTint.SetTargetColor(CColor4f(1.f, 1.f, 1.f, 1.f), kTT_FromCurrent);
      mBloomScale.SetTargetValue(1.f, kTT_FromCurrent);
    }
    mTintEffect = active;
  } else {
    mTintEffect = active;
    if (const CHUDBillboardEffectMP1* effect = TCastToPtr< CHUDBillboardEffectMP1 >(logic.ObjectById(active))) {
      const SVisorEffectDataResult data = effect->GetParticleGen()->MPT_GetVisorEffectData();
      mOuterTint.SetTargetColor(data->mOuterTint, kTT_KeepStart);
      mInnerTint.SetTargetColor(data->mInnerTint, kTT_KeepStart);
      mTint.SetTargetColor(data->mTint, kTT_KeepStart);
      mBloomScale.SetTargetValue(data->mBloomScale, kTT_KeepStart);
    }
  }

  if (HasDamageTintOverride()) {
    mTintTime = CMath::FastMin(mTintTransitionTime, mTintTime + dt);
    const float t = GetDamageTintTransitionPercent();
    mOuterTint.Update(t);
    mInnerTint.Update(t);
    mTint.Update(t);
    mBloomScale.Update(t);
    if (mManagedEffects[kME_SteamShip] == skInvalidEffectId) {
      mgr.SceneManager()->PostFXManager()->BloomEffectManager().SetVisorEffectScale(mBloomScale.GetValue());
    }
  }
}

void CVisorEffectManagerMP1::AddBillboardEffect(const TUniqueId& id) {
  rstl::reserve_by_doubling(mBillboardEffects, ulong(long(mBillboardEffects.size()) + 1), 1);
  mBillboardEffects.push_back(SBillboardEffectInfo(id, mTime));
  if (mBillboardEffects.size() == 1) {
    mReflectionFadeTime = 0.5f;
    mReflectionFade = kRF_Out;
  }
  rstl::sort(mBillboardEffects.begin(), mBillboardEffects.end());
}

void CVisorEffectManagerMP1::RemoveBillboardEffect(const TUniqueId& id) {
  if (!mBillboardEffects.empty()) {
    rstl::vector< SBillboardEffectInfo >::iterator it = mBillboardEffects.begin();
    while (it->mId != id) {
      if (++it == mBillboardEffects.end()) {
        return;
      }
    }
    *it = mBillboardEffects.back();
    mBillboardEffects.pop_back();
    if (!mBillboardEffects.empty()) {
      return;
    }
  }
  mReflectionFadeTime = 0.5f;
  mReflectionFade = kRF_In;
}

bool CVisorEffectManagerMP1::TriggersFaceReflection(NParticle::EFaceReflectMode mode, const CVector3f& from,
                                                    const CVector3f& to) const {
  if (mFaceReflectionData.get() == nullptr) {
    return false;
  }
  const float distance = (to - from).Magnitude();
  switch (mode) {
  case NParticle::kFRM_Unknown1:
    return distance < mFaceReflectionData->mMode1.mMaxDistance;
  case NParticle::kFRM_Unknown2:
    return distance < mFaceReflectionData->mMode2.mMaxDistance;
  case NParticle::kFRM_Unknown3:
    return distance < mFaceReflectionData->mMode3.mMaxDistance;
  default:
    return false;
  }
}

void CVisorEffectManagerMP1::AddExplosionEffect(CStateManager& mgr, const CVector3f& pos, const TUniqueId& explosion) {
  if (!mBillboardEffects.empty()) {
    return;
  }
  const CExplosionMP1GOC* const component =
      TCastToPtr< CExplosionMP1GOC >(mgr.ObjectManager().GetComponentById(explosion));
  if (component == nullptr) {
    return;
  }
  const rstl::optional_object< CExplosionMP1 >& entity = component->GetOptExplosionMP1();
  if (!entity.valid()) {
    return;
  }
  const NParticle::EFaceReflectMode mode = NParticle::EFaceReflectMode(entity->GetFaceReflectMode());
  if (mode == NParticle::kFRM_None) {
    return;
  }
  const CFirstPersonCameraMP1* const camera =
      TCastToConstPtr< CFirstPersonCameraMP1 >(GameLogicMP1(mgr).GetCameraManager()->GetCurrentCamera(mgr));
  if (camera != nullptr && TriggersFaceReflection(mode, camera->GetTransform().GetColumn(3), pos)) {
    rstl::reserve_by_doubling(mExplosions, ulong(long(mExplosions.size()) + 1), 1);
    mExplosions.push_back(explosion);
  }
}

void CVisorEffectManagerMP1::RemoveExplosionEffect(const TUniqueId& explosion) {
  for (TUniqueId& id : mExplosions) {
    if (id == explosion) {
      id = mExplosions.back();
      mExplosions.pop_back();
      return;
    }
  }
}

void CVisorEffectManagerMP1::SetManagedEffect(EManagedEffectType type, const TUniqueId& id, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (mManagedEffects[type] != skInvalidEffectId) {
    if (CHUDBillboardEffectMP1* old = TCastToPtr< CHUDBillboardEffectMP1 >(logic.ObjectById(mManagedEffects[type]))) {
      old->SetManagedEffectType(kME_None);
    }
  }
  mManagedEffects[type] = id;
  CHUDBillboardEffectMP1* effect = nullptr;
  if (id != skInvalidEffectId) {
    effect = TCastToPtr< CHUDBillboardEffectMP1 >(const_cast< CEntityMP1* >(logic.GetObjectById(id)));
    if (effect != nullptr) {
      effect->SetManagedEffectType(type);
      for (SBillboardEffectInfo& info : mBillboardEffects) {
        if (info.mId == id) {
          info.mPriority = type;
          rstl::sort(mBillboardEffects.begin(), mBillboardEffects.end());
          break;
        }
      }
    }
  }

  if (type == kME_Projectile) {
    if (mManagedEffects[kME_Projectile] == skInvalidEffectId) {
      mGoo.clear();
      mGooSizeVariable = SParticleVarRealHandle(0);
      mGooPixels = 0;
    } else {
      effect->GetParticleGen()->Update(CGameArchitectureSupport::GetSimulationTimeStep(), NParticle::TUpdateFlags());
      const CParticleVariablesDescription* const variables =
          effect->GetParticleGen()->mParticleVariables.GetDescription();
      if (variables != nullptr) {
        mGooSizeVariable = variables->GetReal32Handle(skGooSizeVariable);
        if (!CParticleVariablesDescription::IsHandleValidInternal(mGooSizeVariable.mIdx)) {
          mGooSizeVariable = variables->GetOnlyReal32Handle();
          CParticleVariablesDescription::IsHandleValidInternal(mGooSizeVariable.mIdx);
        }
      } else {
        mGooSizeVariable = SParticleVarRealHandle(0);
      }
    }
  } else if (type == kME_Electric) {
    mElectricTicks = 0;
  }
}

void CVisorEffectManagerMP1::AddEffectParticle(EManagedEffectType type, CStateManager& mgr) {
  switch (type) {
  case kME_Electric:
    ExtendElectricEffectLifetime(mgr);
    break;
  case kME_Projectile:
    AddVisorGooSplat(mgr);
    break;
  default:
    break;
  }
}

void CVisorEffectManagerMP1::ExtendElectricEffectLifetime(CStateManager& mgr) {
  if (mManagedEffects[kME_Electric] == skInvalidEffectId) {
    return;
  }
  const CHUDBillboardEffectMP1* const effect =
      TCastToConstPtr< CHUDBillboardEffectMP1 >(GameLogicMP1(mgr).GetObjectById(mManagedEffects[kME_Electric]));
  if (effect == nullptr) {
    return;
  }
  CParticleElectric2& gen = static_cast< CParticleElectric2& >(*effect->GetParticleGen());
  const int elapsed = gen.GetEmitterTimeTicks() - mElectricTicks;
  mElectricTicks = gen.GetEmitterTimeTicks();
  gen.AddToSystemLifetimeTicks(rstl::max_val(elapsed, 0));
  UpdateEffectLastParticleTime(mManagedEffects[kME_Electric]);
}

void CVisorEffectManagerMP1::AddVisorGooSplat(CStateManager& mgr) {
  if (mManagedEffects[kME_Projectile] == skInvalidEffectId) {
    return;
  }
  const CHUDBillboardEffectMP1* const effect =
      TCastToConstPtr< CHUDBillboardEffectMP1 >(GameLogicMP1(mgr).GetObjectById(mManagedEffects[kME_Projectile]));
  if (effect == nullptr || !effect->IsElementGen()) {
    return;
  }
  CElementGen& gen = static_cast< CElementGen& >(*effect->GetParticleGen());
  const int particles = gen.GetParticleCountRecursive();
  while (particles < mGoo.size()) {
    mGooPixels -= mGoo.first()->mPixels;
    mGoo.pop_front();
  }
  if (particles >= kMaxVisorGoo) {
    return;
  }
  float min;
  float max;
  GetSplatSizes(gen, min, max);
  const float pixels = GetScreenPixels();
  if (min < 0.01f) {
    return;
  }
  const float all = pixels * 1.5f;
  const float splat = pixels * 0.25f;
  const float room = (all - mGooPixels) / splat;
  if (room < min) {
    return;
  }
  CRandom16& random = mgr.AreaManager()->CurrentArea()->Random();
  const CVector3f position =
      CalculateRandomVisorGooPosition(random, CMath::FastMin((splat + mGooPixels) / all, 1.f));
  const float size = random.RangeF(min, CMath::FastMin(room, max));
  const uint splatPixels = uint(splat * size);
  gen.mParticleVariables.BindReal32(mGooSizeVariable, size);
  gen._CreateNewParticleAtPositionsIncludingChildren(1, &position);
  mGoo.push_back(SVisorGooEntry(splatPixels, position));
  mGooPixels += splatPixels;
  UpdateEffectLastParticleTime(mManagedEffects[kME_Projectile]);
}

void CVisorEffectManagerMP1::IncrementManagedEffectRefCount(EManagedEffectType type) {
  ++mManagedEffectRefCounts[type];
}

void CVisorEffectManagerMP1::DecrementManagedEffectRefCount(EManagedEffectType type) {
  if (mManagedEffectRefCounts[type] > 0) {
    --mManagedEffectRefCounts[type];
  }
}

void CVisorEffectManagerMP1::StopManagedEffect(CStateManager& mgr, EManagedEffectType type) {
  if (mManagedEffects[type] != skInvalidEffectId) {
    GameLogicMP1(mgr).DeleteObjectRequest(mManagedEffects[type]);
  }
}

const CHUDBillboardEffectMP1* CVisorEffectManagerMP1::GetActiveVisorEffect(const CStateManager& mgr,
                                                                           EManagedEffectType type) const {
  if (mManagedEffects[type] == skInvalidEffectId) {
    return nullptr;
  }
  return TCastToConstPtr< CHUDBillboardEffectMP1 >(GameLogicMP1(mgr).GetObjectById(mManagedEffects[type]));
}

void CVisorEffectManagerMP1::UpdateEffectLastParticleTime(const TUniqueId& id) {
  for (SBillboardEffectInfo& info : mBillboardEffects) {
    if (info.mId == id) {
      info.mLastParticleTime = mTime;
      return;
    }
  }
}

void CVisorEffectManagerMP1::SetDamageTintTransitionTime(float time) {
  mTintTransitionTime = time;
  mTintTime = 0.f;
}

bool CVisorEffectManagerMP1::HasDamageTintOverride() const {
  return mTintEffect != skInvalidEffectId || mTintTime != mTintTransitionTime;
}

float CVisorEffectManagerMP1::GetDamageTintTransitionPercent() const {
  return mTintTransitionTime == 0.f ? 1.f : mTintTime / mTintTransitionTime;
}

CVector3f CVisorEffectManagerMP1::CalculateRandomVisorGooPosition(CRandom16& random, float fullness) {
  const float angle = random.RangeF(0.f, 6.2831855f);
  const float distance = random.RangeF(0.4f, (0.9f - 0.4f) * fullness + 0.4f);
  const float x = distance * CMath::FastSinR(angle);
  const float y = distance * CMath::FastCosR(angle);
  CVector3f position(x, y, 0.f);
  if (mGoo.empty()) {
    return position;
  }
  // Not too close to other splats.
  for (int i = 0; i < 3; ++i) {
    bool isFree = true;
    for (const SVisorGooEntry& entry : mGoo) {
      const CVector3f offset = entry.mPosition - position;
      const float distanceSq = offset.MagSquared();
      if (distanceSq >= 0.33f * 0.33f) {
        continue;
      }
      const float length = __builtin_fabsf(distanceSq) < 1e-5f ? 0.f : CMath::SqrtF(distanceSq);
      const CVector3f direction =
          __builtin_fabsf(length) < 1e-5f ? CVector3f(0.f, 1.f, 0.f) : offset * (1.f / length);
      position = entry.mPosition - direction * 0.33f;
      isFree = false;
    }
    if (isFree) {
      break;
    }
  }
  // Nor in the middle: what is there goes to the other side.
  const float length = position.Magnitude();
  if (length < 0.4f) {
    const CVector3f direction =
        __builtin_fabsf(length) < 1e-5f ? CVector3f(0.f, 1.f, 0.f) : position.AsNormalized();
    position = -(direction * (0.4f - length) + position);
  }
  return position;
}

float CVisorEffectManagerMP1::GetFaceReflectionAlphaModifier() const {
  if (mReflectionFade == kRF_None) {
    return mBillboardEffects.empty() ? 1.f : 0.f;
  }
  const float alpha = mReflectionFadeTime * 2.f;
  return mReflectionFade == kRF_In ? 1.f - alpha : alpha;
}

const SLdrSamusFaceReflectionLooseData* CVisorEffectManagerMP1::GetFaceReflectionData() const {
  return mFaceReflectionData.get();
}

void CVisorEffectManagerMP1::AddEffectsToRenderer(const CStateManager& mgr, const CFrustumPlanes& frustum) const {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (const SBillboardEffectInfo& info : mBillboardEffects) {
    const CHUDBillboardEffectMP1* const effect =
        TCastToConstPtr< CHUDBillboardEffectMP1 >(logic.GetObjectById(info.mId));
    if (effect != nullptr &&
        (mManagedEffects[kME_Steam] != info.mId || mManagedEffects[kME_SteamShip] == skInvalidEffectId)) {
      effect->AddToRenderer(frustum, mgr);
    }
  }
}

void CVisorEffectManagerMP1::PreRenderEffects(CStateManager& mgr) const {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CGameRenderCommandState* const state = logic.GetRenderCommandState();
  const bool portals = logic.GetPortalFrustumManager()->PortalFrustumsValid();
  const CFrustumPlanes& frustum = logic.GetPortalFrustumManager()->GetCameraFrustum();
  if (portals) {
    for (const SBillboardEffectInfo& info : mBillboardEffects) {
      CHUDBillboardEffectMP1* const effect = TCastToPtr< CHUDBillboardEffectMP1 >(logic.ObjectById(info.mId));
      if (effect == nullptr ||
          (mManagedEffects[kME_Steam] == info.mId && mManagedEffects[kME_SteamShip] != skInvalidEffectId)) {
        continue;
      }
      if (effect->GetOwnerGOC()->mRenderActive) {
        effect->CalculateRenderBounds();
        effect->PreRender(mgr, state->GetFrustum(effect->GetGroupId()));
      } else if (effect->GetOwnerGOC()->mBoundsWithoutRender) {
        effect->CalculateRenderBounds();
      }
    }
  } else {
    for (const SBillboardEffectInfo& info : mBillboardEffects) {
      CHUDBillboardEffectMP1* const effect = TCastToPtr< CHUDBillboardEffectMP1 >(logic.ObjectById(info.mId));
      if (effect == nullptr ||
          (mManagedEffects[kME_Steam] == info.mId && mManagedEffects[kME_SteamShip] != skInvalidEffectId)) {
        continue;
      }
      if (effect->GetOwnerGOC()->mRenderActive) {
        effect->CalculateRenderBounds();
        effect->PreRender(mgr, frustum);
      } else if (effect->GetOwnerGOC()->mBoundsWithoutRender) {
        effect->CalculateRenderBounds();
      }
    }
  }
}

const rstl::vector< TUniqueId >& CVisorEffectManagerMP1::GetExplosionIds() const { return mExplosions; }
