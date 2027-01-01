#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IPhaseResponderGOC.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CDataEnumValue;

// Cuts its way from 0 to 1 into five stages, each of which moves responders of its own, and tells when a stage or a given point is passed.
class CPhaseToEventsGOC : public IPhaseResponderGOC {
public:
  COMPONENT_CASTS(CPhaseToEventsGOC);

  CPhaseToEventsGOC(SGOComponentInfo& info);
  ~CPhaseToEventsGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  enum EInitialPhase { kIP_No, kIP_Yes }; // the values' names are guesses

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator, const CDataEnumValue& tag,
                int index, const TTags& tags) override;

  void SetPhase(CStateManager& mgr, float phase, EInitialPhase initial, const NScriptMsg::SOriginator& originator);

  void SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, const CDataEnumValue& tag, int index,
                           const TTags& tags) override;

  void ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) override;
  void BuildPhaseResponderVector(CStateManager& mgr, const NScriptMsg::EScriptLink& link,
                                 rstl::vector< TUniqueId >& responders);
  void BuildPhaseResponderVectors(CStateManager& mgr);
  void BuildStages(CStateManager& mgr);

private:
  enum { kStageCount = 5 };

  struct SStage {
    float mEnd = 1.f;
    bool mValid = false;
    rstl::vector< TUniqueId > mResponders;
  };

  TUniqueId mSound;
  float mPhase;
  SStage mStages[kStageCount]; // each starts where the one before it ends
  bool mBuilt;
  bool mExternallyDriven;
  bool mSoundPlaying;
  int mFirstStage;
};
CHECK_SIZEOF(CPhaseToEventsGOC, 0x100);
