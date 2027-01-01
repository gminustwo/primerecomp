#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

// // Sends one of ten messages each time it is told to, in the order of its lists.
class CPlaylistGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CPlaylistGOC);

  CPlaylistGOC(SGOComponentInfo& info);
  ~CPlaylistGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_EnableEvents(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SelectFirstGroup(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_PlayAction(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableMirror(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SelectNextAction(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableEvents(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SelectNextGroup(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SelectFirstAction(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableMirror(CStateManager& mgr, const CScriptMsg& msg);

  void IncrementAction(CStateManager& mgr);

  void IncrementGroup(CStateManager& mgr);

private:
  int mGroup;
  int mAction;    // of the group
  bool mMirrored; // the last message for the first, and so on
  bool mEventsEnabled;
};
CHECK_SIZEOF(CPlaylistGOC, 0x80);
