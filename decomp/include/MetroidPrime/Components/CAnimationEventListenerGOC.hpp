#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CAnimScriptNotify;

class CAnimationEventListenerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAnimationEventListenerGOC);

  CAnimationEventListenerGOC(SGOComponentInfo& info);
  ~CAnimationEventListenerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  static void OnScriptEvent(void* self, const CAnimScriptNotify& notify);
  void OnScriptEventExternal(const CAnimScriptNotify& notify);

};
CHECK_SIZEOF(CAnimationEventListenerGOC, 0x40);
