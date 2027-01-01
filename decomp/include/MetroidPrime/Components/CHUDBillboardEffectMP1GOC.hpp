#pragma once

#include "Kyoto/Math/CColor4f.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/ScriptObjects/CHUDBillboardEffectMP1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CHUDBillboardEffectMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CHUDBillboardEffectMP1GOC);

  CHUDBillboardEffectMP1GOC(SGOComponentInfo& info, const rstl::optional_object< TToken< CGenDescription > >& particle,
                            const rstl::optional_object< TToken< CElectricDescription > >& electric,
                            const rstl::optional_object< TToken< CParticleElectric2Description > >& electric2,
                            const CColor4f& color, CHUDBillboardEffectMP1::EScaleType scaleType);
  ~CHUDBillboardEffectMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  static TUniqueId
  CreateHUDBillboardEffect(CStateManager& mgr, const rstl::optional_object< TToken< CGenDescription > >& particle,
                           const rstl::optional_object< TToken< CElectricDescription > >& electric,
                           const rstl::optional_object< TToken< CParticleElectric2Description > >& electric2,
                           const CColor4f& color, CHUDBillboardEffectMP1::EScaleType scaleType);

private:
  rstl::optional_object< CHUDBillboardEffectMP1 > mEntity;
  rstl::optional_object< TToken< CGenDescription > > mParticle;
  rstl::optional_object< TToken< CElectricDescription > > mElectric;
  rstl::optional_object< TToken< CParticleElectric2Description > > mElectric2;
  CColor4f mColor;
  CHUDBillboardEffectMP1::EScaleType mScaleType;
};
