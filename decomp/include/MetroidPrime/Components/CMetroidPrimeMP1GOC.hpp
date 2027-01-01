#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Enemies/CMetroidPrimeMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CTransform4f;

class CMetroidPrimeMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CMetroidPrimeMP1GOC);

  CMetroidPrimeMP1GOC(SGOComponentInfo& info);
  ~CMetroidPrimeMP1GOC() override; // inline in the game
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  static TUniqueId CreateMetroidPrimeGameObject(CStateManager& mgr, bool active, TAreaId areaId, const CTransform4f& xf,
                                                const CVector3f& scale, const CMetroidPrimeDataMP1& data);

private:
  rstl::optional_object< CMetroidPrimeMP1 > mEntity;
  rstl::optional_object< CMetroidPrimeDataMP1 > mData; // until the boss is made
  rstl::optional_object< CVector3f > mScale;
};
CHECK_SIZEOF(CMetroidPrimeMP1GOC, 0x3440);
