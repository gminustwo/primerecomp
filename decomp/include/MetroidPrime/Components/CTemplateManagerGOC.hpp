#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// The entities of a template: they are active while this one is.
class CTemplateManagerGOC : public CGameObjectComponent {
public:
  CTemplateManagerGOC(SGOComponentInfo& info);
  ~CTemplateManagerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;

  TUniqueId GetFirstEntityWithFlag(CStateManager& mgr, CEntityGOC::EEntityFlag flag) const;
  void GetAllEntitiesWithFlag(CStateManager& mgr, CEntityGOC::EEntityFlag flag, rstl::vector< TUniqueId >& out) const;
};
CHECK_SIZEOF(CTemplateManagerGOC, 0x40);
