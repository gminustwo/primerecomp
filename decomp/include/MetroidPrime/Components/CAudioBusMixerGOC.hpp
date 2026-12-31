#pragma once

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAxalAudioBusCommands.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Sets something else on each of several audio busses. The names of the fields are guesses.
class CAudioBusMixerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAudioBusMixerGOC);

  CAudioBusMixerGOC(SGOComponentInfo& info);
  ~CAudioBusMixerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_ApplySettings(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RemoveSettings(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  void ApplySettings(const CStateManager& mgr);
  void UnapplySettings(const CStateManager& mgr);
  void StartThinking(const CStateManager& mgr);
  void LazyInitCommandVector();

private:
  TFrameSignal::slot mThinkSlot;
  rstl::vector< NAxal::SAudioBusCommand > mCommands;
  CAudioManager::TBusses mSoloBusses;
  float mTime; // since the settings came or went
  bool mApplied;
};
CHECK_SIZEOF(CAudioBusMixerGOC, 0xc0);
