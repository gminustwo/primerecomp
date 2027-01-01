#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CLoadUnitControllerGOC;

class CDynamicLoadManagerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CDynamicLoadManagerGOC);

  CDynamicLoadManagerGOC(SGOComponentInfo& info);
  ~CDynamicLoadManagerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void StartLoad(CStateManager& mgr, const char* name);
  CLoadUnitControllerGOC* LoadUnitController(CStateManager& mgr, const char* name);
  void StartUnload(CStateManager& mgr, const char* name);
  void NotifyLoadFinished(CStateManager& mgr, CLoadUnitControllerGOC& loadUnitControllerGOC);
  void NotifyUnloadFinished(CStateManager& mgr, CLoadUnitControllerGOC& loadUnitControllerGOC);

private:
  rstl::vector< TUniqueId > mLoadUnits; // their controllers
};
CHECK_SIZEOF(CDynamicLoadManagerGOC, 0x80);
