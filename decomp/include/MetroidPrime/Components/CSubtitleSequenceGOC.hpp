#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CUIRelayGOC;

class CSubtitleSequenceGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CSubtitleSequenceGOC);

  CSubtitleSequenceGOC(SGOComponentInfo& info);
  ~CSubtitleSequenceGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_NextSubtitle(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ClearSubtitle(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void ShowSubtitle(CStateManager& mgr, int i);
  void HideSubtitle(CStateManager& mgr);
  CUIRelayGOC* UIProxyRelay(CStateManager& mgr);

private:
  TUniqueId mRelayId;
  int mIndex; // -1 before the first one
};
CHECK_SIZEOF(CSubtitleSequenceGOC, 0x80);
