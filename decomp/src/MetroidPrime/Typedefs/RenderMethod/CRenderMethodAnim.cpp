#include "MetroidPrime/Typedefs/RenderMethod/CRenderMethodAnim.hpp"

#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/CCharRender.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "MetroidPrime/CEffectsManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/NRenderMethodUtils.hpp"

CRenderMethodAnim::CRenderMethodAnim(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: CRenderMethodBase(properties)
, mPhysics(kInvalidUniqueId)
, mEffectsPaused(false)
, mShutDown(false)
, mUseMovement(false)
, mParticleEvents(true)
, mAudioEvents(true) {}

CRenderMethodAnim::~CRenderMethodAnim() {
  if (mCharacter) {
    if (CActorInfoProxy* proxy = mCharacter->ActorInfoProxy()) {
      proxy->Clear_x8();
    }
    if (mCharacter->HasNotifyEvents()) {
      mCharacter->DestroyUserEventSignals();
    }
  }
}

void CRenderMethodAnim::EntityLoaded(CStateManager& mgr, CGameObjectComponent& component,
                                     const SLdrModelLightingData& lighting) {
  CRenderMethodBase::EntityLoaded(mgr, component, lighting);
  mPhysics =
      component.EntityGOC()->GetFirstComponentByInterfaceType(mgr.ObjectManager(), EComponentInterfaceType(0x0fbbdacd));
  InitializeAnimationStates();
}

void CRenderMethodAnim::Shutdown(CStateManager& mgr, CGameObjectComponent& component) {
  CRenderMethodBase::Shutdown(mgr, component);
  if (mShutDown) {
    return;
  }
  mEffectsSlot.Disconnect();
  if (CChar* character = mCharacter.get()) {
    // Effects that still run go on without it.
    if (character->HasEffects() && !character->AreEffectsDeletable()) {
      const CGameArea* area = mgr.AreaManager()->Area(component.EntityGOC()->GetAreaId()).get();
      if (area != nullptr) {
        if (CEffectsManager* effects = area->EffectsManager()) {
          mCharacter->ClearRenderProxy();
          effects->AddCharacter(mCharacter);
        }
      }
    }
    if (character->HasNotifyEvents()) {
      character->DestroyUserEventSignals();
    }
    component.EntityGOC()->RestoreGameObjectPtr(character->Pose()->GetObjectInfo());
  }
  mShutDown = true;
}

void CRenderMethodAnim::SetActive(bool active) {
  CRenderMethodBase::SetActive(active);
  mEffectsSlot.SetActive(active || mDeactivating);
}

void CRenderMethodAnim::SetColorEffect(EColorEffect effect, const CColor4f& color) {
  CRenderMethodBase::SetColorEffect(effect, color);
  if (mCharacter) {
    if (CSkinnedModelSceneNodeProxy* proxy = mCharacter->SelectedModelProxy().get()) {
      ApplyColorEffectForModelState(proxy->RenderState());
    }
  }
}

CChar* CRenderMethodAnim::Character() { return mCharacter.get(); }

const CChar* CRenderMethodAnim::GetCharacter() const { return mCharacter.get(); }

void CRenderMethodAnim::SetDepthBias(float bias) {
  if (CChar* character = mCharacter.get()) {
    character->Render()->SetDepthBias(GetScriptDataDepthBias() + bias);
  }
}

float CRenderMethodAnim::GetScriptDataDepthBias() const { return 0.f; }

bool CRenderMethodAnim::SetAnimUvPhase(float phase) {
  return NRenderMethodUtils::set_data_source_value(SelectedModelProxy(), mAnimUvPhase, mAnimUvPhaseFlag, phase);
}

bool CRenderMethodAnim::SetAnimUvRate(float rate) {
  return NRenderMethodUtils::set_data_source_value(SelectedModelProxy(), mAnimUvRate, mAnimUvRateFlag, rate);
}

float CRenderMethodAnim::GetCachedAnimUvPhase() const {
  return NRenderMethodUtils::get_data_source_value(mAnimUvPhase, 0.f);
}

float CRenderMethodAnim::GetCachedAnimUvRate() const {
  return NRenderMethodUtils::get_data_source_value(mAnimUvRate, 0.f);
}

CRenderMethodAnim* CRenderMethodAnim::AsRenderAnimated() { return this; }

const CRenderMethodAnim* CRenderMethodAnim::GetAsRenderAnimated() const { return this; }

bool CRenderMethodAnim::SetScriptedAnimState(uint state, bool on) {
  if (!mCharacter || state >= uint(mAnimationStates.size()) || mAnimationStates[state] == -1) {
    return false;
  }
  mCharacter->Pose()->SetStateBit(mAnimationStates[state], on);
  return true;
}

float CRenderMethodAnim::GetScriptedPlaybackRate() const { return 1.f; }

bool CRenderMethodAnim::UseAlternateParameterDatabase(const CStringHashedCase& name) {
  return mCharacter && mCharacter->SelectParamDatabaseBySubCharName_Deprecated(name) != nullptr;
}

bool CRenderMethodAnim::InitEffects(CStateManager& mgr, CGameObjectComponent& component) {
  if (!mCharacter->HasEffects()) {
    return false;
  }
  const bool audio = mCharacter->EnableAudioEvents(mAudioEvents);
  const bool particles = mCharacter->EnableParticleEvents(mParticleEvents);
  if (audio || particles) {
    if (!mEffectsSlot.IsConnected()) {
      TRenderFunctorSignal& signal = component.EntityGOC()->GetArea()->UpdateCharacterEffects();
      signal.TRenderFunctorSignal::Connect(&mEffectsSlot, mgr,
                                           CGOCSlot::callback(TFunctorR< void, const CStateManager&, const float >(
                                                                  this, &CRenderMethodAnim::UpdateEffectsState),
                                                              component.GetUniqueId()));
    }
    mEffectsSlot.SetActive(component.IsReallyActive());
  }
  if (particles) {
    InitActorInfoProxy(mgr, component);
  }
  return true;
}

void CRenderMethodAnim::UpdateEffectsState(const CStateManager& mgr, float dt) {
  if ((!mActive || !mComponent->IsReallyActive()) && !mDeactivating) {
    return;
  }
  if (mEffectsPaused || !mCharacter) {
    return;
  }
  if (!mAffectedByTimeDilation) {
    dt = mgr.TimeDilation()->GetTimeStep();
  }
  mCharacter->AdvanceEffects(dt, NEffectUtils::get_update_flags(mgr));
}

bool CRenderMethodAnim::InitActorInfoProxy(CStateManager& mgr, CGameObjectComponent& component) {
  if (!mCharacter) {
    return false;
  }
  mCharacter->InitActorInfoProxy(NEffectUtils::build_actor_info_proxy(mgr, component).release());
  return true;
}

rstl::single_ptr< ISlot >
CRenderMethodAnim::ConnectUserEvent(const TFunctorR< void, CStateManager&, const CAnimUserNotify& >& callback) {
  if (mUserSignal.get() == nullptr) {
    if (!mCharacter || !mCharacter->HasNotifyEvents()) {
      return rstl::single_ptr< ISlot >();
    }
    mUserSignal.reset(NEW TSignalR< void, CStateManager&, const CAnimUserNotify& >());
  }
  return mUserSignal->Connect(callback);
}

rstl::single_ptr< ISlot >
CRenderMethodAnim::ConnectScriptEvent(const TFunctorR< void, CStateManager&, const CAnimScriptNotify& >& callback) {
  if (mScriptSignal.get() == nullptr) {
    if (!mCharacter || !mCharacter->HasScriptEvents()) {
      return rstl::single_ptr< ISlot >();
    }
    mScriptSignal.reset(NEW TSignalR< void, CStateManager&, const CAnimScriptNotify& >());
  }
  return mScriptSignal->Connect(callback);
}

const char* CRenderMethodAnim::GetModelName() const {
  const rstl::optional_object< int > model = mCharacter->GetSelectedModelIdx();
  return model.valid() ? mCharacter->GetModelNameByIdx(*model) : "";
}

CSkinnedModelSceneNodeProxy* CRenderMethodAnim::SelectedModelProxy() {
  return mCharacter ? mCharacter->SelectedModelProxy().get() : nullptr;
}

const CSkinnedModelSceneNodeProxy* CRenderMethodAnim::GetSelectedModelProxy() const {
  return mCharacter ? mCharacter->GetSelectedModelProxy().get() : nullptr;
}

rstl::ncrc_ptr< CChar > CRenderMethodAnim::TakeCharacterPtr() {
  if (mCharacter) {
    mCharacter->DestroyUserEventSignals();
  }
  const rstl::ncrc_ptr< CChar > character = mCharacter;
  mCharacter = rstl::ncrc_ptr< CChar >();
  return character;
}

void CRenderMethodAnim::BuildAnimUvCommands() {
  if (CSkinnedModelSceneNodeProxy* proxy = SelectedModelProxy()) {
    mAnimUvRateFlag = proxy->BuildDataSourceUpdate(mAnimUvRate);
    mAnimUvPhaseFlag = proxy->BuildDataSourceUpdate(mAnimUvPhase);
  } else {
    ClearAnimUvCommands();
  }
}

void CRenderMethodAnim::ClearAnimUvCommands() {
  mAnimUvRate.reset();
  mAnimUvPhase.reset();
  mAnimUvRateFlag = CSkinnedModelSceneNodeProxy::TDataSourceDirtyFlags();
  mAnimUvPhaseFlag = CSkinnedModelSceneNodeProxy::TDataSourceDirtyFlags();
}

void CRenderMethodAnim::OnUserEvent(void* self, const CAnimUserNotify& notify) {
  const TSignalR< void, CStateManager&, const CAnimUserNotify& >* signal =
      static_cast< CRenderMethodAnim* >(self)->mUserSignal.get();
  if (signal != nullptr && notify.GetShared() != nullptr) {
    signal->Send(*notify.GetStateManager(), notify);
  }
}

void CRenderMethodAnim::OnScriptEvent(void* self, const CAnimScriptNotify& notify) {
  const TSignalR< void, CStateManager&, const CAnimScriptNotify& >* signal =
      static_cast< CRenderMethodAnim* >(self)->mScriptSignal.get();
  if (signal != nullptr && notify.GetShared() != nullptr) {
    signal->Send(*notify.GetStateManager(), notify);
  }
}
