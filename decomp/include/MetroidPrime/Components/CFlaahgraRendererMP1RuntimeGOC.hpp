#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Enemies/CFlaahgraRendererMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CFlaahgraRendererMP1RuntimeGOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CFlaahgraRendererMP1RuntimeGOC);

  CFlaahgraRendererMP1RuntimeGOC(SGOComponentInfo& info);
  ~CFlaahgraRendererMP1RuntimeGOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  static TUniqueId CreateFlaahgraRendererMP1GameObject(bool active, CStateManager& mgr, TUniqueId owner,
                                                       TAreaId areaId, const CTransform4f& xf);

private:
  rstl::optional_object< CFlaahgraRendererMP1 > mEntity;
};
CHECK_SIZEOF(CFlaahgraRendererMP1RuntimeGOC, 0x340);
