#pragma once

#include "Collision/COBBox.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CTimePlaybackManager.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IPhaseResponderGOC.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

// A box that takes away from the sounds behind it, more when it is closed. The names of the fields are guesses.
class CAudioOcclusionVolumeGOC : public IPhaseResponderGOC {
public:
  COMPONENT_CASTS(CAudioOcclusionVolumeGOC);

  CAudioOcclusionVolumeGOC(SGOComponentInfo& info);
  ~CAudioOcclusionVolumeGOC() override;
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

  void OnAction_Open(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Close(CStateManager& mgr, const CScriptMsg& msg);

  void ComputeBounds(const CEntityGOC& entity);
  void Think(CStateManager& mgr, float dt);

  void RemoveOcclusionVolume();
  void InitOcclusionVolume(CStateManager& mgr);
  void UpdateThinkStatus();
  void UpdateOcclusionVolume();
  void Open(CStateManager& mgr);
  void Close(CStateManager& mgr);
  void ForceClose(CStateManager& mgr);
  void ForceOpen(CStateManager& mgr);
  float GetOcclusionFactor() const;
  void AddOcclusionVolume();

private:
  void SetInitialState(CStateManager& mgr); // always inlined; the name is a guess

  TFrameSignal::slot mThinkSlot;
  TTransformSignal::slot mComputeBoundsSlot;
  CTimePlaybackManager mClosing; // from open to closed
  bool mExternallyDriven;
  COBBox mBox;
  uint mVolume; // the audio manager's handle, 0 without one
};
CHECK_SIZEOF(CAudioOcclusionVolumeGOC, 0x140);
