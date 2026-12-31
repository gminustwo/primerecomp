#pragma once

#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Enemies/CDestroyableRockMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CDestroyableRockMP1RuntimeGOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CDestroyableRockMP1RuntimeGOC);

  CDestroyableRockMP1RuntimeGOC(SGOComponentInfo& info);
  ~CDestroyableRockMP1RuntimeGOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  static TUniqueId CreateDestroyableRockGameObject(
      bool active, CStateManager& mgr, const rstl::string& joint, TAreaId areaId, const CTransform4f& xf,
      const CModelDataMP1& model, float mass, const CHealthInfoMP1& health,
      const CDamageVulnerabilityMP1& vulnerability, const CMaterialListMP1& material, CObjectId stateMachine,
      const CActorParametersMP1& params, const CModelDataMP1& phazonModel, CDestroyableRockMP1::EOnThardus onThardus);

private:
  rstl::optional_object< CDestroyableRockMP1 > mEntity;
  rstl::optional_object< CModelDataMP1 > mModel; // from here on: what the entity is made with
  float mMass;
  CHealthInfoMP1 mHealth;
  CDamageVulnerabilityMP1 mVulnerability;
  CMaterialListMP1 mMaterial;
  CObjectId mStateMachine;
  CActorParametersMP1 mParams;
  rstl::optional_object< CModelDataMP1 > mPhazonModel;
  CDestroyableRockMP1::EOnThardus mOnThardus;
  rstl::string mJoint;
};
CHECK_SIZEOF(CDestroyableRockMP1RuntimeGOC, 0x980);
