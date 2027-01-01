#include "MetroidPrime/ScriptObjects/CScriptEffectMP1.hpp"

#include "Kyoto/Alloc/TAllocatorLock.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Math/CColor4i.hpp"
#include "Kyoto/Math/CCoords.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "Kyoto/Particles/CElectricDescription.hpp"
#include "Kyoto/Particles/CParticleElectric.hpp"
#include "Kyoto/Particles/CParticleElectric2.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "Kyoto/Particles/CParticleResourceRef.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Threads/CThread.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CGameArchitectureSupport.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "MetroidPrime/Components/CEffectMP1GOC.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEffectMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptTriggerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/vector.hpp"

void* CScriptEffectMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptEffectMP1) {
    return const_cast< CScriptEffectMP1* >(this);
  }
  return CActorMP1::TypesMatch(type);
}

CScriptEffectMP1::CScriptEffectMP1(
    CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf, const CVector3f& scale,
    const CObjectId& particle, const CObjectId& electric, bool hotInThermal,
    bool noTimerUnlessAreaOccluded, bool rebuildSystemsOnActivate,
    bool destroyParticlesOnDeactivate, bool active, bool useRateInverseCamDist,
    float rateInverseCamDist, float rateInverseCamDistRate, float duration,
    float durationResetWhileVisible, bool useRateCamDistRange, float rateCamDistRangeMin,
    float rateCamDistRangeMax, float rateCamDistRangeFarRate, bool combatVisorVisible,
    bool thermalVisorVisible, bool xrayVisorVisible, const CLightParametersMP1& lighting,
    bool dieWhenSystemsDone, float sortBias, bool useSleepDistance, float sleepDistance,
    float xrayAlpha, float thermalHeat, bool updateWhenOccluded, bool activateOnlyWhenDone)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(kMT_NoStepLogic),
            CActorParametersMP1().HotInThermal(hotInThermal).ThermalHeat(thermalHeat),
            kInvalidUniqueId)
