#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CAudioObstructionOcclusionOverrideGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAudioObstructionOcclusionOverrideGOC);

  CAudioObstructionOcclusionOverrideGOC(SGOComponentInfo& info);
  ~CAudioObstructionOcclusionOverrideGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void Apply();
  void Remove();

private:
  bool mObstructionDisabled;
  bool mOcclusionDisabled;
};
CHECK_SIZEOF(CAudioObstructionOcclusionOverrideGOC, 0x80);
