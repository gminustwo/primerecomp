#include "MetroidPrime/CPostFXManager.hpp"

#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAutoExposureHintGOC.hpp"
#include "MetroidPrime/Components/CTonemapGOC.hpp"

using NPostFXManager::SAutoExposureEntityData;

CPostFXManager::CPostFXManager(const rstl::ncrc_ptr< CSceneProxy >& scene)
: mScene(scene)
, mTransition(kTT_None)
, mTransitionProgress(0.f)
, mTonemapParams(STonemapParams::BuildLinear(3.f))
, mTonemapEvalParams(NTonemap::build_tonemap_eval_params(mTonemapParams))
, mExposureBias(0.f)
, mBloomEffectManager(scene)
, mChromaticAberrationManager(scene)
, mHeatDistortionHintManager(scene) {
  mTonemaps.reserve(16);
  mAutoExposureHints.reserve(16);
}

CPostFXManager::~CPostFXManager() { mTonemapNode.reset(); }

void CPostFXManager::Update(CStateManager& mgr, float dt) {
  mHeatDistortionHintManager.Update(mgr, dt);
  UpdateTonemapping(mgr, dt);
  mColorGradeManager.Update(mgr, dt);
  mBloomEffectManager.Update(mgr, dt);
  mBacklightManager.Update(mgr, dt);
  mChromaticAberrationManager.Update(mgr, dt);
}

// The first of them that is in the area.
template < typename T, typename Entities >
static inline const T* FindInArea(const CStateManager& mgr, const Entities& entities, const CGameArea* area) {
  for (const SAutoExposureEntityData& entity : entities.values()) {
    const T* const component = static_cast< const T* >(mgr.GetObjectManager().GetComponentById(entity.mId));
    if (component != nullptr && component->EntityGOC()->GetArea() == area) {
      return component;
    }
  }
  return nullptr;
}

template < typename T, typename Entities >
static inline const T* FindInAreaOrParents(const CStateManager& mgr, const Entities& entities) {
  for (const CGameArea* area = mgr.AreaManager()->GetCurrentArea().get(); area != nullptr;
       area = area->GetParentArea(mgr)) {
    if (const T* const component = FindInArea< T >(mgr, entities, area)) {
      return component;
    }
  }
  return nullptr;
}

void CPostFXManager::UpdateTonemapping(CStateManager& mgr, float dt) {
  if (CTonemapContextSceneNodeProxy* const node = mTonemapNode.get()) {
    if (const CTonemapGOC* const tonemap = FindInAreaOrParents< CTonemapGOC >(mgr, mTonemaps)) {
      mTonemapNode->SetActive(true);
      TransitionTonemapParams(tonemap->GetParams(), dt);
      if (const CAutoExposureHintGOC* const hint =
              FindInAreaOrParents< CAutoExposureHintGOC >(mgr, mAutoExposureHints)) {
        const CAutoExposureHintGOC::SParams params = hint->GetParams();
        mTonemapNode->SetEnableAutoExposure(true);
        const CColor4f& radiance = node->GetFrameAverageRadiance();
        // Less than nothing while no picture has been measured.
        if (radiance.GetRed() >= 0.f) {
          const float midGray = CGraphicsMath::SRGB_To_Linear(NRenderDebugDefaults::skTonemap_MidgraySrgb);
          const float luminance =
              rstl::max_val(rstl::max_val(radiance.GetBlue(), radiance.GetGreen()), radiance.GetRed());
          const float exposure =
              NTonemap::build_midgray_exposure_value_from_luminance(luminance, midGray) + params.mBias;
          const CVector3f target(CMath::FastMin(CMath::FastMax(params.mMin, exposure), params.mMax), params.mStart, 0.f);
          if (mExposure.get() == nullptr) {
            mExposure.reset(NEW CGaussianConvergenceCVector3f(params.mSpeed, target, target));
          } else {
            mExposure->SetSigma(params.mSpeed);
          }
          mExposure->SetTarget(target);
          if (GetAutoExposureTransitionTypeFromId(hint->GetUniqueId()) == NPostFXManager::kTT_Gradual) {
            mExposure->SetValue(target);
          }
          const CVector3f& value = mExposure->Update();
          mTonemapParams.x0_ = value.GetX();
          mTonemapParams.x4_ = value.GetY();
        }
      } else {
        mTonemapNode->SetEnableAutoExposure(false);
      }
      const float bias = 0.f;
      mTonemapParams.x0_ += bias;
      mTonemapParams.x4_ += bias;
      mTonemapEvalParams = NTonemap::build_tonemap_eval_params(mTonemapParams);
      mTonemapNode->SetTonemapParams(mTonemapParams);
    } else {
      mTonemapNode->SetActive(false);
    }
  }
  ClearSnapTransitions();
}

void CPostFXManager::UpdateForShutdown() { mHeatDistortionHintManager.UpdateForShutdown(); }

