#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

// // Says where particles get their light from.
class CLightHintGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CLightHintGOC);

  CLightHintGOC(SGOComponentInfo& info);
  ~CLightHintGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Register(CStateManager& mgr);

  void Unregister(CStateManager& mgr);
};
CHECK_SIZEOF(CLightHintGOC, 0x40);
