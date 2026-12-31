#include "MetroidPrime/Components/CEffectGOC.hpp"

#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "MetroidPrime/CGameOcclusionManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NEntityPredicates.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/NLightLoaders.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEffect.hpp"

// The names are guesses, but for the events'.
static const NScriptMsg::EScriptEvent skSE_Started = {0xdf18ca7a};
static const NScriptMsg::EScriptEvent skSE_Finished = {0x50b99f3e};
static const NScriptMsg::EScriptLink skStart = {0x993359c4};
static const NScriptMsg::EScriptLink skEnd = {0x4ca766ea};

COMPONENT_CASTS_SOURCE(CEffectGOC, 0xcd098f70)

COMPONENT_TYPE_SOURCE(CEffectGOC, 0xcd098f70)

void CEffectGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
}

void CEffectGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xd3a9707:
    OnAction_Start(mgr, msg);
    break;
  case 0x204472db:
    OnAction_Stop(mgr, msg);
    break;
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
  case 0x6156731f:
    OnAction_Clear(mgr, msg);
    break;
  case 0x7ac936e8:
    OnAction_ResetAndStop(mgr, msg);
    break;
  case 0xe94e524d:
    OnAction_ResetAndStart(mgr, msg);
    break;
  }
}

CEffectGOC::CEffectGOC(SGOComponentInfo& info)
: IEffectGOC(info)
, mThinkSlot(*this, &CEffectGOC::Think)
, mUpdateEffectSlot(*this, &CEffectGOC::UpdateEffect)
, mScale(CVector3f::skOneVector)
, mLoaded(false)
, mPlaying(Properties< SLdrEffect >().x64_)
, mStartsAgain(false)
, mGenerated(false)
, mHasStartOrEnd(false)
, mOcclusionId(~0u) {}

CEffectGOC::~CEffectGOC() {}

NScriptMsg::EScriptEvent CEffectGOC::GetStartedEvent() { return skSE_Started; }

NScriptMsg::EScriptEvent CEffectGOC::GetFinishedEvent() { return skSE_Finished; }

void CEffectGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mModule.reset();
  mPlaying = false;
  mStartsAgain = false;
  mThinkSlot.Disconnect();
  mUpdateEffectSlot.Disconnect();
}

void CEffectGOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Start(mgr, NScriptEffect::kSB_Continue);
  }
}

void CEffectGOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mModule.get() != nullptr) {
    mModule->Stop(NScriptEffect::kSB_LetFinish);
  }
}

void CEffectGOC::OnAction_ResetAndStop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (mModule.get() != nullptr) {
      mModule->Stop(NScriptEffect::kSB_Reset);
    }
    mStartsAgain = false;
  }
}

void CEffectGOC::OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Start(mgr, NScriptEffect::kSB_Restart);
  }
}

void CEffectGOC::OnAction_Clear(CStateManager& mgr, const CScriptMsg& msg) {
  if (mModule.get() != nullptr) {
    mModule->Destroy();
  }
  mPlaying = false;
  mStartsAgain = false;
}

void CEffectGOC::Think(CStateManager& mgr, float dt) {
  if (mModule.get() != nullptr && mPlaying && mModule->IsFinished()) {
    mPlaying = false;
    mLoaded = false;
    QueueScriptMsgs(skSE_Finished, mgr);
    if (Properties< SLdrEffect >().x65_) {
      if (mGenerated) {
        mgr.ObjectManager().DeleteEntityRequest(*this);
      } else {
        DeactivateWholeObject(*this);
      }
    }
  }
}

void CEffectGOC::UpdateEffect(const CStateManager& mgr, float dt) {
  if (!Properties< SLdrEffect >().x6b_) {
    dt = mgr.TimeDilation()->GetTimeStep();
  }
  if (mLoaded && mPlaying) {
    if (CEffectModule* const module = mModule.get()) {
      const CEntityGOC& entity = *EntityGOC();
      if (Properties< SLdrEffect >().x69_) {
        mScale = entity.Placement().mScale;
        module->SetScale(entity.Placement().mScale);
      }
      UpdateStartEndLocations(mgr);
      module->Update(dt, entity, mgr);
    }
  }
  UpdateThinkHandles();
}

void CEffectGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mGenerated = info.mGenerated;
}

void CEffectGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mExternalData.SetupProxy(mgr, *this);
  mOcclusionId = Properties< SLdrEffect >().x6a_
                     ? mgr.OcclusionManager()->GetOcclusionId(*this, EntityGOC()->GetAreaId(), NOcclusion::ENodeType(5))
                     : ~0u;
  RebuildEffectModule(mgr);
  mLoaded = true;
  if (mModule.get() == nullptr && Properties< SLdrEffect >().x65_) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
}

void CEffectGOC::RebuildEffectModule(CStateManager& mgr) {
  const SLdrEffect& properties = Properties< SLdrEffect >();
  const CObjectId& area = EntityGOC()->GetAreaAssetId();
  const NRenderGOC::ERenderTargetScene& scene =
      reinterpret_cast< const NRenderGOC::ERenderTargetScene& >(Properties< SLdrEffect >().mRenderTargetScene);
  NScriptEffect::STransformEffectInfo info;
  info.mTransformType = 1;
  info.x4_0_ = false;
  CEffectModule* const module = CManagedEmitterEffectModule::Create(
      properties.x8_, area, info, CParticleSystemParms::GetEngineParticleRenderNodeBuilder());
  if (module != nullptr) {
    module->SetLightingInfo(NLightLoaders::build_model_lighting_data(properties.mModelLightingData));
    module->SetUpdateTimeOffset(properties.mUpdateTimeOffset);
    module->SetRenderTargetScene(scene);
  }
  mModule.reset(module);
  SetEffectScale(EntityGOC()->Placement().mScale);
  const TSLdrVector< SLdrEffectExternalVariableDefaultInfo >& variables = Properties< SLdrEffect >().x30_;
  for (TSLdrVector< SLdrEffectExternalVariableDefaultInfo >::const_iterator it = variables.begin();
       it != variables.end(); ++it) {
    const CGuid& id = it->mEffectExternalVariableInfo.x0_;
    switch (GetExternalVariableType(mgr, id)) {
    case kPVT_Real32:
      SetExternalVariable(mgr, GetExternalVariableRealHandle(id), it->x2c_);
      break;
    case kPVT_Int32:
      SetExternalVariable(mgr, GetExternalVariableIntHandle(id), it->x30_);
      break;
    case kPVT_Color:
      SetExternalVariable(mgr, GetExternalVariableColorHandle(id), CColor4f16::FromColor4f(it->x10_));
      break;
    case kPVT_Vector3:
      SetExternalVariable(mgr, GetExternalVariableVector3Handle(id), it->x20_);
      break;
    default:
      break;
    }
  }
  mHasStartOrEnd = HasLink(skStart) || HasLink(skEnd);
  UpdateStartEndLocations(mgr);
  if (mModule.get() != nullptr && mPlaying) {
    Start(mgr, NScriptEffect::kSB_Unknown2);
  }
}

void CEffectGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  EntityGOC()->GetArea()->UpdateEffects().Connect(mUpdateEffectSlot);
  UpdateThinkHandles();
}

void CEffectGOC::UpdateThinkHandles() {
  if (mThinkSlot.GetSignal() != nullptr) {
    const bool active = mLoaded && mPlaying && mModule.get() != nullptr && IsReallyActive();
    mThinkSlot.SetActive(active);
    mUpdateEffectSlot.SetActive(active);
  }
}

void CEffectGOC::SetEffectScale(const CVector3f& scale) {
  mScale = scale;
  if (mModule.get() != nullptr) {
    mModule->SetScale(scale);
  }
}

void CEffectGOC::UpdateStartEndLocations(const CStateManager& mgr) {
  if (!mHasStartOrEnd) {
    return;
  }
  const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
  const CQuaternion rotation = CQuaternion::FromMatrix(placement.mTransform);
  CVector3f start = CVector3f::skZeroVector;
  CVector3f end = CVector3f::skZeroVector;
  if (const CEntityGOC* const entity = NGOCUtils::GetRepresentativeEntity(
          FindLinkedObject_if(mgr.GetObjectManager(), skStart, NEntityUtils::CIsActiveEntityPredicate()), mgr)) {
    start = rotation.TransformInv(entity->Placement().mTranslation - placement.mTranslation);
  }
  if (const CEntityGOC* const entity = NGOCUtils::GetRepresentativeEntity(
          FindLinkedObject_if(mgr.GetObjectManager(), skEnd, NEntityUtils::CIsActiveEntityPredicate()), mgr)) {
    end = rotation.TransformInv(entity->Placement().mTranslation - placement.mTranslation);
  }
  mModule->SetStart(start);
  mModule->SetEnd(end);
}

