#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

// Lets the picture fade to a color, all but the objects of a render group.
class CLevelDarkenerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CLevelDarkenerGOC);

  CLevelDarkenerGOC(SGOComponentInfo& info);
  ~CLevelDarkenerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void SetDarkenAmountExternal(CStateManager& mgr, float amount);
  void SetDarkenerEnabled(CStateManager& mgr, bool enable);

private:
  TFrameSignal::slot mThinkSlot;
  float mRate; // per second
  float mAmount;
  float mTarget;
  bool mChanging;
  bool mDarkening;
};
CHECK_SIZEOF(CLevelDarkenerGOC, 0xc0);