, mElectricToken(static_cast< CParticleDescription* >(nullptr))
, mParticleToken(static_cast< CGenDescription* >(nullptr))
, mDone(false)
, mJobsMutex(CMutex::kR_Yes)
, mParticleData(mgr)
, mParticleId(particle)
, mEnable(active)
, mNoTimerUnlessAreaOccluded(noTimerUnlessAreaOccluded)
, mUpdateWhenOccluded(updateWhenOccluded)
, mRebuildSystemsOnActivate(rebuildSystemsOnActivate)
, mDestroyParticlesOnDeactivate(destroyParticlesOnDeactivate)
, mDestroyParticles(false)
, mUseRateInverseCamDist(useRateInverseCamDist)
, mCombatVisorVisible(combatVisorVisible)
, mThermalVisorVisible(thermalVisorVisible)
, mXrayVisorVisible(xrayVisorVisible)
, mAllVisorsVisible(combatVisorVisible && thermalVisorVisible && xrayVisorVisible)
, mUseRateCamDistRange(useRateCamDistRange)
, mDieWhenSystemsDone(dieWhenSystemsDone)
, mCanRender(false)
, mReferencesLight(false)
, mUpdated(false)
, mIsElectric2(false)
, mUseSleepDistance(useSleepDistance)
, mActivateOnlyWhenDone(activateOnlyWhenDone)
, mSleepDistance(sleepDistance)
, mRateInverseCamDist(rateInverseCamDist)
, mRateInverseCamDistSq(rateInverseCamDist * rateInverseCamDist)
, mRateInverseCamDistRate(rateInverseCamDistRate)
, mRateCamDistRangeMin(rateCamDistRangeMin)
, mRateCamDistRangeMax(rateCamDistRangeMax)
, mRateCamDistRangeFarRate(rateCamDistRangeFarRate)
, mRemainingTime(duration)
, mDuration(duration)
, mDurationResetWhileVisible(durationResetWhileVisible)
, mTriggerId(kInvalidUniqueId)
, mDestroyDelayTimer(0.f)
, mXrayAlpha(xrayAlpha)
, mActivateFrame(-1) {
  SetSortBias(sortBias);
  mParticleData.SetupProxy(mgr, *GetOwnerGOC());
  const CEntityGOC* entity = GetOwnerGOC()->EntityGOC();

  if (particle != CObjectId::Invalid()) {
    mParticleToken =
        gpResourceStore->GetObj(CObjectTag('GENP', particle, entity->GetAreaAssetId(), nullptr));
    if (mParticleToken->ReferencesLight()) {
      mReferencesLight = true;
    }
    mParticle.reset(static_cast< CElementGen* >(NParticleUtilsMP1::elementgen_build(
        GetOwnerGOC()->EntityGOC()->GetArea()->GetSceneProxy(), mParticleToken,
        NParticleUtilsMP1::build_params(mgr, *entity->GetArea(), &info, mParticleData.mData))));
    NParticleUtilsMP1::elementgen_set_orientation(*mParticle, xf.GetRotation());
    NParticleUtilsMP1::elementgen_set_global_translation(*mParticle, xf.GetTranslation());
    NParticleUtilsMP1::elementgen_set_global_scale(*mParticle, scale);
    mParticle->SetParticleEmission(active, CParticleGen::kR_Yes);
    mParticle->SetModulationColor(CColor4i::FromColor4f(lighting.GetColor()), true);
    if (mUseSleepDistance) {
      mParticle->SetSleepDistance(mSleepDistance);
    }
    InitializeExternalVariables(mParticle->mParticleVariables);
  }

  if (electric != CObjectId::Invalid()) {
    switch (gpResourceFactory->GetTypeById(electric)) {
    case 'ELSM': {
      TLockedToken< CElectricDescription > token = gpResourceStore->GetObj(CObjectTag(
          CParticleElectric::StaticResType(), electric, entity->GetAreaAssetId(), nullptr));
      if (token->ReferencesLight()) {
        mReferencesLight = true;
      }
      CGameArea* area = entity->GetArea();
      rstl::single_ptr< CParticleElectric > gen(
          static_cast< CParticleElectric* >(NParticleUtilsMP1::electric_build(
              area->GetSceneProxy(), token,
              NParticleUtilsMP1::build_params(mgr, *area, &info, mParticleData.mData))));
      gen->SetOrientation(xf.GetRotation());
      gen->SetGlobalTranslation(xf.GetTranslation());
      gen->SetGlobalScale(scale);
      gen->SetParticleEmission(active, CParticleGen::kR_Yes);
      gen->SetModulationColor(CColor4i::FromColor4f(lighting.GetColor()), true);
      if (mUseSleepDistance) {
        gen->SetSleepDistance(mSleepDistance);
      }
      InitializeExternalVariables(gen->mParticleVariables);
      SetParticleElectric(rstl::move(gen));
      mElectricToken = TLockedToken< CParticleDescription >(token);
      break;
    }
    case 'ELC2': {
      TLockedToken< CParticleElectric2Description > token = gpResourceStore->GetObj(CObjectTag(
          CParticleElectric2::StaticResType(), electric, entity->GetAreaAssetId(), nullptr));
      if (token->ReferencesLight()) {
        mReferencesLight = true;
      }
      CGameArea* area = entity->GetArea();
      rstl::single_ptr< CParticleElectric2 > gen(
          static_cast< CParticleElectric2* >(NParticleUtilsMP1::electric2_build(
              area->GetSceneProxy(), token,
              NParticleUtilsMP1::build_params(mgr, *area, &info, mParticleData.mData), false)));
      gen->SetExternalRotation(CQuaternion::FromMatrix(xf.GetRotation()));
      gen->SetExternalTranslation(xf.GetTranslation());
      gen->SetExternalScale(scale);
      gen->SetParticleEmission(active, CParticleGen::kR_Yes);
      gen->SetModulationColor(CColor4i::FromColor4f(lighting.GetColor()), true);
      if (mUseSleepDistance) {
        gen->SetSleepDistance(mSleepDistance);
      }
      InitializeExternalVariables(gen->mParticleVariables);
      SetParticleElectric(rstl::move(gen));
      mElectricToken = TLockedToken< CParticleDescription >(token);
      break;
    }
    }
  }
  SetRenderActive(true);
}

