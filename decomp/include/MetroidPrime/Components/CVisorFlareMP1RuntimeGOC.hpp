#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/ScriptObjects/CScriptVisorFlareMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CFlareDefMP1;
class CVisorFlareMP1;

class CVisorFlareMP1RuntimeGOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CVisorFlareMP1RuntimeGOC);

  CVisorFlareMP1RuntimeGOC(SGOComponentInfo& info);
  ~CVisorFlareMP1RuntimeGOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  static TUniqueId CreateVisorFlareGameObject(bool a, CStateManager& mgr, TAreaId area, const CTransform4f& xf, CVisorFlareMP1::EBlendMode e, bool f, float g, float h, float i, CVisorFlareMP1::EThermalMode j, CVisorFlareMP1::ECombatMode k, const rstl::vector< CVisorFlareMP1::CFlareDefMP1 >& l);

private:
  rstl::optional_object< CScriptVisorFlareMP1 > mEntity;
};
CHECK_SIZEOF(CVisorFlareMP1RuntimeGOC, 0x380);
