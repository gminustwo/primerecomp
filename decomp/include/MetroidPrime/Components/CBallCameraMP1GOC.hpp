#pragma once

#include "MetroidPrime/Cameras/CBallCameraMP1.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CBallCameraMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CBallCameraMP1GOC);

  CBallCameraMP1GOC(SGOComponentInfo& info);
  ~CBallCameraMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  static void CreateGlobalBallCameraGameObject(CStateManager& mgr, const CTransform4f& xf);

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

private:
  rstl::optional_object< CBallCameraMP1 > mEntity;
};
CHECK_SIZEOF(CBallCameraMP1GOC, 0x740);
