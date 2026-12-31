#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

// Moves its object with the stick, as the camera (or another object) sees it, and turns it the way it goes.
class CControllerAnalogMovementGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CControllerAnalogMovementGOC);

  CControllerAnalogMovementGOC(SGOComponentInfo& info);
  ~CControllerAnalogMovementGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_UseOverrideCurves1(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UseOverrideCurves9(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableDownCommand(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UseDefaultCurves(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UseOverrideCurves0(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UseOverrideCurves8(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UseOverrideCurves4(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UseOverrideCurves3(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableLeftCommand(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableDownCommand(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableRightCommand(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UseOverrideCurves7(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableUpCommand(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UseOverrideCurves2(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableRightCommand(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UseOverrideCurves6(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableUpCommand(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableLeftCommand(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UseOverrideCurves5(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void RebuildScriptDataCache(CStateManager& mgr);
  void SetOverrideCurvesIndex(int index);

private:
  TFrameSignal::slot mThinkSlot;
  TUniqueId mViewpointId; // directions are seen from there; the camera without one
  CVector3f mVelocity;
  bool mRightDisabled;
  bool mLeftDisabled;
  bool mUpDisabled;
  bool mDownDisabled;
  int mOverrideCurvesIndex; // -1: the usual ones
};
CHECK_SIZEOF(CControllerAnalogMovementGOC, 0xc0);
