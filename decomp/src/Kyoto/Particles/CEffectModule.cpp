#include "Kyoto/Particles/CManagedEmitterEffectModule.hpp"

#include "Collision/CAndCollisionFilter.hpp"
#include "Collision/CExcludeCollisionFilter.hpp"
#include "Collision/COrientationCollisionFilter.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Particles/CParticleDescription.hpp"
#include "Kyoto/Particles/CParticleElectric.hpp"
#include "Kyoto/Particles/CParticleResourceRef.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "Kyoto/Threads/CThread.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CMusicManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NGOCUtils.hpp"

CEffectModule::SEffectSet::SEffectSet() {}

CEffectModule::SEffectSet::~SEffectSet() { Clear(); }

void CEffectModule::SEffectSet::Clear() {
  for (rstl::ncrc_ptr< CParticleGen >& effect : mFading) {
    CParticleResourceRef::AddParticleEffectToGraveyard(effect.release());
  }
  mFading.clear();
  mEffects.clear();
  if (mActive) {
    CParticleResourceRef::AddParticleEffectToGraveyard(mActive.release());
    mActive.reset();
  }
}

void CEffectModule::SEffectSet::UpdateEffectPtrs() {
  mEffects.clear();
  mEffects.reserve(mFading.size() + 1);
  for (int i = 0; i < mFading.size(); ++i) {
    mEffects.push_back(mFading[i].get());
  }
  if (mActive) {
    mEffects.push_back(mActive.get());
  }
}

void CEffectModule::SEffectSet::SetActive(bool active) {
  for (int i = 0; i < mEffects.size(); ++i) {
    mEffects[i]->EnableSystem(active);
  }
}

void CEffectModule::SEffectSet::SetActiveEffect(const rstl::ncrc_ptr< CParticleGen >& effect) {
  mActive = effect;
  UpdateEffectPtrs();
}

void CEffectModule::SEffectSet::FadeActive() {
  CParticleGen* const active = mActive.get();
  if (active == nullptr) {
    return;
  }
  active->SetParticleEmission(false, CParticleGen::kR_Yes);
  mFading.reserve_back(1);
  mFading.push_back(mActive);
  mEffects.reserve_back(1);
  mEffects.push_back(active);
  mActive.reset();
}

void CEffectModule::SEffectSet::LimitFading(int max) {
  if (mFading.size() <= max) {
    return;
  }
  do {
    CParticleResourceRef::AddParticleEffectToGraveyard(mFading[0].release());
    mFading.erase(mFading.begin());
  } while (mFading.size() > max);
  UpdateEffectPtrs();
}

CAABoxOptional CEffectModule::SEffectSet::CalculateBounds() const {
  CAABoxOptional result;
  for (int i = 0; i < mEffects.size(); ++i) {
    if (const CAABox* const bounds = mEffects[i]->GetRenderBounds().get()) {
      result.Accumulate(*bounds);
    }
  }
  return result;
}

inline void CEffectModule::WaitForJobs() const {
  while (__atomic_load_n(&mJobs, __ATOMIC_ACQUIRE) != 0) {
    CThread::YieldCurrentThread();
  }
}

void CEffectModule::SetExternalVariable(const SParticleVarIntHandle& handle, int value) {
  ExternalVariables().mInts.Set(handle, value);
  for (CParticleGen* const effect : EffectSet().mEffects) {
    if (effect != nullptr) {
      effect->ParticleVariables().BindInt32(handle, value);
    }
  }
}

CEffectModule::SEffectSet& CEffectModule::EffectSet() {
  WaitForJobs();
  return mEffectSet;
}

void CEffectModule::SetExternalVariable(const SParticleVarRealHandle& handle, float value) {
  ExternalVariables().mReals.Set(handle, value);
  for (CParticleGen* const effect : EffectSet().mEffects) {
    if (effect != nullptr) {
      effect->ParticleVariables().BindReal32(handle, value);
    }
  }
}

