#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CAddActorEntityFlagGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAddActorEntityFlagGOC);

  CAddActorEntityFlagGOC(SGOComponentInfo& info);
  ~CAddActorEntityFlagGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CAddActorEntityFlagGOC, 0x40);
