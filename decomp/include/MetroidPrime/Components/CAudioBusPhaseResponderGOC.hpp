#pragma once

#include "Kyoto/Audio/CAudioManager.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IPhaseResponderGOC.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Changes audio busses by a phase. The names of the fields are guesses.
class CAudioBusPhaseResponderGOC : public IPhaseResponderGOC {
public:
  COMPONENT_CASTS(CAudioBusPhaseResponderGOC);

  CAudioBusPhaseResponderGOC(SGOComponentInfo& info);
  ~CAudioBusPhaseResponderGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;
  void SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator, const CDataEnumValue& tag,
                int index, const TTags& tags) override;
  void SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, const CDataEnumValue& tag, int index,
                           const TTags& tags) override;
  void ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) override;

  void OnAction_ArmSampling(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Enable(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Disable(CStateManager& mgr, const CScriptMsg& msg);

  void LoadAudioBusSets();
  void InstallOverrides();
  void RemoveOverrides();
  void UpdatePhase(float phase);

private:
  bool mInstalled;
  bool mEnabled;
  bool mArmed; // for the one phase that counts
  float mPhase;
  rstl::vector< CAudioManager::TBusses > mBusses; // what each of the settings reaches
  rstl::vector< CAudioManager::TBusses > mOwnBusses;
};
CHECK_SIZEOF(CAudioBusPhaseResponderGOC, 0x80);