void CScriptEffectMP1::InitializeExternalVariables(CParticleVariables& variables) {
  const CEffectMP1GOC* owner = CEffectMP1GOC::CastToConstPtr(*GetOwnerGOC());
  if (owner == nullptr) {
    return;
  }
  const CParticleVariablesDescription* description = variables.GetDescription();
  if (description == nullptr) {
    return;
  }
  for (const SLdrEffectExternalVariableDefaultInfo& value :
       static_cast< const SLdrEffectMP1& >(owner->GetProperties()).x88_) {
    const CGuid& id = value.mEffectExternalVariableInfo.x0_;
    switch (description->GetVariableType(id)) {
    case kPVT_Real32:
      variables.BindReal32(description->GetReal32Handle(id), value.x2c_);
      break;
    case kPVT_Int32:
      variables.BindInt32(description->GetInt32Handle(id), value.x30_);
      break;
    case kPVT_Color:
      variables.BindColor(description->GetColorHandle(id), CColor4f16::FromColor4f(value.x10_));
      break;
    case kPVT_Vector3:
      variables.BindVector3(description->GetVector3Handle(id), value.x20_);
      break;
    default:
      break;
    }
  }
}

void CScriptEffectMP1::SetParticleElectric(rstl::single_ptr< CParticleElectric2 >&& electric) {
  mElectric.reset(electric.release());
  mIsElectric2 = true;
}

void CScriptEffectMP1::SetParticleElectric(rstl::single_ptr< CParticleElectric >&& electric) {
  mElectric.reset(electric.release());
  mIsElectric2 = false;
}

CScriptEffectMP1::~CScriptEffectMP1() {
  while (mJobs.size() != 0) {
    CThread::YieldCurrentThread();
  }
}

bool CScriptEffectMP1::EnabledInCurrentVisor(const CStateManager& mgr) const {
  if (mAllVisorsVisible) {
    return true;
  }
  switch (GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr)) {
  case CPlayerStateMP1::kPV_Combat:
  case CPlayerStateMP1::kPV_Scan:
    return mCombatVisorVisible;
  case CPlayerStateMP1::kPV_XRay:
    return mXrayVisorVisible;
  case CPlayerStateMP1::kPV_Thermal:
    return mThermalVisorVisible;
  default:
    return true;
  }
}

inline CParticleGen* CScriptEffectMP1::AnyParticleGen() const {
  if (mParticle) {
    return mParticle.get();
  }
  return mElectric.get();
}

CParticleVariables* CScriptEffectMP1::ParticleVariables() {
  if (mParticle) {
    return &mParticle->mParticleVariables;
  }
  if (mElectric) {
    return &mElectric->mParticleVariables;
  }
  return nullptr;
}

const CParticleVariables* CScriptEffectMP1::GetParticleVariables() const {
  if (mParticle) {
    return &mParticle->mParticleVariables;
  }
  if (mElectric) {
    return &mElectric->mParticleVariables;
  }
  return nullptr;
}

const CParticleGen* CScriptEffectMP1::GetAsParticleElectricCommon() const {
  return mElectric.get();
}

const CParticleVariablesDescription* CScriptEffectMP1::GetParticleVariableDescription() const {
  const CParticleVariables* variables = GetParticleVariables();
  return variables != nullptr ? variables->GetDescription() : nullptr;
}

void CScriptEffectMP1::OnParticleGenUpdateJobComplete(const CParticleGenUpdateJobData& data) {
  const rstl::optional_object< SParticleUpdateJobInfo > info =
      FindAndDecrementParticleJobInfo(data.GetGen());
  // Without a job, the game compares with whatever is there.
  const CParticleGen* const gen = info.valid() ? info->mGen.get() : nullptr;
  if (mParticle.get() == gen || mElectric.get() == gen) {
    if (!HasParticleJobInfoForParticleGen(mParticle.get()) &&
        !HasParticleJobInfoForParticleGen(mElectric.get()) && mDieWhenSystemsDone &&
        IsSystemDeletable()) {
      mDone = true;
    }
  }
}