bool CEffectGOC::Start(CStateManager& mgr, NScriptEffect::EStartBehavior behavior) {
  if (CEffectModule* const module = mModule.get()) {
    const int maxFading = Properties< SLdrEffect >().x58_;
    module->SetOcclusionId(mOcclusionId);
    module->Start(*EntityGOC(), mgr, maxFading > 1 ? behavior : NScriptEffect::kSB_Unknown2, mExternalData.mData,
                  maxFading);
    mLoaded = true;
    mPlaying = true;
    mStartsAgain = false;
    QueueScriptMsgs(skSE_Started, mgr);
    UpdateThinkHandles();
    return true;
  }
  return false;
}

void CEffectGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  if (active) {
    if (mStartsAgain && Properties< SLdrEffect >().x68_) {
      Start(mgr, NScriptEffect::kSB_Continue);
    }
    mStartsAgain = false;
  } else if (IsReallyActiveButForLayer() ? Properties< SLdrEffect >().x67_ : Properties< SLdrEffect >().x66_) {
    if (mModule.get() != nullptr) {
      mModule->Destroy();
    }
    mPlaying = false;
    mStartsAgain = true;
  }
  if (mModule.get() != nullptr) {
    mModule->OnActivationStateChange(active);
  }
  UpdateThinkHandles();
}

EParticleVariableType CEffectGOC::GetExternalVariableType(const CStateManager& mgr, const CGuid& id) const {
  return mModule.get() != nullptr ? mModule->GetExternalVariableType(id) : EParticleVariableType(-1);
}

void CEffectGOC::SetExternalVariable(CStateManager& mgr, const SParticleVarIntHandle& handle, int value) {
  if (mModule.get() != nullptr) {
    mModule->SetExternalVariable(handle, value);
  }
}

SParticleVarIntHandle CEffectGOC::GetExternalVariableIntHandle(const CGuid& id) const {
  return mModule.get() != nullptr ? mModule->GetExternalVariableIntHandle(id)
                                  : SParticleVarIntHandle(CParticleVariablesDescription::CreateInvalidHandleInternal());
}

void CEffectGOC::SetExternalVariable(CStateManager& mgr, const SParticleVarRealHandle& handle, float value) {
  if (mModule.get() != nullptr) {
    mModule->SetExternalVariable(handle, value);
  }
}

SParticleVarRealHandle CEffectGOC::GetExternalVariableRealHandle(const CGuid& id) const {
  return mModule.get() != nullptr
             ? mModule->GetExternalVariableRealHandle(id)
             : SParticleVarRealHandle(CParticleVariablesDescription::CreateInvalidHandleInternal());
}

void CEffectGOC::SetExternalVariable(CStateManager& mgr, const SParticleVarColorHandle& handle,
                                     const CColor4f16& value) {
  if (mModule.get() != nullptr) {
    mModule->SetExternalVariable(handle, value);
  }
}

SParticleVarColorHandle CEffectGOC::GetExternalVariableColorHandle(const CGuid& id) const {
  return mModule.get() != nullptr
             ? mModule->GetExternalVariableColorHandle(id)
             : SParticleVarColorHandle(CParticleVariablesDescription::CreateInvalidHandleInternal());
}

void CEffectGOC::SetExternalVariable(CStateManager& mgr, const SParticleVarVector3Handle& handle,
                                     const CVector3f& value) {
  if (mModule.get() != nullptr) {
    mModule->SetExternalVariable(handle, value);
  }
}

SParticleVarVector3Handle CEffectGOC::GetExternalVariableVector3Handle(const CGuid& id) const {
  return mModule.get() != nullptr
             ? mModule->GetExternalVariableVector3Handle(id)
             : SParticleVarVector3Handle(CParticleVariablesDescription::CreateInvalidHandleInternal());
}

SParticleVarHandle CEffectGOC::GetExternalVariableHandleByType(const CStateManager& mgr, const CGuid& id,
                                                               EParticleVariableType type) const {
  return mModule.get() != nullptr
             ? mModule->GetExternalVariableHandleByType(id, type)
             : SParticleVarHandle(CParticleVariablesDescription::CreateInvalidHandleInternal());
}

CParticleGen* CEffectGOC::GetParticleGenPtr(const CStateManager& mgr) const { return nullptr; }

COMPONENT_CONSTRUCT(CEffectGOC)
COMPONENT_SIZE(CEffectGOC)
