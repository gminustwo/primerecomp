#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

struct SLdrDockMessagePayload;

// One end of the way from one room to the next. The other end is another area's object.
class CDockGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CDockGOC);

  CDockGOC(SGOComponentInfo& info);
  ~CDockGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_NotifyDockEntered(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SendMessageToAttached(CStateManager& mgr, const CScriptMsg& msg, const SLdrDockMessagePayload& payload);
  void OnAction_NotifyDockExited(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ForceReloadAttached(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_TeleportPlayerToAttached(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  void OnAttachedAreaLoaded(CStateManager& mgr);
  void OnAttachedAreaUnloaded(CStateManager& mgr);
  void OnForceReloadArea(CStateManager& mgr) const;

  // The other end; null while its area isn't there.
  CDockGOC* PairedDock(CStateManager& mgr) const;
  const CDockGOC* GetPairedDock(const CStateManager& mgr) const;
  const CEntityGOC* GetPairedDockEntity(const CStateManager& mgr) const;

  void GetDockObjects(rstl::vector< TUniqueId >& objects, const CStateManager& mgr) const;

private:
  // The name is a guess.
  inline void UpdateThink() { mThinkSlot.SetActive(IsReallyActive() && mWaitingForPair); }

  TFrameSignal::slot mThinkSlot;
  bool mWaitingForPair; // the other end hasn't been told that this one is there
  bool x81_;
};
CHECK_SIZEOF(CDockGOC, 0xc0);
