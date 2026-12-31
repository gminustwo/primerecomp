#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IPhaseResponderGOC.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Fades from the effects of one link to those of another, by a phase or by where the listener is along the object's Z axis.
// The names of the fields are guesses.
class CAudioPluginEffectCrossfadePhaseResponderGOC : public IPhaseResponderGOC {
public:
  COMPONENT_CASTS(CAudioPluginEffectCrossfadePhaseResponderGOC);

  CAudioPluginEffectCrossfadePhaseResponderGOC(SGOComponentInfo& info);
  ~CAudioPluginEffectCrossfadePhaseResponderGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;
  void SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator, const CDataEnumValue& tag,
                int index, const TTags& tags) override;
  void SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, const CDataEnumValue& tag, int index,
                           const TTags& tags) override;
  void ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  void FindLinkedEffects(CStateManager& mgr);
  bool HasLinkedEffects() const;
  void InstallOverrides(CStateManager& mgr);
  void RemoveOverrides(CStateManager& mgr);
  bool ShouldThink() const;
  void SetPhaseInternal(CStateManager& mgr, float phase);

private:
  TFrameSignal::slot mThinkSlot;
  bool mHasOverrides;
  bool mExternallyDriven;
  rstl::vector< TUniqueId > mEffectsTo; // these get louder with the phase
  rstl::vector< TUniqueId > mEffectsFrom;
};
CHECK_SIZEOF(CAudioPluginEffectCrossfadePhaseResponderGOC, 0xc0);
