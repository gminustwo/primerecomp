#pragma once

#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Enemies/CEPGrenadeLauncherDataMP1.hpp"
#include "MetroidPrime/Enemies/CElitePirateGrenadeLauncherMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CElitePirateGrenadeLauncherMP1RuntimeGOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CElitePirateGrenadeLauncherMP1RuntimeGOC);

  CElitePirateGrenadeLauncherMP1RuntimeGOC(SGOComponentInfo& info);
  ~CElitePirateGrenadeLauncherMP1RuntimeGOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  static TUniqueId CreateElitePirateGrenadeLauncherGameObject(
      bool active, CStateManager& mgr, TAreaId area, const CTransform4f& xf, const CAnimResMPT& animRes,
      const CHealthInfoMP1& health, const CDamageVulnerabilityMP1& vulnerability, const CActorParametersMP1& params,
      TUniqueId parentId, const CEPGrenadeLauncherDataMP1& data, float explodePlayerDistance);

private:
  rstl::optional_object< CElitePirateGrenadeLauncherMP1 > mEntity;
  CAnimResMPT mAnimRes; // from here on: what the entity is made with
  CHealthInfoMP1 mHealth;
  CDamageVulnerabilityMP1 mVulnerability;
  CActorParametersMP1 mParams;
  TUniqueId mParentId;
  CEPGrenadeLauncherDataMP1 mData;
  float mExplodePlayerDistance;
};
CHECK_SIZEOF(CElitePirateGrenadeLauncherMP1RuntimeGOC, 0xa00);
