#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CManagedEmitterEffectModule.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IEffectGOC.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CEffectGOC final : public IEffectGOC {
public:
  COMPONENT_CASTS(CEffectGOC);

  CEffectGOC(SGOComponentInfo& info);
  ~CEffectGOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Start(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetAndStop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Clear(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void UpdateEffect(const CStateManager& mgr, float dt);

  EParticleVariableType GetExternalVariableType(const CStateManager& mgr, const CGuid& id) const override;
  SParticleVarHandle GetExternalVariableHandleByType(const CStateManager& mgr, const CGuid& id,
                                                     EParticleVariableType type) const override;
  void SetExternalVariable(CStateManager& mgr, const SParticleVarIntHandle& handle, int value) override;
  void SetExternalVariable(CStateManager& mgr, const SParticleVarRealHandle& handle, float value) override;
  void SetExternalVariable(CStateManager& mgr, const SParticleVarVector3Handle& handle,
                           const CVector3f& value) override;
  void SetExternalVariable(CStateManager& mgr, const SParticleVarColorHandle& handle,
                           const CColor4f16& value) override;
  CParticleGen* GetParticleGenPtr(const CStateManager& mgr) const override;

  SParticleVarIntHandle GetExternalVariableIntHandle(const CGuid& id) const;
  SParticleVarRealHandle GetExternalVariableRealHandle(const CGuid& id) const;
  SParticleVarColorHandle GetExternalVariableColorHandle(const CGuid& id) const;
  SParticleVarVector3Handle GetExternalVariableVector3Handle(const CGuid& id) const;

  static NScriptMsg::EScriptEvent GetStartedEvent();
  static NScriptMsg::EScriptEvent GetFinishedEvent();
  void SetEffectScale(const CVector3f& scale);
  bool Start(CStateManager& mgr, NScriptEffect::EStartBehavior behavior);

  // The game inlines this; the name is a guess.
  inline void SetRenderListId(uint id) { mExternalData.mData->SetRenderListId(id); }

private:
  void RebuildEffectModule(CStateManager& mgr);
  void UpdateThinkHandles();
  void UpdateStartEndLocations(const CStateManager& mgr);

  TFrameSignal::slot mThinkSlot;
  TRenderFrameSignal::slot mUpdateEffectSlot;
  rstl::single_ptr< CEffectModule > mModule;
  NEffectUtils::SExternalDataHelper mExternalData;
  CVector3f mScale;
  bool mLoaded : 1;
  bool mPlaying : 1;
  bool mStartsAgain : 1; // when it is activated: it was stopped by the deactivation
  bool mGenerated : 1;
  bool mHasStartOrEnd : 1;
  rstl::vector< SParticleVarHandle > x110_; // guess: it is never filled
  uint mOcclusionId;
};
CHECK_SIZEOF(CEffectGOC, 0x140);
