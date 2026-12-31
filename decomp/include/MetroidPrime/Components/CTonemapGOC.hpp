#pragma once

#include "Kyoto/Graphics/STonemapParams.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CTonemapGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CTonemapGOC);

  CTonemapGOC(SGOComponentInfo& info);
  ~CTonemapGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void RebuildTonemapParams();
  void UpdateTonemapRegistration(CStateManager& mgr, bool active);
  int GetPriority() const;
  const STonemapParams& GetParams() const;
  const STonemapEvalParams& GetEvalParams() const;

private:
  STonemapParams mParams;
  STonemapEvalParams mEvalParams;
};
CHECK_SIZEOF(CTonemapGOC, 0xc0);
