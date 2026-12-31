#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CCommandFrame;
struct SLdrControlCommandSpoof;

class CControlCommandSpooferGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CControlCommandSpooferGOC);

  CControlCommandSpooferGOC(SGOComponentInfo& info);
  ~CControlCommandSpooferGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartSpoofingForeverWithoutLoop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartSpoofingLoop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartSpoofingOneShot(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StopSpoofing(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void StartSpoofing();
  void StopSpoofing();
  void SpoofCommand(CCommandFrame& frame, const SLdrControlCommandSpoof& spoof);
  void SpoofCommandOnStart(CCommandFrame& frame, const SLdrControlCommandSpoof& spoof);
  void SpoofCommandOnStop(CCommandFrame& frame, const SLdrControlCommandSpoof& spoof);

private:
  TFrameSignal::slot mThinkSlot;
  bool x80_;
  bool mLoop;
  bool mForever; // stays at the end of the splines
  bool mSpoofing;
  bool mStarting;
  bool mStopping;
  float mDuration; // of the longest spline
  float mTime;
  float mPreviousTime;
};
CHECK_SIZEOF(CControlCommandSpooferGOC, 0xc0);