void CEffectModule::SetExternalVariable(const SParticleVarVector3Handle& handle, const CVector3f& value) {
  ExternalVariables().mVectors.Set(handle, value);
  for (CParticleGen* const effect : EffectSet().mEffects) {
    if (effect != nullptr) {
      effect->ParticleVariables().BindVector3(handle, value);
    }
  }
}

void CEffectModule::SetExternalVariable(const SParticleVarColorHandle& handle, const CColor4f16& value) {
  ExternalVariables().mColors.Set(handle, value);
  for (CParticleGen* const effect : EffectSet().mEffects) {
    if (effect != nullptr) {
      effect->ParticleVariables().BindColor(handle, value);
    }
  }
}

SParticleVarIntHandle CEffectModule::GetExternalVariableIntHandle(const CGuid& id) const {
  const CParticleVariablesDescription* const variables = mDescription->mVariables.get();
  return variables != nullptr ? variables->GetInt32Handle(id)
                              : SParticleVarIntHandle(CParticleVariablesDescription::CreateInvalidHandleInternal());
}

SParticleVarRealHandle CEffectModule::GetExternalVariableRealHandle(const CGuid& id) const {
  const CParticleVariablesDescription* const variables = mDescription->mVariables.get();
  return variables != nullptr ? variables->GetReal32Handle(id)
                              : SParticleVarRealHandle(CParticleVariablesDescription::CreateInvalidHandleInternal());
}

SParticleVarVector3Handle CEffectModule::GetExternalVariableVector3Handle(const CGuid& id) const {
  const CParticleVariablesDescription* const variables = mDescription->mVariables.get();
  return variables != nullptr
             ? variables->GetVector3Handle(id)
             : SParticleVarVector3Handle(CParticleVariablesDescription::CreateInvalidHandleInternal());
}

SParticleVarColorHandle CEffectModule::GetExternalVariableColorHandle(const CGuid& id) const {
  const CParticleVariablesDescription* const variables = mDescription->mVariables.get();
  return variables != nullptr ? variables->GetColorHandle(id)
                              : SParticleVarColorHandle(CParticleVariablesDescription::CreateInvalidHandleInternal());
}

SParticleVarHandle CEffectModule::GetExternalVariableHandleByType(const CGuid& id, EParticleVariableType type) const {
  const CParticleVariablesDescription* const variables = mDescription->mVariables.get();
  return variables != nullptr ? variables->GetVarHandleByType(id, type)
                              : SParticleVarHandle(CParticleVariablesDescription::CreateInvalidHandleInternal());
}

EParticleVariableType CEffectModule::GetExternalVariableType(const CGuid& id) const {
  const CParticleVariablesDescription* const variables = mDescription->mVariables.get();
  return variables != nullptr ? variables->GetVariableType(id) : EParticleVariableType(-1);
}

rstl::optional_object< CToken > CEffectModule::GetEffectToken(const CObjectId& particle, const CObjectId& area) {
  if (particle == CObjectId::Invalid()) {
    return rstl::optional_object< CToken >();
  }
  return gpResourceStore->GetObj(CObjectTag(gpResourceFactory->GetTypeById(particle), particle, area, nullptr));
}

static void DeleteCollisionFilter(void* filter) { delete static_cast< ICollisionFilter* >(filter); }

// Only what faces up and isn't of kind 4.
static inline ICollisionFilter* NewCollisionFilter() {
  const rstl::rc_ptr< ICollisionFilter > orientation(rstl::make_rc_ptr< COrientationCollisionFilter >(1));
  const rstl::rc_ptr< ICollisionFilter > exclude(rstl::make_rc_ptr< CExcludeCollisionFilter >(CCollisionFilterList(4)));
  return NEW CAndCollisionFilter(orientation, exclude);
}

