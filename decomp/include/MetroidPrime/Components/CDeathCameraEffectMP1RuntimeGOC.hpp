#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/Enemies/CFireFleaMP1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CDeathCameraEffectMP1RuntimeGOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CDeathCameraEffectMP1RuntimeGOC);

  CDeathCameraEffectMP1RuntimeGOC(SGOComponentInfo& info);
  ~CDeathCameraEffectMP1RuntimeGOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  static TUniqueId CreateDeathCameraEffectGameObject(bool active, CStateManager& mgr, TAreaId area);

private:
  rstl::optional_object< CFireFleaMP1::CDeathCameraEffectMP1 > mEntity;
};
CHECK_SIZEOF(CDeathCameraEffectMP1RuntimeGOC, 0x340);
