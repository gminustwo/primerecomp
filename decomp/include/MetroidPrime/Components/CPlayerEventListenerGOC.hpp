#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "types.h"

class CDataEnumValue;

// // Tells what happens to the player: the events that its connections ask for.
class CPlayerEventListenerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CPlayerEventListenerGOC);

  CPlayerEventListenerGOC(SGOComponentInfo& info);
  ~CPlayerEventListenerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

public: // the lists of the objects name it
  rstl::intrusive_list_hook< CPlayerEventListenerGOC, 0, true > mLinkPlayerEventListener;

  void OnPlayerEvent(CStateManager& mgr, const CDataEnumValue& event, const NScriptMsg::SOriginator& originator);
};
CHECK_SIZEOF(CPlayerEventListenerGOC, 0x80);