bool CEffectModule::GetSurfaceInfoCallback(const void* mgr, const CVector3f& position, CVector3f& point,
                                           CVector3f& normal, bool always) {
  if (mgr == nullptr) {
    return false;
  }
  const CStateManager& stateManager = *static_cast< const CStateManager* >(mgr);
  if (!stateManager.GetUpdateFlags().Has(CStateManager::kUF_Unknown0) && !always) {
    return true;
  }
  const CFixedLengthRay ray(position, static_cast< const CUnitVector3f& >(CVector3f::skDownVector), 10.f);
  NPhysicsCollision::SRayResult result;
  if (CParticleResourceRef::GetRayCastEvalCollisionFilter() == nullptr) {
    CParticleResourceRef::SetRayCastEvalCollisionFilter(NewCollisionFilter(), &DeleteCollisionFilter);
  }
  const ICollisionFilter& filter =
      *static_cast< const ICollisionFilter* >(CParticleResourceRef::GetRayCastEvalCollisionFilter());
  if (NPhysicsCollision::RayIntersection(*stateManager.PhysicsWorld(), ray, filter, result) !=
      NCollisionRayCast::kRR_Hit) {
    return false;
  }
  point = ray.GetStart() + result.mDistance * ray.GetDirection();
  normal = result.mNormal;
  return true;
}

bool CEffectModule::GetMIDIBeatInfoCallback(const void* mgr, signed char rhythm, float& time, bool& before) {
  if (mgr == nullptr) {
    return false;
  }
  CMusicManager* const music = static_cast< const CStateManager* >(mgr)->MusicManager();
  const float next = music->TimeUntilNextBeat(0.f, ESequenceRhythm(rhythm));
  const float last = music->TimeSinceLastBeat(0.f, ESequenceRhythm(rhythm));
  const bool isBefore = next < last;
  time = isBefore ? next : last;
  before = isBefore;
  return true;
}

int CEffectModule::GetStateManagerIdCallback(const void* mgr) {
  return mgr != nullptr ? static_cast< const CStateManager* >(mgr)->GetType() : 1;
}

CEffectModule::CEffectModule(const TLockedToken< CParticleDescription >& desc,
                             const NScriptEffect::STransformEffectInfo& info,
                             const IParticleRenderNodeBuilder* builder)
: mJobs(0)
, mLightingProxy(CEvalProxyRef::kT_Lighting)
, mLighting(CModelLightingData::Default())
, mFramesUntilSleep(0)
, mActive(false)
, mFinished(false)
, mAsleep(false)
, mInFrustum(false)
, mCanSleep(true)
, x62_5_(true)
, mTransformSet(false)
, x62_7_(true)
, mTransformInfo(info)
, mCoords(CCoords::sIdentity)
, mRenderTargetScene(NRenderGOC::ERenderTargetScene(0))
, mScale(CVector3f::skOneVector)
, mGeneratorRateScalar(1.f)
, mUpdateTimeOffset(0.f)
, mColor(CColor4f16::White())
, mDescription(desc)
, mOcclusionId(uint(-1))
, mNodeBuilder(builder) {}

bool CEffectModule::SetLightingProxy(const CEvalProxyRef& proxy) {
  if (proxy.GetType() != CEvalProxyRef::kT_Lighting) {
    return false;
  }
  mLightingProxy = proxy;
  return true;
}

bool CManagedEmitterEffectModule::Update(float dt, const CEntityGOC& entity, const CStateManager& mgr) {
  if (IsFinished()) {
    return false;
  }
  SetupTransforms(entity);
  UpdateEffects(mgr, dt);
  return true;
}

inline void CEffectModule::QueueUpdate(CParticleGen& gen, float dt, NParticle::TUpdateFlags flags) {
  __atomic_fetch_add(&mJobs, 1, __ATOMIC_ACQ_REL);
  CParticleResourceRef::QueueParticleUpdateJobData(
      &gen, dt, flags,
      TFunctorR< void, const CParticleGenUpdateJobData& >(this, &CEffectModule::OnParticleGenUpdateJobComplete));
}

