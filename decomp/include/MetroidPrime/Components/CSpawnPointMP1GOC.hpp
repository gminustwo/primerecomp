#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/ScriptObjects/CScriptSpawnPointMP1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CSpawnPointMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CSpawnPointMP1GOC);

  CSpawnPointMP1GOC(SGOComponentInfo& info);
  ~CSpawnPointMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  void* TypesMatch(int type) const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg);

  CScriptSpawnPointMP1* SpawnPointMP1();

  const CScriptSpawnPointMP1* GetSpawnPointMP1() const;

private:
  rstl::optional_object< CScriptSpawnPointMP1 > mEntity;
};
CHECK_SIZEOF(CSpawnPointMP1GOC, 0x200);
