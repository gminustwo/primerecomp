#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CAABox;

class COcclusionGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(COcclusionGOC);

  COcclusionGOC(SGOComponentInfo& info);
  ~COcclusionGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  bool IsVisible(const CStateManager& mgr) const;
  void UpdateOcclusionQueryState(CStateManager& mgr, bool visible);
  void UpdateOcclusionQueryBounds(CStateManager& mgr, const CAABox& bounds);

private:
  int x40_;
};
CHECK_SIZEOF(COcclusionGOC, 0x80);
