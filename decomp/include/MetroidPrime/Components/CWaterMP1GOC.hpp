#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

struct SWaterTransitionState;

class CWaterMP1GOC : public IMP1EntityBaseGOC {
public:
  // Whose settings the current follows.
  enum EFlowOverrideType { kFOT_None, kFOT_Morphing, kFOT_Morphed }; // the names are guesses

  COMPONENT_CASTS(CWaterMP1GOC);

  CWaterMP1GOC(SGOComponentInfo& info);
  ~CWaterMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void SetFlowOverride(CStateManager& mgr, EFlowOverrideType type);
  SWaterTransitionState GetWaterSurfaceTransitionState(const CStateManager& mgr) const;
  void SetWaterSurfaceTransitionState(CStateManager& mgr, const SWaterTransitionState& state);

  void OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Next(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Follow(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Action(CStateManager& mgr, const CScriptMsg& msg);

private:
  rstl::optional_object< CScriptWaterMP1 > mEntity;
};
CHECK_SIZEOF(CWaterMP1GOC, 0x700);