rstl::optional_object< CScriptEffectMP1::SParticleUpdateJobInfo >
CScriptEffectMP1::FindAndDecrementParticleJobInfo(const CParticleGen* gen) {
  TScopedMutexLock< CMutex > lock(mJobsMutex);
  for (SParticleUpdateJobInfo* it = mJobs.data(); it < mJobs.data() + mJobs.size(); ++it) {
    if (it->mGen.get() == gen) {
      --it->mCount;
      const rstl::optional_object< SParticleUpdateJobInfo > result(*it);
      if (it->mCount == 0) {
        mJobs.erase(TJobs::iterator(it), TJobs::iterator(it + 1));
      }
      return result;
    }
  }
  return rstl::optional_object< SParticleUpdateJobInfo >();
}

bool CScriptEffectMP1::HasParticleJobInfoForParticleGen(const CParticleGen* gen) {
  TScopedMutexLock< CMutex > lock(mJobsMutex);
  for (SParticleUpdateJobInfo* it = mJobs.data(); it < mJobs.data() + mJobs.size(); ++it) {
    if (it->mGen.get() == gen) {
      return true;
    }
  }
  return false;
}

bool CScriptEffectMP1::IsSystemDeletable() const {
  return (!mParticle || mParticle->IsSystemDeletable()) &&
         (!mElectric || mElectric->IsSystemDeletable());
}

void CScriptEffectMP1::AddOrIncrementParticleUpdateJobInfo(
    const rstl::ncrc_ptr< CParticleGen >& gen, EParticleGenType type) {
  TScopedMutexLock< CMutex > lock(mJobsMutex);
  for (auto it = mJobs.begin(); it != mJobs.end(); ++it) {
    if (it->mGen.get() == gen.get()) {
      ++it->mCount;
      return;
    }
  }
  if (mJobs.size() + 1 > mJobs.capacity()) {
    mJobs.reserve_by_double_for_push_back_if_overflowed();
  }
  mJobs.push_back(SParticleUpdateJobInfo(gen, type));
}

CParticleGen* CScriptEffectMP1::AsParticleElectricCommon() { return mElectric.get(); }

CParticleElectric* CScriptEffectMP1::AsParticleElectric1() {
  return mIsElectric2 ? nullptr : static_cast< CParticleElectric* >(mElectric.get());
}

const CParticleElectric* CScriptEffectMP1::GetAsParticleElectric1() const {
  return mIsElectric2 ? nullptr : static_cast< const CParticleElectric* >(mElectric.get());
}

CParticleElectric2* CScriptEffectMP1::AsParticleElectric2() {
  return mIsElectric2 ? static_cast< CParticleElectric2* >(mElectric.get()) : nullptr;
}

const CParticleElectric2* CScriptEffectMP1::GetAsParticleElectric2() const {
  return mIsElectric2 ? static_cast< const CParticleElectric2* >(mElectric.get()) : nullptr;
}

EParticleVariableType CScriptEffectMP1::GetExternalVariableType(const CGuid& id) const {
  const CParticleVariablesDescription* description = GetParticleVariableDescription();
  return description != nullptr ? description->GetVariableType(id) : EParticleVariableType(-1);
}

SParticleVarHandle
CScriptEffectMP1::GetExternalVariableHandleByType(const CGuid& id,
                                                  EParticleVariableType type) const {
  const CParticleVariablesDescription* description = GetParticleVariableDescription();
  return description != nullptr
             ? description->GetVarHandleByType(id, type)
             : SParticleVarHandle(CParticleVariablesDescription::CreateInvalidHandleInternal());
}

void CScriptEffectMP1::SetExternalVariable(const SParticleVarIntHandle& handle, int value) {
  if (CParticleVariables* variables = ParticleVariables()) {
    variables->BindInt32(handle, value);
  }
}

void CScriptEffectMP1::SetExternalVariable(const SParticleVarRealHandle& handle, float value) {
  if (CParticleVariables* variables = ParticleVariables()) {
    variables->BindReal32(handle, value);
  }
}

void CScriptEffectMP1::SetExternalVariable(const SParticleVarVector3Handle& handle,
                                           const CVector3f& value) {
  if (CParticleVariables* variables = ParticleVariables()) {
    variables->BindVector3(handle, value);
  }
}

void CScriptEffectMP1::SetExternalVariable(const SParticleVarColorHandle& handle,
                                           const CColor4f16& value) {
  if (CParticleVariables* variables = ParticleVariables()) {
    variables->BindColor(handle, value);
  }
}

