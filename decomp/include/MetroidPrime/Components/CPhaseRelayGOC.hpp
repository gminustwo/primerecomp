#pragma once

#include "MetroidPrime/CPhaseDriverUtil.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IPhaseResponderGOC.hpp"
#include "MetroidPrime/Typedefs/TagCondition/ITagCondition.hpp"
#include "rstl/auto_ptr.hpp"
#include "types.h"

// Passes on how far something has come to the components it is linked to.
class CPhaseRelayGOC final : public IPhaseResponderGOC {
public:
  COMPONENT_CASTS(CPhaseRelayGOC);

  CPhaseRelayGOC(SGOComponentInfo& info);
  ~CPhaseRelayGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator, const CDataEnumValue& tag,
                int index, const TTags& tags) override;
  void SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, const CDataEnumValue& tag, int index,
                           const TTags& tags) override;
  void ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void CachePhaseDrivenObjects(CStateManager& mgr);
  void SetUseExternalTimeOnPhaseDrivenObjects(CStateManager& mgr, bool use);

private:
  bool mExternallyDriven;
  int mIndex;
  CPhaseDriverUtil mPhaseUtil;
  rstl::auto_ptr< ITagCondition > mCondition;
};
CHECK_SIZEOF(CPhaseRelayGOC, 0xc0);
