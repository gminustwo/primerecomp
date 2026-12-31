#pragma once

#include "MetroidPrime/Cameras/CAnimatedCameraMP1.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CAnimatedCameraMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CAnimatedCameraMP1GOC);

  CAnimatedCameraMP1GOC(SGOComponentInfo& info);
  ~CAnimatedCameraMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg);

  // For the connections that wait for that event of the animation; the event is a name's hash.
  void SendAnimationScriptEvent(CStateManager& mgr, uint event);

private:
  rstl::optional_object< CAnimatedCameraMP1 > mEntity;
};
CHECK_SIZEOF(CAnimatedCameraMP1GOC, 0x8c0);
