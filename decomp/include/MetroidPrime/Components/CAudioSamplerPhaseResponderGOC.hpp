#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IPhaseResponderGOC.hpp"
#include "types.h"

// Sets a sampler's pitch and volume by a phase. The names of the fields are guesses.
class CAudioSamplerPhaseResponderGOC : public IPhaseResponderGOC {
public:
  COMPONENT_CASTS(CAudioSamplerPhaseResponderGOC);

  CAudioSamplerPhaseResponderGOC(SGOComponentInfo& info);
  ~CAudioSamplerPhaseResponderGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator, const CDataEnumValue& tag,
                int index, const TTags& tags) override;
  void SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, const CDataEnumValue& tag, int index,
                           const TTags& tags) override;
  void ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);



private:
  void FindSampler(CStateManager& mgr); // always inlined; the name is a guess

  bool mHasCurves;
  TUniqueId mSampler;
};
CHECK_SIZEOF(CAudioSamplerPhaseResponderGOC, 0x80);