void CPostFXManager::RegisterTonemapObject(const CTonemapGOC& tonemap) {
  const TUniqueId id = tonemap.GetUniqueId();
  const int priority = tonemap.GetPriority();
  if (rstl::find(mTonemaps.values().begin(), mTonemaps.values().end(), id) == mTonemaps.values().end()) {
    mTonemaps.insert_sorted(int(priority), SAutoExposureEntityData(id, NPostFXManager::kTT_Immediate));
  }
  if (mTonemapNode.get() == nullptr) {
    BuildTonemapProxy();
  }
}

void CPostFXManager::BuildTonemapProxy() {
  mTonemapNode.reset(CTonemapContextSceneNodeProxy::Build(
      mScene, true, CTonemapContextSceneNodeCreateData("Game Tonemap", mTonemapParams), 2));
}

// The first with that object, if any.
template < typename Entities >
static inline void RemoveEntity(Entities& entities, TUniqueId id) {
  const auto at = rstl::find(entities.values().begin(), entities.values().end(), id);
  if (at != entities.values().end()) {
    entities.keys().erase(entities.keys().begin() + (at - entities.values().begin()));
    entities.values().erase(at);
  }
}

void CPostFXManager::UnregisterTonemapObject(const CTonemapGOC& tonemap) {
  RemoveEntity(mTonemaps, tonemap.GetUniqueId());
  if (mTonemaps.empty()) {
    mTonemapNode.reset();
  }
}

void CPostFXManager::SetExposureBias(float bias) { mExposureBias = bias; }

void CPostFXManager::RegisterAutoExposureHintObject(const CAutoExposureHintGOC& hint,
                                                    NPostFXManager::ETransitionType transition) {
  const TUniqueId id = hint.GetUniqueId();
  const int priority = hint.GetPriority();
  if (rstl::find(mAutoExposureHints.values().begin(), mAutoExposureHints.values().end(), id) ==
      mAutoExposureHints.values().end()) {
    mAutoExposureHints.insert_sorted(int(priority), SAutoExposureEntityData(id, NPostFXManager::kTT_Immediate));
  }
  SetAutoExposureTransitionTypeById(hint.GetUniqueId(), transition);
}

void CPostFXManager::SetAutoExposureTransitionTypeById(const TUniqueId& id,
                                                       NPostFXManager::ETransitionType transition) {
  const auto at = rstl::find(mAutoExposureHints.values().begin(), mAutoExposureHints.values().end(), id);
  if (at != mAutoExposureHints.values().end()) {
    at->mTransition = transition;
  }
}

void CPostFXManager::UnregisterAutoExposureHintObject(const CAutoExposureHintGOC& hint) {
  RemoveEntity(mAutoExposureHints, hint.GetUniqueId());
}

float CPostFXManager::GetInverseExposure(EExposureUsage usage) const {
  return (usage & kEU_Auto) != 0 ? mTonemapEvalParams.mExposures.GetY() : mTonemapEvalParams.mExposures.GetW();
}

void CPostFXManager::TransitionTonemapParams(const STonemapParams& params, float dt) {
  switch (mTransition) {
  case kTT_None:
    mTransitionFrom = params;
    mTonemapParams = params;
    mTransition = kTT_Still;
    break;
  case kTT_Still:
    if (mTransitionFrom.x0_ == params.x0_ && mTransitionFrom.x4_ == params.x4_ && mTransitionFrom.x8_ == params.x8_ &&
        mTransitionFrom.xc_ == params.xc_ && mTransitionFrom.x10_ == params.x10_ &&
        mTransitionFrom.x14_ == params.x14_) {
      mTonemapParams = mTransitionFrom;
      break;
    }
    mTransition = kTT_Going;
    mTransitionProgress = 0.f;
    // fall through
  case kTT_Going: {
    const float time = params.x4_ > mTransitionFrom.x4_ ? NRenderDebugDefaults::skTonemap_ParamTransitionUpTime
                                                        : NRenderDebugDefaults::skTonemap_ParamTransitionDownTime;
    mTransitionProgress = CMath::NeonMin(mTransitionProgress + dt / time, 1.f);
    const STonemapParams& from = mTransitionFrom;
    const float t = mTransitionProgress;
    mTonemapParams = STonemapParams(from.x0_ + (params.x0_ - from.x0_) * t, from.x4_ + t * (params.x4_ - from.x4_),
                                    from.x8_ + t * (params.x8_ - from.x8_), from.xc_ + t * (params.xc_ - from.xc_),
                                    from.x10_ + t * (params.x10_ - from.x10_), from.x14_ + t * (params.x14_ - from.x14_));
    if (mTransitionProgress >= 1.f) {
      mTransitionFrom = params;
      mTransition = kTT_Still;
    }
    break;
  }
  }
}

NPostFXManager::ETransitionType CPostFXManager::GetAutoExposureTransitionTypeFromId(const TUniqueId& id) {
  const auto at = rstl::find(mAutoExposureHints.values().begin(), mAutoExposureHints.values().end(), id);
  return at != mAutoExposureHints.values().end() ? at->mTransition : NPostFXManager::ETransitionType(-1);
}

void CPostFXManager::ClearSnapTransitions() {
  for (SAutoExposureEntityData& entity : mAutoExposureHints.values()) {
    entity.mTransition = NPostFXManager::kTT_Immediate;
  }
}
