#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "types.h"

class CDockDoorGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CDockDoorGOC);

  CDockDoorGOC(SGOComponentInfo& info);
  ~CDockDoorGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_CloseAttachedDoor(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UnlockAttachedDoor(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_OpenAttachedDoor(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_LockAttachedDoor(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ReadyAttachedDoor(CStateManager& mgr, const CScriptMsg& msg);

  // The game inlines it; the name is a guess.
  inline bool IsAttachedDoorOpen() const { return mAttachedDoorOpen; }

private:
  void SendScriptEventFromAllAttachedDoors(CStateManager& mgr, NScriptMsg::EScriptEvent event,
                                           const NScriptMsg::SOriginator& originator);

  TUniqueId mDock;
  bool mAttachedDoorOpen;

public: // the lists of the objects name it
  rstl::intrusive_list_hook< CDockDoorGOC, 0, true > mLinkDockDoor;
};
CHECK_SIZEOF(CDockDoorGOC, 0x80);
