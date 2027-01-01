#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/ScriptObjects/CDamageEffectMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CAABox;
class CDamageInfoMP1;
class CGenDescription;
class CMayaSpline;

class CDamageEffectMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CDamageEffectMP1GOC);

  CDamageEffectMP1GOC(SGOComponentInfo& info);
  ~CDamageEffectMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  // A new entity with a cloud that hurts. The names are Prime 1's CFire's.
  static TUniqueId CreateDamageEffectGameObject(
      CStateManager& mgr, const TToken< CGenDescription >& effect, const CMayaSpline& spline, TUniqueId owner,
      TAreaId areaId, const CTransform4f& xf, const CDamageInfoMP1& damage, const CAABox& box, float timeScale,
      const CVector3f& scale, bool visorSteam, float visorAlpha, CObjectId visorEffect, float visorFadeIn,
      float visorFadeOut, bool inCombat, bool inThermal, bool inXRay);

private:
  rstl::optional_object< CDamageEffectMP1 > mEntity;
};
CHECK_SIZEOF(CDamageEffectMP1GOC, 0x480);
