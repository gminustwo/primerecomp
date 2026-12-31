#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CPhaseDriverUtil.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CConvergence;
class CPathControlGOC;
class CSphereShapeData;
class CTouchableTriggerGOC;

// How far something is into a trigger, along a path or in a box moves what is linked to it.
class CTriggerProgressionVolumeGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CTriggerProgressionVolumeGOC);

  CTriggerProgressionVolumeGOC(SGOComponentInfo& info);
  ~CTriggerProgressionVolumeGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  void UpdateThinkStatus();
  void RebuildFromScriptData(CStateManager& mgr);
  const CTouchableTriggerGOC* GetTouchableTrigger(const CStateManager& mgr) const;
  float GetProgressionPhase(const CStateManager& mgr, const CEntityGOC& entityGOC) const;
  void UpdatePhase(float dt);
  void ApplyProgressionPhase(CStateManager& mgr, float phase);
  void SetupConvergenceIfNeeded(CStateManager& mgr);
  void ValidateTriggerPrimitive(const CStateManager& mgr);
  const CSphereShapeData* GetSpherePrimitive(const CStateManager& mgr) const;
  const CPathControlGOC* GetPathControl(const CStateManager& mgr) const;

private:
  TFrameSignal::slot mThinkSlot;
  // The names from here on are guesses.
  TUniqueId mPathControlId;
  TUniqueId mTriggerId;
  float mPhase;
  float mTargetPhase;
  rstl::single_ptr< CConvergence > mConvergence;
  CPhaseDriverUtil mPhaseUtil;
  bool mMoving;
};
CHECK_SIZEOF(CTriggerProgressionVolumeGOC, 0x100);
