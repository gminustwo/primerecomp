#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Player/EPlayerIndex.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CControllerActionGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CControllerActionGOC);

  CControllerActionGOC(SGOComponentInfo& info);
  ~CControllerActionGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_QueryHeld(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  bool IsHeld(CStateManager& mgr, NPlayerState::EPlayerIndex player) const;

private:
  TFrameSignal::slot mThinkSlot;
  float mReleaseTimer;
  float mRepeatTimer;
  bool mHeld;
  bool mReleased;
};
CHECK_SIZEOF(CControllerActionGOC, 0xc0);
