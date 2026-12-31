#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IPhaseResponderGOC.hpp"
#include "MetroidPrime/Typedefs/PhaseCombinatorOperation/IPhaseCombinatorOperation.hpp"
#include "rstl/auto_ptr.hpp"
#include "types.h"

// Makes one phase out of several, which come with different tags, and passes it on to phase relays.
class CPhaseCombinatorGOC final : public IPhaseResponderGOC {
public:
  COMPONENT_CASTS(CPhaseCombinatorGOC);

  CPhaseCombinatorGOC(SGOComponentInfo& info);
  ~CPhaseCombinatorGOC() override;
  EGOComponentType GetComponentType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;
  void SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator, const CDataEnumValue& tag,
                int index, const TTags& tags) override;
  void SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, const CDataEnumValue& tag, int index,
                           const TTags& tags) override;
  void ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void InitializeOperation();
  void SetExternallyDriven_Linked(CStateManager& mgr, EExternallyDriven driven) const;
  NPhaseCombinator::SPhaseData* PhaseDataForTags(const TTags& tags);
  void PropagatePhase(CStateManager& mgr) const;
  float CombinePhases() const;
  const NPhaseCombinator::SPhaseData* GetPhaseDataForTags(const TTags& tags) const;

private:
  typedef rstl::vector< NPhaseCombinator::SPhaseData > TPhases;

  TPhases mPhases;
  rstl::auto_ptr< IPhaseCombinatorOperation > mOperation;
};
CHECK_SIZEOF(CPhaseCombinatorGOC, 0x80);