bool CEffectModule::UpdateEffects(const CStateManager& mgr, float dt) {
  if (mFinished) {
    return false;
  }
  const NParticle::TUpdateFlags flags = NEffectUtils::get_update_flags(mgr);
  SEffectSet& effects = EffectSet();
  int i = 0;
  while (i < effects.mFading.size()) {
    if (effects.mFading[i]->mDeletable) {
      CParticleResourceRef::AddParticleEffectToGraveyard(effects.mFading[i].release());
      effects.mFading.erase(effects.mFading.begin() + i);
    } else {
      QueueUpdate(*effects.mFading[i], dt, flags);
      ++i;
    }
  }
  if (CParticleGen* const active = effects.mActive.get()) {
    if (active->mDeletable) {
      CParticleResourceRef::AddParticleEffectToGraveyard(effects.mActive.release());
      effects.mActive.reset();
      ResetSleepData();
    } else {
      const CParticleDescription& desc = **active->GetDescription();
      if (desc.x6b_5_ && mCanSleep) {
        if (mCoords.mTranslation != mStartTranslation &&
            (mCoords.mTranslation - mStartTranslation).MagSquared() > 0.1f) {
          // It moves: from now on it always runs.
          mCanSleep = false;
          mInFrustum = false;
          mFramesUntilSleep = 0;
          if (mAsleep) {
            UpdateSleepData(NOcclusion::EVisibleState(CGameOcclusionManager::kVS_Visible));
          }
        }
        if (mCanSleep) {
          const uint id = mOcclusionId;
          const CAABox bounds = active->GetTransformedSleepBounds();
          CGameOcclusionManager::EVisibleState state;
          if (!mInFrustum) {
            mInFrustum = mgr.DisplayManager()->GetCameraFrustumForVisibility(mgr)->BoxInFrustumPlanes(bounds);
            state = mInFrustum ? CGameOcclusionManager::kVS_InFrustum : CGameOcclusionManager::kVS_Outside;
          } else {
            state = desc.x6b_6_ ? NEntityUtils::GetVisibleState(mgr, bounds, id)
                                : NEntityUtils::GetVisibleState(mgr, bounds);
            mInFrustum = mgr.DisplayManager()->GetCameraFrustumForVisibility(mgr)->BoxInFrustumPlanes(bounds);
          }
          UpdateSleepData(NOcclusion::EVisibleState(state));
        }
      }
      if (!mAsleep) {
        if (desc.mType == NParticle::kPT_Electric) {
          CParticleElectric& electric = static_cast< CParticleElectric& >(*active);
          if (mStart.valid()) {
            electric.SetStartLocation(*mStart);
          }
          if (mEnd.valid()) {
            electric.SetEndLocation(*mEnd);
          }
        }
        QueueUpdate(*active, dt, flags);
      }
    }
  }
  effects.UpdateEffectPtrs();
  if (effects.mEffects.empty()) {
    mFinished = true;
  }
  return true;
}

bool CManagedEmitterEffectModule::Update(float dt, const CTransform4f& xf, const CStateManager& mgr) {
  if (IsFinished()) {
    return false;
  }
  SetupTransforms(xf);
  UpdateEffects(mgr, dt);
  return true;
}

void CEffectModule::OnParticleGenUpdateJobComplete(const CParticleGenUpdateJobData& data) {
  __atomic_fetch_sub(&mJobs, 1, __ATOMIC_ACQ_REL);
}

void CEffectModule::ResetSleepData() {
  mFramesUntilSleep = 0;
  mAsleep = false;
  mInFrustum = false;
}

void CEffectModule::UpdateSleepData(NOcclusion::EVisibleState state) {
  const bool wasAsleep = mAsleep;
  if (state == NOcclusion::EVisibleState(CGameOcclusionManager::kVS_Hidden) ||
      state == NOcclusion::EVisibleState(CGameOcclusionManager::kVS_Outside)) {
    if (!wasAsleep) {
      if (mFramesUntilSleep == 0) {
        mFramesUntilSleep = 7;
      } else if (--mFramesUntilSleep == 0) {
        mAsleep = true;
      }
    }
  } else {
    mFramesUntilSleep = 0;
    mAsleep = false;
  }
  if (mAsleep != wasAsleep) {
    if (CParticleGen* const active = EffectSet().mActive.get()) {
      active->EnableSystem(!mAsleep);
    }
  }
}

bool CEffectModule::Destroy() {
  EffectSet().Clear();
  mActive = false;
  mFinished = true;
  ResetSleepData();
  return true;
}

