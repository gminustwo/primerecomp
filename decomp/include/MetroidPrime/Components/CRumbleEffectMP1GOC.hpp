#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/ScriptObjects/CScriptSpecialFunctionMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CDataEnumValue;

class CRumbleEffectMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CRumbleEffectMP1GOC);

  CRumbleEffectMP1GOC(SGOComponentInfo& info);
  ~CRumbleEffectMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Action(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void StartRumbleOneShot(CStateManager& mgr, const CDataEnumValue& effect);
  void StartRumbleOneShotAtOriginator(CStateManager& mgr, const CDataEnumValue& effect,
                                      const NScriptMsg::SOriginator& originator);

private:
  rstl::optional_object< CScriptSpecialFunctionMP1 > mEntity;
};
CHECK_SIZEOF(CRumbleEffectMP1GOC, 0x500);