CParticleGen* CScriptEffectMP1::GetParticleGenPtr() const { return AnyParticleGen(); }

SParticleVarRealHandle
CScriptEffectMP1::GetReal32ExternalVariableHandle(const CGuid& id) const {
  const CParticleVariablesDescription* description = GetParticleVariableDescription();
  return description != nullptr
             ? description->GetReal32Handle(id)
             : SParticleVarRealHandle(CParticleVariablesDescription::CreateInvalidHandleInternal());
}

void CScriptEffectMP1::Think(float dt, CStateManager& mgr) {
  if (mDone) {
    GameLogicMP1(mgr).DeleteObjectRequest(*this);
    return;
  }

  if (GetTransformDirty()) {
    const CTransform4f rotation = GetTransform().GetRotation().AsOrthonormalized();
    if (mParticle) {
      NParticleUtilsMP1::elementgen_set_orientation(*mParticle, rotation);
      NParticleUtilsMP1::elementgen_set_global_translation(*mParticle, GetTranslation());
    }
    if (mIsElectric2) {
      if (CParticleElectric2* electric = AsParticleElectric2()) {
        electric->SetExternalRotation(CQuaternion::FromMatrix(rotation));
        electric->SetExternalTranslation(GetTranslation());
      }
    } else if (CParticleElectric* electric = AsParticleElectric1()) {
      electric->SetOrientation(rotation);
      electric->SetGlobalTranslation(GetTranslation());
    }
  }

  if (!mNoTimerUnlessAreaOccluded) {
    if (mRemainingTime <= 0.f) {
      return;
    }
  } else if (!mUpdateWhenOccluded) {
    const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(GetAreaId());
    if (area) {
      const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = area->GameLogicMP1();
      if (logic->GetOcclusionState() == NGameAreaMP1::kOS_Occluded && mRemainingTime <= 0.f) {
        return;
      }
    }
  }

  mRemainingTime -= dt;
  if (mEnable) {
    if (mDieWhenSystemsDone) {
      mDestroyDelayTimer += dt;
      if (mDestroyDelayTimer > 30.f) {
        GameLogicMP1(mgr).DeleteObjectRequest(*this);
        return;
      }
    }
    DoUpdate(mgr, dt);
  }
}

void CScriptEffectMP1::DoUpdate(CStateManager& mgr, float dt) {
  mUpdated = true;
  const NParticle::TUpdateFlags flags = NEffectUtils::get_update_flags(mgr);
  if (mParticle) {
    if (GetActive()) {
      mParticle->ResumeEffect();
    } else {
      mParticle->ShutdownEffect();
    }
    if (mDestroyParticles) {
      mParticle->DestroyParticles(CParticleGen::kR_Yes);
    }
    SetElementGenColor(mgr);
    if (mgr.GetFrameCount() != mActivateFrame) {
      AddOrIncrementParticleUpdateJobInfo(mParticle, kPGT_Element);
      CParticleResourceRef::QueueParticleUpdateJobData(
          mParticle.get(), double(dt), flags,
          TFunctorR< void, const CParticleGenUpdateJobData& >(
              this, &CScriptEffectMP1::OnParticleGenUpdateJobComplete));
    }
  }
  if (CParticleGen* electric = mElectric.get()) {
    if (GetActive()) {
      electric->ResumeEffect();
    } else {
      electric->ShutdownEffect();
    }
    if (mDestroyParticles) {
      electric->DestroyParticles(CParticleGen::kR_Yes);
    }
    AddOrIncrementParticleUpdateJobInfo(mElectric, kPGT_Electric);
    CParticleResourceRef::QueueParticleUpdateJobData(
        mElectric.get(), double(dt), flags,
        TFunctorR< void, const CParticleGenUpdateJobData& >(
            this, &CScriptEffectMP1::OnParticleGenUpdateJobComplete));
  }
  mDestroyParticles = false;
}

void CScriptEffectMP1::SetElementGenColor(CStateManager& mgr) {
  const float alpha =
      GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_XRay
          ? mXrayAlpha
          : 1.f;
  CColor4f color(1.f, 1.f, 1.f, 1.f);
  if (GetModelFlags().GetTrans() != 0) {
    color = GetModelFlags().GetColor();
  }
  color.SetAlpha(color.GetAlpha() * alpha);
  mParticle->SetModulationColor(CColor4i::FromColor4f(color), true);
}

void CScriptEffectMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                       CStateManager& mgr) {
  const bool wasActive = GetActive();
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  switch (msg) {
  case kSM_Activate:
    if (mActivateOnlyWhenDone &&
        (GetActive() || !mParticle || mParticle->HasAnyParticlesRecursive())) {
      break;
    }
    if (mRebuildSystemsOnActivate && mUpdated) {
      const CEntityGOC* entity = GetOwnerGOC()->EntityGOC();
      if (mParticle) {
        const CVector3f scale = NParticleUtilsMP1::elementgen_get_global_scale(*mParticle);
        const CColor4i color = mParticle->GetModulationColor();
        CGameArea* area = entity->GetArea();
        mParticle.reset(static_cast< CElementGen* >(NParticleUtilsMP1::elementgen_build(
            area->GetSceneProxy(), mParticleToken,
            NParticleUtilsMP1::build_params(mgr, *area, this, mParticleData.mData))));
        NParticleUtilsMP1::elementgen_set_orientation(*mParticle, GetTransform().GetRotation());
        NParticleUtilsMP1::elementgen_set_global_translation(*mParticle, GetTranslation());
        NParticleUtilsMP1::elementgen_set_global_scale(*mParticle, scale);
        mParticle->SetModulationColor(color, true);
        if (mUseSleepDistance) {
          mParticle->SetSleepDistance(mSleepDistance);
        }
        InitializeExternalVariables(mParticle->mParticleVariables);
      }
      if (mIsElectric2) {
        if (CParticleElectric2* old = AsParticleElectric2()) {
          const CVector3f scale = old->GetExternalCoords().GetScale();
          const CColor4i color = old->GetModulationColor();
          const TLockedToken< CParticleElectric2Description > token = mElectricToken;
          CGameArea* area = entity->GetArea();
          rstl::single_ptr< CParticleElectric2 > gen(
              static_cast< CParticleElectric2* >(NParticleUtilsMP1::electric2_build(
                  area->GetSceneProxy(), token,
                  NParticleUtilsMP1::build_params(mgr, *area, this, mParticleData.mData), false)));
          gen->SetExternalRotation(CQuaternion::FromMatrix(GetTransform().GetRotation()));
          gen->SetExternalTranslation(GetTranslation());
          gen->SetExternalScale(scale);
          gen->SetModulationColor(color, true);
          if (mUseSleepDistance) {
            gen->SetSleepDistance(mSleepDistance);
          }
          InitializeExternalVariables(gen->mParticleVariables);
          SetParticleElectric(rstl::move(gen));
        }
      } else if (CParticleElectric* old = AsParticleElectric1()) {
        const CVector3f scale = old->GetGlobalScale();
        const CColor4i color = old->GetModulationColor();
        const TLockedToken< CElectricDescription > token = mElectricToken;
        CGameArea* area = GetOwnerGOC()->EntityGOC()->GetArea();
        rstl::single_ptr< CParticleElectric > gen(
            static_cast< CParticleElectric* >(NParticleUtilsMP1::electric_build(
                area->GetSceneProxy(), token,
                NParticleUtilsMP1::build_params(mgr, *area, this, mParticleData.mData))));
        gen->SetOrientation(GetTransform().GetRotation());
        gen->SetGlobalTranslation(GetTranslation());
        gen->SetGlobalScale(scale);
        gen->SetModulationColor(color, true);
        if (mUseSleepDistance) {
          gen->SetSleepDistance(mSleepDistance);
        }
        InitializeExternalVariables(gen->mParticleVariables);
        SetParticleElectric(rstl::move(gen));
      }
      mUpdated = false;
    }
    break;
  case kSM_Deactivate:
    mDestroyParticles = mDestroyParticlesOnDeactivate;
    break;
  case kSM_Deleted:
    SetParticleElectric(rstl::single_ptr< CParticleElectric2 >());
    mParticle.reset();
    break;
  case kSM_InitializedInArea:
    for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
      if (IsMP1Connection(mgr, *it, kSS_Modify, kSM_Follow, true) ||
          IsMP1Connection(mgr, *it, kSS_InheritBounds, kSM_Activate, true)) {
        CUniqueIdEnumerator ids = mgr.ObjectManager().GetUniqueIdListForConnection(it->GetTarget());
        while (ids.HasNext()) {
          if (const CScriptTriggerMP1* trigger =
                  TCastToConstPtr< CScriptTriggerMP1 >(logic.GetObjectById(ids.GetNext()))) {
            mTriggerId = trigger->GetUniqueId();
          }
        }
      }
    }
    break;
  default:
    break;
  }

  CActorMP1::AcceptScriptMsg(msg, sender, mgr);

  if (wasActive == GetActive()) {
    return;
  }
  if (GetActive()) {
    rstl::vector< TUniqueId > places;
    places.reserve(GetConnectionList().size());
    for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
      if (IsMP1Connection(mgr, *it, kSS_Play, kSM_Activate, true)) {
        const TUniqueId id = logic.GetIdForScript(it->GetTarget());
        if (id != kInvalidUniqueId) {
          places.push_back(id);
        }
      }
    }
    if (places.size() != 0) {
      const TUniqueId id =
          places[int(Area()->Random().Float() * float(places.size()) * 0.99f)];
      if (const CActorMP1* place = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(id))) {
        SetTransform(place->GetTransform());
      }
    }
  }
  mEnable = true;
  if (GetActive() && !mUpdated && mParticle) {
    mParticle->SetParticleEmission(true, CParticleGen::kR_Yes);
    SetElementGenColor(mgr);
    mParticle->Update(double(CGameArchitectureSupport::GetSimulationTimeStep()),
                      NParticle::TUpdateFlags(1));
    mActivateFrame = mgr.GetFrameCount();
  }
  if (GetActive()) {
    ResetTimer(mDuration);
  }
}

