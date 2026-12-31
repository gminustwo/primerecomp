#pragma once

#include "Kyoto/Audio/CAudioManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CPhaseDriverUtil.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// Turns how loud something is into a phase: audio busses, or an effect that it is linked to. The names of the fields are
// guesses.
class CSoundLevelMeterPhaseDriverGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CSoundLevelMeterPhaseDriverGOC);

  CSoundLevelMeterPhaseDriverGOC(SGOComponentInfo& info);
  ~CSoundLevelMeterPhaseDriverGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  void ComputeAudioBuses();
  void RebuildPhaseUtil(CStateManager& mgr);
  void RebuildSoundLevelSource(CStateManager& mgr);
  void RegisterListener();
  void UpdatePhaseResponders(CStateManager& mgr);
  void UpdateThinkHandle();
  void UnregisterListener();
  uint GetListenerId() const;

private:
  TFrameSignal::slot mThinkSlot;
  rstl::single_ptr< CPhaseDriverUtil > mPhaseUtil;
  CAudioManager::TBusses mBusses;
  TUniqueId mSource;
  float mPhase;
  float mHoldTime; // until it may fall
};
CHECK_SIZEOF(CSoundLevelMeterPhaseDriverGOC, 0xc0);