void CEffectModule::DeleteParticles() {
  const SEffectSet& effects = EffectSet();
  for (int i = 0; i < effects.mEffects.size(); ++i) {
    effects.mEffects[i]->DestroyParticles(CParticleGen::kR_Yes);
  }
}

rstl::ncrc_ptr< CParticleGen >
CEffectModule::CreateEffect(CStateManager& mgr, const CEntityGOC& entity,
                            const rstl::intrusive_ptr< CParticleExternalData >& data) {
  CParticleSystemParms parms(CParticleSystemParms::kSI_Default);
  SetupParticleParams(parms, data);
  CGameArea& area = *entity.GetArea();
  parms.mAreaAssetId = area.GetAssetId();
  parms.mOwnerId = entity.GetUniqueId().GetRaw();
  if (mgr.GetScriptMsgsAllowed()) {
    parms.mSeed = area.Random().GetSeed();
    area.Random().Next();
  }
  CParticleGen* const gen = CParticleGen::ConstructNewParticleSystem(
      NGOCUtils::get_render_scene(mgr, entity, mRenderTargetScene), mDescription, parms);
  if (gen == nullptr) {
    return rstl::ncrc_ptr< CParticleGen >();
  }
  gen->mUpdateTimeOffset = mUpdateTimeOffset + gen->GetDescription()->mUpdateTimeOffset;
  gen->SetGeneratorRateScalar(mGeneratorRateScalar);
  return rstl::ncrc_ptr< CParticleGen >(gen);
}

void CEffectModule::SetupParticleParams(CParticleSystemParms& parms,
                                        const rstl::intrusive_ptr< CParticleExternalData >& data) {
  parms.mCoords = mCoords;
  parms.mEmit = mActive;
  parms.mColor = mColor;
  parms.mExternalData = data;
  parms.mLighting = mLighting;
  if (mNodeBuilder != nullptr) {
    parms.mNodeBuilder = mNodeBuilder;
  }
}

void CEffectModule::WaitUntilEffectUpdateComplete() const { WaitForJobs(); }

const CEffectModule::SEffectSet& CEffectModule::GetEffectSet() const {
  WaitForJobs();
  return mEffectSet;
}

bool CEffectModule::HasActiveEffect() const { return GetEffectSet().mActive.get() != nullptr; }

void CEffectModule::SetLightingInfo(const CModelLightingData& lighting) { mLighting = lighting; }

void CEffectModule::SetupNewTransforms(const CTransform4f& xf) {
  x62_5_ = false;
  mTransformSet = false;
  SetupTransforms(xf);
  mStartTranslation = mCoords.mTranslation;
}

bool CEffectModule::SetupTransforms(const CEntityGOC& entity) {
  return SetupTransforms(entity.Placement().mTransform);
}

bool CEffectModule::SetupTransforms(const CTransform4f& xf) {
  if (mTransformInfo.x4_0_ && mTransformSet) {
    return true;
  }
  mTransformSet = true;
  if (mTransformInfo.mTransformType == 0) {
    return true;
  }
  if (mTransformInfo.mTransformType == 1) {
    mCoords.mTranslation = xf.GetTranslation();
    mCoords.mRotation = CQuaternion::FromMatrix(xf);
    mCoords.mScale = mScale;
  } else if (mTransformInfo.mTransformType == 2) {
    mCoords.mTranslation = xf.GetTranslation();
    mCoords.mRotation = CQuaternion::sNoRotation;
    mCoords.mScale = mScale;
  }
  const SEffectSet& effects = EffectSet();
  for (int i = 0; i < effects.mEffects.size(); ++i) {
    effects.mEffects[i]->SetExternalCoords(mCoords);
  }
  x62_7_ = true;
  return true;
}

void CEffectModule::SetGeneratorRateScalar(float scale) {
  mGeneratorRateScalar = scale;
  const SEffectSet& effects = EffectSet();
  for (int i = 0; i < effects.mEffects.size(); ++i) {
    effects.mEffects[i]->SetGeneratorRateScalar(mGeneratorRateScalar);
  }
}

