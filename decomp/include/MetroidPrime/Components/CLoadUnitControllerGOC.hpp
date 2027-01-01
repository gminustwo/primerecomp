#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CDynamicLoadManagerGOC;

class CLoadUnitControllerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CLoadUnitControllerGOC);

  CLoadUnitControllerGOC(SGOComponentInfo& info);
  ~CLoadUnitControllerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void StartLoad();
  void StartUnload();
  void NotifyLoadFinished(CStateManager& mgr);
  void NotifyUnloadFinished(CStateManager& mgr);

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Load(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Unload(CStateManager& mgr, const CScriptMsg& msg);

  inline void SetDynamicLoadManagerId(TUniqueId id) { x40_ = id; } // the game inlines it; the name is a guess

private:
  void StartLoadAfterMessagesPumped(CStateManager& mgr);
  void StartUnloadAfterMessagesPumped(CStateManager& mgr);
  CDynamicLoadManagerGOC* DynamicLoadManager(CStateManager& mgr);

  TUniqueId x40_;
};
CHECK_SIZEOF(CLoadUnitControllerGOC, 0x80);
