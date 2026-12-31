#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NCreature.hpp"
#include "MetroidPrime/NPosture.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/vector.hpp"
#include "types.h"

namespace NResetObject {
class SResetContext;
}

class CAnimUserNotify;
class CCreatureTargetingGOC;
class CSteeringGOC;
struct SLdrPosturePayload;
class CFSMProperties;
class CFiniteStateMachineInstance;

class CCreatureChangePostureBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureChangePostureBehaviorGOC);

  CCreatureChangePostureBehaviorGOC(SGOComponentInfo& info);
  ~CCreatureChangePostureBehaviorGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  void RequestPosture(NPosture::EPosture posture);
  void SetPosture(CStateManager& mgr, NPosture::EPosture posture);
  int GetPostureAnimParam() const;
  int GetRequestedPostureAnimParam() const;
  bool ShouldShout(const CStateManager& mgr) const;

  // The game inlines them; the names are guesses.
  inline NPosture::EPosture GetPosture() const { return mPosture; }
  inline NPosture::EPosture GetRequestedPosture() const { return mRequestedPosture; }
  void OnAction_RequestPosture(CStateManager& mgr, const CScriptMsg& msg, const SLdrPosturePayload& payload);
  void OnAction_ForceRequestPosture(CStateManager& mgr, const CScriptMsg& msg, const SLdrPosturePayload& payload);

  typedef TFunctorR< void, CStateManager&, const NPosture::EPosture, const NPosture::EPosture >
      THandlePostureChangedFunctorCallback;
  void SetupRequiredComponents();
  void ConnectCreatureFunctors(CStateManager& mgr);
  void AddAnimationUserEventHandlers(CStateManager& mgr);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void RequestPosture(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void ForceRequestPosture(NPosture::EPosture posture);
  void ForceRequestPosture(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void ClearRequestPosture();
  void ClearRequestPosture(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  bool IsCurrentPosture(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsRequestedPosture(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsForceRequestedPosture(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldTurnToFaceTarget(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldPlayChangePostureAfterTurn(CStateManager& mgr, const CFSMProperties& properties) const;
  bool SyncTeamChangeAlertPosture(CStateManager& mgr, const CFSMProperties& properties) const;
  void SetPosture(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void ChangePosture(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt);
  bool ShouldShout(CStateManager& mgr, const CFSMProperties& properties) const;
  void HandleOtherCreatureAction(CStateManager& mgr, TUniqueId creature, NCreature::EBroadcastAction action);
  bool StandDownTimeElapsed(CStateManager& mgr, const CFSMProperties& properties) const;
  const CCreatureTargetingGOC* GetTargetingComponent(const CStateManager& mgr) const;
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  const CSteeringGOC* GetSteeringComponent(const CStateManager& mgr) const;
  void HandleSetPostureToRequested(CStateManager& mgr, const CAnimUserNotify& notify);
  void ConnectHandlePostureChangedFunctor(const THandlePostureChangedFunctorCallback& callback);

private:
  TFrameSignal::slot mThinkSlot;
  TUniqueId mTargetingId;
  TUniqueId mSteeringId;
  NPosture::EPosture mPosture;
  NPosture::EPosture mRequestedPosture;
  bool mForceRequested;
  float mTimeSinceShout;
  rstl::vector< THandlePostureChangedFunctorCallback > mPostureChangedCallbacks;
};
CHECK_SIZEOF(CCreatureChangePostureBehaviorGOC, 0xc0);
