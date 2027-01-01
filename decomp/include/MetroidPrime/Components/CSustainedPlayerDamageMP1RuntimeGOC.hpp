#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/ScriptObjects/CSustainedPlayerDamageMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CDamageInfoMP1;

class CSustainedPlayerDamageMP1RuntimeGOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CSustainedPlayerDamageMP1RuntimeGOC);

  CSustainedPlayerDamageMP1RuntimeGOC(SGOComponentInfo& info);
  ~CSustainedPlayerDamageMP1RuntimeGOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  static TUniqueId CreateSustainedPlayerDamageGameObject(bool active, CStateManager& mgr, const CDamageInfoMP1& damage,
                                                         float duration);

private:
  rstl::optional_object< CSustainedPlayerDamageMP1 > mEntity;
};
CHECK_SIZEOF(CSustainedPlayerDamageMP1RuntimeGOC, 0x180);