inline void CScriptEffectMP1::ResetTimer(float to) const {
  mRemainingTime = rstl::max_val(mRemainingTime, to);
}

// What of the effect is farthest out: also where its lights reach.
static inline void AccumulateBounds(CAABoxOptional& bounds, const CParticleGen& gen) {
  if (gen.mDescription->x6b_5_) {
    bounds.Accumulate(gen.GetTransformedSleepBounds());
  }
  const CAABoxOptional lights = gen.GetLightInfluenceBounds();
  if (lights.valid()) {
    bounds.Accumulate(*lights.get());
  }
}

void CScriptEffectMP1::AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const {
  if (!mCanRender && !mReferencesLight) {
    ResetTimer(mDurationResetWhileVisible);
    EnableSystemRenderProxies(false);
    return;
  }

  const CAABox bounds = GetRenderBoundsCached();
  CAABoxOptional all;
  all.Set(bounds);
  if (mParticle) {
    AccumulateBounds(all, *mParticle);
  }
  if (mElectric) {
    AccumulateBounds(all, *mElectric);
  }
  if (planes.HasPlanes() && (!all.valid() || !planes.BoxInFrustumPlanes(*all))) {
    EnableSystemRenderProxies(false);
    return;
  }

  ResetTimer(mDurationResetWhileVisible);
  EnableSystemRenderProxies(EnabledInCurrentVisor(mgr));
  if (!planes.BoxInFrustumPlanes(bounds)) {
    return;
  }

  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CAABox sorting = GetSortingBounds(mgr);
  const CVector3f pos = sorting.ClosestPointAlongVector(
      logic.GetCameraManager()->GetCurrentCameraTransform(mgr).GetColumn(2));
  if (mParticle &&
      (mParticle->GetParticleCountRecursive() != 0 || mParticle->HasAnyParticlesRecursive())) {
    const float bias = GetSortBias() + mParticle->GetGenDescription()->GetSortBias();
    logic.AddDrawableActorParticle(
        *this, pos, sorting, bias,
        NSceneRenderSort::ESortType(mParticle->GetGenDescription()->GetWaterSortMode()));
  } else if (mElectric && mElectric->HasAnyParticlesRecursive()) {
    const float bias = GetSortBias() + mElectric->mDescription->GetSortBias();
    logic.AddDrawableActorParticle(
        *this, pos, sorting, bias,
        NSceneRenderSort::ESortType(mElectric->mDescription->GetWaterSortMode()));
  }
}

