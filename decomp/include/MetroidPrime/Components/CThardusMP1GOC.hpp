#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Enemies/CThardusMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CThardusMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CThardusMP1GOC);

  CThardusMP1GOC(SGOComponentInfo& info);
  ~CThardusMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToMax(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Play(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Action(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Open(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Follow(CStateManager& mgr, const CScriptMsg& msg);

  // What the boss tells the objects of the level.
  void StartedCombat(const CStateManager& mgr);
  void RollingChanged(const CStateManager& mgr, bool rolling);
  void BigThermalFlashChanged(const CStateManager& mgr, bool flashing);
  void SummonIceStormChanged(const CStateManager& mgr, bool summoning);
  void UnsummonIceStormChanged(const CStateManager& mgr, bool unsummoning);

private:
  rstl::optional_object< CThardusMP1 > mEntity;
};
CHECK_SIZEOF(CThardusMP1GOC, 0xf80);
