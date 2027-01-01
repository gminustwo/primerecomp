#pragma once

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAxalAudioBusCommands.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

// Sets something on audio busses from when it is told to until it is told otherwise. The names of the fields are guesses.
class CAudioBusControllerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAudioBusControllerGOC);

  CAudioBusControllerGOC(SGOComponentInfo& info);
  ~CAudioBusControllerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ForceStopSounds(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ApplySettings(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ForceStopSoundsForPlayerRespawn(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RemoveSettings(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void UpdateCommandForLinks(CStateManager& mgr);
  void ApplySettings(const CStateManager& mgr);
  void UnapplySettings(const CStateManager& mgr);
  void StartThinking(const CStateManager& mgr);
  void LazyInitBusesAffectedBySolo();
  void ForceStopSounds(NAudioManager::EReasonForStoppingSounds reason);
  void ApplySolo();
  void UnapplySolo();

private:
  TFrameSignal::slot mThinkSlot;
  NAxal::SAudioBusCommand mCommand;
  CAudioManager::TBusses mSoloBusses;
  float mTime; // since the settings came or went
  bool mApplied;
  bool mWanted;
  bool mHasCommand;
};
CHECK_SIZEOF(CAudioBusControllerGOC, 0x140);