void CScriptEffectMP1::EnableSystemRenderProxies(bool enable) const {
  if (mParticle) {
    mParticle->EnableSystem(enable);
  }
  if (mElectric) {
    mElectric->EnableSystem(enable);
  }
}

void CScriptEffectMP1::Render(const CStateManager& mgr) const {
  CGameRenderCommandState* state = GameLogicMP1(mgr).RenderCommandState();
  if (mParticle &&
      (mParticle->GetParticleCountRecursive() != 0 || mParticle->HasAnyParticlesRecursive())) {
    NParticleUtilsMP1::render_particle(mgr, *state, *mParticle, GetThermalHeat());
  }
  if (mElectric && mElectric->HasAnyParticlesRecursive()) {
    NParticleUtilsMP1::render_particle(mgr, *state, *mElectric, GetThermalHeat());
  }
}

void CScriptEffectMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& planes) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (mUseRateInverseCamDist || mUseRateCamDistRange) {
    const CVector3f camera = logic.GetCameraManager()->GetCurrentCamera(mgr).GetTranslation();
    const float distanceSq = (camera - GetTranslation()).MagSquared();
    const float distance = distanceSq > 0.001f ? FastSqrtF(distanceSq) : 0.f;
    float rate = 1.f;
    if (mUseRateInverseCamDist && distanceSq < mRateInverseCamDistSq) {
      rate = (1.f - mRateInverseCamDistRate) * (distance / mRateInverseCamDist) +
             mRateInverseCamDistRate;
    }
    if (mUseRateCamDistRange) {
      const float t = rstl::min_val(rstl::max_val(distance - mRateCamDistRangeMin, 0.f) /
                                        (mRateCamDistRangeMax - mRateCamDistRangeMin),
                                    1.f);
      rate = (1.f - t) * rate + t * mRateCamDistRangeFarRate;
    }
    mParticle->SetGeneratorRateScalar(rate);
  }
  if (logic.GetObjectById(mTriggerId) == nullptr) {
    mTriggerId = kInvalidUniqueId;
  }
}

bool CScriptEffectMP1::CanRenderUnsorted(const CStateManager& mgr) const { return false; }

void CScriptEffectMP1::CalculateRenderBounds() {
  const CAABoxOptional particle = mParticle ? mParticle->GetRenderBounds() : CAABoxOptional();
  const CAABoxOptional electric = mElectric ? mElectric->GetRenderBounds() : CAABoxOptional();
  if (particle.valid() || electric.valid()) {
    CAABox bounds = CAABox(CVector3f(1e12f, 1e12f, 1e12f), CVector3f(-1e12f, -1e12f, -1e12f));
    if (particle.valid()) {
      bounds.AccumulateBounds((*particle).GetMinPoint());
      bounds.AccumulateBounds((*particle).GetMaxPoint());
    }
    if (electric.valid()) {
      bounds.AccumulateBounds((*electric).GetMinPoint());
      bounds.AccumulateBounds((*electric).GetMaxPoint());
    }
    SetRenderBounds(bounds);
    mCanRender = true;
  } else {
    const CVector3f translation = GetTranslation();
    SetRenderBounds(CAABox(translation, translation));
    mCanRender = false;
  }
}

CAABox CScriptEffectMP1::GetSortingBounds(const CStateManager& mgr) const {
  if (mTriggerId != kInvalidUniqueId) {
    if (const CScriptTriggerMP1* trigger = static_cast< const CScriptTriggerMP1* >(
            GameLogicMP1(mgr).GetObjectById(mTriggerId))) {
      return trigger->GetTriggerBoundsWR();
    }
  }
  return GetRenderBoundsCached();
}

void CScriptEffectMP1::SetActive(bool active) {
  CActorMP1::SetActive(active);
  SetRenderActive(true);
}

CScriptEffectMP1::SParticleUpdateJobInfo::SParticleUpdateJobInfo(
    const rstl::ncrc_ptr< CParticleGen >& gen, EParticleGenType type)
: mGen(gen), mCount(1), mType(type) {}
