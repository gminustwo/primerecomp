#pragma once

#include "MetroidPrime/CRealValueDriverUtil.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IRealValueResponderGOC.hpp"
#include "MetroidPrime/Typedefs/TagCondition/ITagCondition.hpp"
#include "rstl/auto_ptr.hpp"
#include "types.h"

// Passes numbers on to those it is linked to, if their tags are the right ones.
class CRealValueRelayGOC final : public IRealValueResponderGOC {
public:
  COMPONENT_CASTS(CRealValueRelayGOC);

  CRealValueRelayGOC(SGOComponentInfo& info);
  ~CRealValueRelayGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void SetRealValue(CStateManager& mgr, float value, const NScriptMsg::SOriginator& originator, int index,
                    const TTags& tags) override;
  void SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, int index, const TTags& tags) override;
  void ResetRealValue(CStateManager& mgr, const TTags& tags) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void CacheDrivenObjects(CStateManager& mgr);
  void SetUseExternalTimeOnDrivenObjects(CStateManager& mgr, bool use);

private:
  bool mExternallyDriven;
  int mIndex;
  CRealValueDriverUtil mDriver;
  rstl::auto_ptr< ITagCondition > mCondition;
};
CHECK_SIZEOF(CRealValueRelayGOC, 0x80);
