#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class IScriptCondition;

namespace NConditionGOC {
enum EConditionEntity { kCE_Linked, kCE_Player, kCE_Sender, kCE_Originator };
} // namespace NConditionGOC

// Tells whether all its conditions hold for one object, some of them compared with another one.
class CConditionGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CConditionGOC);

  CConditionGOC(SGOComponentInfo& info);
  ~CConditionGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Query(CStateManager& mgr, const CScriptMsg& msg);

private:
  const CEntityGOC* FindConditionEntity(const CStateManager& mgr, NConditionGOC::EConditionEntity which,
                                        NScriptMsg::EScriptLink link, const CScriptMsg& msg) const;
  bool EvaluateConditions(CStateManager& mgr, const CEntityGOC& entity, const CEntityGOC* other);

  rstl::vector< rstl::auto_ptr< IScriptCondition > > mConditions;
};
CHECK_SIZEOF(CConditionGOC, 0x80);