bool CEffectModule::SetupForStart(NScriptEffect::EStartBehavior behavior, int maxFading) {
  SEffectSet& effects = EffectSet();
  mActive = true;
  mFinished = false;
  if (behavior != NScriptEffect::kSB_Unknown2) {
    CParticleGen* const active = effects.mActive.get();
    if (active == nullptr) {
      return true;
    }
    if (behavior == NScriptEffect::kSB_Restart) {
      effects.FadeActive();
      effects.LimitFading(maxFading - 1);
      ResetSleepData();
      return true;
    }
    if (behavior == NScriptEffect::kSB_Continue) {
      active->SetParticleEmission(true, CParticleGen::kR_Yes);
      return false;
    }
  }
  effects.Clear();
  ResetSleepData();
  return true;
}

bool CEffectModule::Start(const CEntityGOC& entity, CStateManager& mgr, NScriptEffect::EStartBehavior behavior,
                          const rstl::intrusive_ptr< CParticleExternalData >& data, int maxFading) {
  if (!SetupForStart(behavior, maxFading)) {
    return true;
  }
  SetupNewTransforms(entity.Placement().mTransform);
  const rstl::ncrc_ptr< CParticleGen > effect = CreateEffect(mgr, entity, data);
  if (!effect) {
    return false;
  }
  EffectSet().SetActiveEffect(effect);
  if (const SExternalVariables* const values = mExternalVariables.get()) {
    CParticleVariables& variables = effect->ParticleVariables();
    for (int i = 0; i < values->mInts.mHandles.size(); ++i) {
      variables.BindInt32(values->mInts.mHandles[i], values->mInts.mValues[i]);
    }
    for (int i = 0; i < values->mReals.mHandles.size(); ++i) {
      variables.BindReal32(values->mReals.mHandles[i], values->mReals.mValues[i]);
    }
    for (int i = 0; i < values->mColors.mHandles.size(); ++i) {
      variables.BindColor(values->mColors.mHandles[i], values->mColors.mValues[i]);
    }
    for (int i = 0; i < values->mVectors.mHandles.size(); ++i) {
      variables.BindVector3(values->mVectors.mHandles[i], values->mVectors.mValues[i]);
    }
  }
  ResetSleepData();
  return true;
}

bool CEffectModule::Stop(NScriptEffect::EStopBehavior behavior) {
  SEffectSet& effects = EffectSet();
  mActive = false;
  if (behavior != NScriptEffect::kSB_Remove) {
    CParticleGen* const active = effects.mActive.get();
    if (active == nullptr) {
      return true;
    }
    if (behavior == NScriptEffect::kSB_Reset) {
      effects.FadeActive();
      ResetSleepData();
      return true;
    }
    if (behavior == NScriptEffect::kSB_LetFinish) {
      active->SetParticleEmission(false, CParticleGen::kR_Yes);
      return true;
    }
  }
  effects.Clear();
  ResetSleepData();
  return true;
}

void CEffectModule::OnActivationStateChange(bool active) {
  EffectSet().SetActive(active);
  if (active) {
    ResetSleepData();
  }
}

CManagedEmitterEffectModule* CManagedEmitterEffectModule::Create(const CObjectId& particle, const CObjectId& area,
                                                                 const NScriptEffect::STransformEffectInfo& info,
                                                                 const IParticleRenderNodeBuilder* builder) {
  rstl::optional_object< CToken > token = GetEffectToken(particle, area);
  if (!token.valid()) {
    return nullptr;
  }
  (*token).Lock();
  return new CManagedEmitterEffectModule(*token, info, builder);
}

CManagedEmitterEffectModule::CManagedEmitterEffectModule(const CToken& desc,
                                                         const NScriptEffect::STransformEffectInfo& info,
                                                         const IParticleRenderNodeBuilder* builder)
: CEffectModule(TLockedToken< CParticleDescription >(desc), info, builder) {}

bool CEffectModule::Deactivate() { return true; }

CEffectModule::~CEffectModule() {}
