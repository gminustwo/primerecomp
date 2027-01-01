#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/Enemies/CMetroidDataMP1.hpp"
#include "MetroidPrime/Enemies/CMetroidMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CMetroidMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CMetroidMP1GOC);

  CMetroidMP1GOC(SGOComponentInfo& info);
  ~CMetroidMP1GOC() override; // inline in the game
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Play(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Alert(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Start(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg);

  static TUniqueId CreateMetroidGameObject(CStateManager& mgr, bool active, TAreaId areaId, const CTransform4f& xf,
                                           float scale, CPatternedMP1::EFlavorType flavor,
                                           const CAnimationParametersMP1& animation, const CPatternedInfoMP1& info,
                                           const CActorParametersMP1& parameters, const CMetroidDataMP1& data,
                                           const IMP1EntityBaseGOC& parent);

private:
  rstl::optional_object< CMetroidMP1 > mEntity;
  // Until the metroid is made, for one that a gamma metroid splits off:
  rstl::optional_object< float > mScale;
  rstl::optional_object< CPatternedMP1::EFlavorType > mFlavor;
  rstl::optional_object< CAnimationParametersMP1 > mAnimation;
  rstl::optional_object< CPatternedInfoMP1 > mPatternedInfo;
  rstl::optional_object< CActorParametersMP1 > mActorParameters;
  rstl::optional_object< CMetroidDataMP1 > mMetroidData;
  rstl::optional_object< TUniqueId > mParentId;
};
CHECK_SIZEOF(CMetroidMP1GOC, 0x1480);
