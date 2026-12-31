#pragma once

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Enemies/CBouncyGrenadeMP1.hpp"
#include "MetroidPrime/Enemies/CEPGrenadeLauncherDataMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CBouncyGrenadeMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CBouncyGrenadeMP1GOC);

  CBouncyGrenadeMP1GOC(SGOComponentInfo& info);
  ~CBouncyGrenadeMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  static void CreateBouncyGrenade(bool active, CStateManager& mgr, TAreaId area, const CTransform4f& xf,
                                  const CModelDataMP1& model, const CActorParametersMP1& params, TUniqueId parentId,
                                  float velocity, const CBouncyGrenadeDataMP1& data, float explodePlayerDistance);

private:
  rstl::optional_object< CBouncyGrenadeMP1 > mEntity;
  rstl::optional_object< CModelDataMP1 > mModel; // from here on: what the entity is made with
  CActorParametersMP1 mParams;
  TUniqueId mParentId;
  float mVelocity;
  CBouncyGrenadeDataMP1 mData;
  float mExplodePlayerDistance;
};
CHECK_SIZEOF(CBouncyGrenadeMP1GOC, 0x880);
