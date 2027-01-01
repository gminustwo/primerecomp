#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/ScriptObjects/CScriptEffectMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CEffectMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CEffectMP1GOC);

  CEffectMP1GOC(SGOComponentInfo& info);
  ~CEffectMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg);

  EParticleVariableType GetExternalVariableType(const CGuid& id) const;
  SParticleVarHandle GetExternalVariableHandleByType(const CGuid& id, EParticleVariableType type) const;
  void SetExternalVariable(const SParticleVarIntHandle& handle, int value);
  void SetExternalVariable(const SParticleVarRealHandle& handle, float value);
  void SetExternalVariable(const SParticleVarVector3Handle& handle, const CVector3f& value);
  void SetExternalVariable(const SParticleVarColorHandle& handle, const CColor4f16& value);
  CParticleGen* GetParticleGenPtr() const;

private:
  rstl::optional_object< CScriptEffectMP1 > mEntity;
};
CHECK_SIZEOF(CEffectMP1GOC, 0x480);
