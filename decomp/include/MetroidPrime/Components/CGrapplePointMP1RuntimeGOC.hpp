#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/ScriptObjects/CScriptGrapplePointMP1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CGrappleParametersMP1;

class CGrapplePointMP1RuntimeGOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CGrapplePointMP1RuntimeGOC);

  CGrapplePointMP1RuntimeGOC(SGOComponentInfo& info);
  ~CGrapplePointMP1RuntimeGOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  static TUniqueId CreateGrapplePointGameObject(bool a, CStateManager& mgr, const CTransform4f& xf, const CGrappleParametersMP1& d, TAreaId area);

private:
  rstl::optional_object< CScriptGrapplePointMP1 > mEntity;
};
CHECK_SIZEOF(CGrapplePointMP1RuntimeGOC, 0x380);
