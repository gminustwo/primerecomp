#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CControllerAnalogShapeActionGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CControllerAnalogShapeActionGOC);

  CControllerAnalogShapeActionGOC(SGOComponentInfo& info);
  ~CControllerAnalogShapeActionGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_QueryPressed(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_QueryReleased(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  bool IsInShape(const CStateManager& mgr) const;

private:
  TFrameSignal::slot mThinkSlot;
  float mTimeLeft; // before it counts as released
  bool mPressed;
};
CHECK_SIZEOF(CControllerAnalogShapeActionGOC, 0xc0);
