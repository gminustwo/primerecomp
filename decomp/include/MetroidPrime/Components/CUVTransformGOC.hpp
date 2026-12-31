#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrRealActionPayload;

class CUVTransformGOC : public CGameObjectComponent {
public:
  enum EDirection { kD_Forward, kD_Backward }; // the names are guesses

  COMPONENT_CASTS(CUVTransformGOC);

  CUVTransformGOC(SGOComponentInfo& info);
  ~CUVTransformGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_SetTimeAndStart(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetTime(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToEnd(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetAndStop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ToggleDirection(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetDirectionForward(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Start(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetTimeAndStop(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToBeginning(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetDirectionBackward(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  void UpdateTransformTargets(CStateManager& mgr);
  void UpdateThinkStatus();
  void SetRate(CStateManager& mgr, float rate);
  void SetPhaseForSplineTime(CStateManager& mgr, float time);
  void SetPhaseExternal(CStateManager& mgr, float phase);
  void SetTimeExternal(CStateManager& mgr, float time);
  bool ShouldThink() const;
  void SetPhase(CStateManager& mgr, float phase);

private:
  TFrameSignal::slot mThinkSlot;
  rstl::vector< TUniqueId > mTargets;
  EDirection mDirection;
  float mTime;
  bool mRunning;
};
CHECK_SIZEOF(CUVTransformGOC, 0xc0);
