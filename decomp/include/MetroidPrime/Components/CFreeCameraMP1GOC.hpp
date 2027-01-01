#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "types.h"

class CFreeCameraMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CFreeCameraMP1GOC);

  CFreeCameraMP1GOC(SGOComponentInfo& info);
  ~CFreeCameraMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  static void CreateGlobalFreeCameraGameObject(CStateManager& mgr, const CTransform4f& xf);

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CFreeCameraMP1GOC, 0x100);
