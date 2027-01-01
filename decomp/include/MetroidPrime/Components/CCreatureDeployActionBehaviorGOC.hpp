#pragma once

#include "Kyoto/CStringCRC32.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CCreatureAccess.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/Components/CActionControlPointGOC.hpp"
#include "MetroidPrime/Components/CAttackManagerGOC.hpp"
#include "MetroidPrime/Components/CCreatureNavigateBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreaturePositioningGOC.hpp"
#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/Components/CPlayerDeathFallGOC.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithDataEnumValue.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithIntegerData.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithPASEnum.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithReal32Data.hpp"
#include "MetroidPrime/NAI.hpp"
#include "MetroidPrime/NActorMovement.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NCreatureAction.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActionControlPoint.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonActionData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureActionCollection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureDeployActionBehavior.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathFind.hpp"
#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/CreatureAction/CCreatureActionAnimSequence.hpp"
#include "MetroidPrime/Typedefs/CreatureAction/CCreatureActionExternalFSM.hpp"
#include "MetroidPrime/Typedefs/CreatureAction/CCreatureActionLeap.hpp"
#include "MetroidPrime/Typedefs/CreatureActionPattern/ICreatureActionPattern.hpp"
#include "MetroidPrime/Typedefs/CreatureActionSelector/ICreatureActionSelector.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_circular_buffer.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CDataEnumValue;
class ICreatureAction;
class CAnimUserNotify;
class CAttackManagerGOC;
class CCreatureMovementGOC;
class CCreatureNavigateBehaviorGOC;
class CCreaturePositioningGOC;
class CCreatureTargetingGOC;
class CDamageInfo;
class CEntityGOC;
class CFSMProperties;
class CFiniteStateMachineInstance;
class CPathFindGOC;
class CVector3f;
class ICreatureActionSelector;
struct SLdrDataEnumValueActionPayload;

class CCreatureDeployActionBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureDeployActionBehaviorGOC);

  CCreatureDeployActionBehaviorGOC(SGOComponentInfo& info);
  ~CCreatureDeployActionBehaviorGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_BreakActionLoop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ClearActionHistory(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  rstl::ncrc_ptr< ICreatureAction > ActionById(const CDataEnumValue& id);
  int GetCurrentActionSequenceAnimType() const;
  bool IsActionTokenAvailable(const CStateManager& mgr, const CDataEnumValue& tokenType) const;
  bool ShouldDeployAction(const CStateManager& mgr) const;
  bool TrySelectActionFromCollection(CStateManager& mgr, const CDataEnumValue& collection);
  bool TrySelectAction(CStateManager& mgr, rstl::ncrc_ptr< ICreatureAction >& action);

  // The game inlines these; the names are guesses.
  inline bool IsDeployingAction() const { return mDeployingAction; }
  inline bool Getx329() const { return x329_; } // whether it has actions of certain types
  inline float GetTimeSinceLastAction() const { return mTimeSinceLastAction; }
  inline float GetTimeSinceDamagedCurrentTarget() const { return mTimeSinceDamagedCurrentTarget; }
  inline float GetTimeSinceAnyDamageApplied() const { return mTimeSinceAnyDamageApplied; }
  inline CStringCRC32 GetActionTag() const { return mActionTag; }
  inline const rstl::reserved_circular_buffer< const ICreatureAction*, 6 >& GetHistory() const { return mHistory; }
  void OnAction_EnableAction(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  void OnAction_DisableAction(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  typedef TFunctorR< void, CStateManager&, const ICreatureAction& > TActionCallback;

  typedef TFunctorR< const rstl::optional_object< CVector3f >, const CStateManager& >
      TCalculateNavigateTargetPositionCallback;

  struct SActionState { // the names of the fields are guesses
    ICreatureAction* mAction;
    ICreatureActionSelector* mSelector; // which chose it
    NAI::EAction mTeamAction;
    NAI::EAction x14_;
  };

  void HandleCurrentAreaChanged(CStateManager& mgr);

  typedef TFunctorR< void, CStateManager&, const ICreatureAction& > TStartedActionCallback;

  typedef TFunctorR< void, CStateManager&, const ICreatureAction& > TEndedUsedActionCallback;

  typedef TFunctorR< void, CStateManager&, const ICreatureAction& > TEndedActionCallback;
  void Think(CStateManager& mgr, float dt);
  void AfterThink(CStateManager& mgr, float dt);
  bool SetupRequiredComponents(const CStateManager& mgr);
  void ConnectCreatureFunctors(CStateManager& mgr);
  void AddAnimationUserEventHandlers(CStateManager& mgr);
  void HandlePlayerDeathfallRespawn(CStateManager& mgr, const CVector3f& position);
  void RefreshAttackManager(CStateManager& mgr);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void Reset(CStateManager& mgr);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void MovementContextChanged(CStateManager& mgr, CCreatureMovementGOC& movement, NActorMovement::EContext context);
  void OnAppliedDamage(CStateManager& mgr, const TUniqueId target, const CDamageInfo& info);
  const bool CanSelectNewTarget(const CStateManager& mgr);
  void HandleOnTargetChanged(CStateManager& mgr, const TUniqueId target);
  void OnArrivedAtNavLocation(CStateManager& mgr, const TUniqueId& id);
  void OnDepartedNavLocation(CStateManager& mgr);
  const bool IsAttacking(const CStateManager& mgr) const;
  void CancelActionTokenRequest(CStateManager& mgr);
  void ReleaseActionToken(CStateManager& mgr);
  bool ShouldDeployAction(CStateManager& mgr, const CFSMProperties& properties) const;
  bool CanUseSelectedAction(CStateManager& mgr, const CFSMProperties& properties) const;
  bool CanUseSelectedAction(const CStateManager& mgr) const;
  bool ShouldCancelSelectedAction(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldCancelSelectedAction(const CStateManager& mgr) const;
  bool SelectedActionIsOfType(CStateManager& mgr, const CFSMProperties& properties) const;
  bool SelectedActionIsPattern(CStateManager& mgr, const CFSMProperties& properties) const;
  bool SelectedFollowUpAction(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsActionOver(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsActionOver() const;
  bool SequenceActionAnimIsLooping(CStateManager& mgr, const CFSMProperties& properties) const;
  bool SequenceActionAnimIsLooping() const;
  bool ShouldNavigateToIdealRange(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldNavigateToIdealRange(const CStateManager& mgr) const;
  bool IsAtIdealRange(CStateManager& mgr, const CFSMProperties& properties) const;
  bool CanInterruptAction(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldAbortExternalActionFSM(CStateManager& mgr, const CFSMProperties& properties) const;
  bool TimeNearTargetPosGT(CStateManager& mgr, const CFSMProperties& properties) const;
  bool AllowActionUseInNavigation(CStateManager& mgr, const CFSMProperties& properties) const;
  bool CurrentActionTagIsValid(CStateManager& mgr, const CFSMProperties& properties) const;
  void TrySelectAnyAction(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void TrySelectActionFromCollection(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SwitchToFollowUpAction(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SequenceActionChooseNextAnim(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SequenceActionChooseNextAnim();
  void LeapActionIssueJumpRequest(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void LeapActionIssueJumpRequest(CStateManager& mgr);
  void StartAction(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void StartAction(CStateManager& mgr);
  void PopAction(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void PopAction(CStateManager& mgr);
  void ClearActionStack(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void ClearActionStack(CStateManager& mgr);
  void PushNextPatternAction(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void PopBackToActionPattern(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void AdvanceToNextActionInPattern(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void UpdateNavigationTarget(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetInitialLocomotionMode(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetInitialLocomotionMode(CStateManager& mgr);
  void SetupExternalActionFSM(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void RequestAbortExternalActionFSM(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void EnableAllowActionUseInNavigation(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void CancelAction(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SequenceAnimOneShot(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void SequenceAnimLooping(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void LeapActionJump(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void DeployAction(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void HandleAllowInterruptAttack(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleSetIsAttacking(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleTrySelectAnyFollowUpAction(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleTrySelectFollowUpAction(CStateManager& mgr, const CAnimUserNotify& notify);
  ICreatureAction* GetCurrentAction() const;
  void TrySelectFollowUpAction(CStateManager& mgr, uint candidates);
  const CCreatureTargetingGOC* GetTargetingComponent(const CStateManager& mgr) const;
  bool IsEligibleForNextAttackManager(CStateManager& mgr) const;
  void SetAttackManagerId(CStateManager& mgr, const TUniqueId id);
  void RequestActionToken(CStateManager& mgr, ICreatureAction& action);
  void OnActionTokenRequestResponse(CStateManager& mgr, const CDataEnumValue& token,
                                    const NCreatureAction::SRequestTokenResult& result);
  bool TryAcquireActionToken(CStateManager& mgr, ICreatureAction& action);
  void OnAttackManagerDeactivation(CStateManager& mgr, const TUniqueId next);
  bool TrySelectAction(CStateManager& mgr, ICreatureActionSelector& selector,
                       const rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& actions, NAI::EAction action,
                       NAI::EAction other);
  bool TrySelectActionInternal(CStateManager& mgr, const rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& actions,
                               ICreatureActionSelector* selector, ICreatureActionSelector::EConditionSet conditions,
                               NAI::EAction teamAction, NAI::EAction other);
  bool TrySelectUsableAction(CStateManager& mgr, ICreatureActionSelector& selector,
                             const rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& actions, NAI::EAction action);
  bool ShouldCancelActiveAction(const CStateManager& mgr) const;
  ETypedefInterfaceType GetCurrentActionType() const;
  int GetCurrentActionAnimSet() const;
  const CCreaturePositioningGOC* GetPositioningGOC(const CStateManager& mgr) const;
  const rstl::optional_object< float > AdjustPositionHeightForAction(const CStateManager& mgr, const CEntityGOC& target,
                                                                     CVector3f& position) const;
  void ConnectStartedAction(const TStartedActionCallback& callback);
  void ConnectEndedUsedAction(const TEndedUsedActionCallback& callback);
  void ConnectEndedAction(const TEndedActionCallback& callback);
  void ConnectCalculateNavigateTargetPosition(const TCalculateNavigateTargetPositionCallback& callback);
  const CAttackManagerGOC* GetAttackManagerComponent(const CStateManager& mgr) const;
  const CPathFindGOC* GetPathfindingComponent(const CStateManager& mgr) const;
  void SetAttacking(bool attacking);
  const rstl::ncrc_ptr< ICreatureAction > GetActionById(const CDataEnumValue& id) const;
  const CCreatureNavigateBehaviorGOC* GetNavigationBehavior(const CStateManager& mgr) const;
  inline void SendActionEvent(CStateManager& mgr, NScriptMsg::EScriptEvent event, const ICreatureAction& action);
  inline CAttackManagerGOC* AttackManagerComponent(CStateManager& mgr) const;
  inline CCreatureNavigateBehaviorGOC* NavigationBehavior(CStateManager& mgr) const;

  // The game inlines it; the name is a guess.
  inline const SLdrCreatureDeployActionBehavior& GetProperties() const {
    return Properties< SLdrCreatureDeployActionBehavior >();
  }

private:
  TFrameSignal::slot mThinkSlot;
  TFrameSignal::slot mAfterThinkSlot;
  rstl::single_ptr< ISlot > mCurrentAreaChangedConnection;
  rstl::single_ptr< ISlot > mPlayerRespawnConnection;
  rstl::single_ptr< ISlot > mAttackManagerConnection;
  TUniqueId mSecondaryAnimationId;
  TUniqueId mTargetingId;
  TUniqueId mNavigateBehaviorId;
  TUniqueId mPathFindId;
  TUniqueId mPositioningId;
  rstl::vector< rstl::ncrc_ptr< ICreatureAction > > mActions;
  rstl::vector< NCreatureAction::SCreatureActionCollection > mCollections;
  rstl::auto_ptr< ICreatureActionSelector > mSelector;
  rstl::vector< TActionCallback > mStartedAction;
  rstl::vector< TActionCallback > mEndedUsedAction;
  rstl::vector< TActionCallback > mEndedAction;
  TCalculateNavigateTargetPositionCallback mCalculateNavigateTargetPosition;
  ICreatureAction* mTokenRequestAction;
  rstl::optional_object< SActionState > mSelectedAction;
  ICreatureAction* mFollowUpAction;
  ICreatureActionSelector* mFollowUpSelector;
  int mSelectedFrame;
  rstl::reserved_vector< SActionState, 10 > mActionStack;
  rstl::reserved_circular_buffer< const ICreatureAction*, 6 > mHistory;
  uint mFollowUpCandidates;
  CStringCRC32 mActionTag;
  TUniqueId mAttackManagerId;
  TUniqueId mNextAttackManagerId;
  int mToken;
  TAreaId mAttackManagerAreaId;
  float mTokenTimeLeft;
  bool mAttackManagerOutdated;
  float mTimeSinceDamagedCurrentTarget;
  float mTimeSinceAnyDamageApplied;
  float mTimeSinceLastAction;
  float mTimeSinceStartedAttacking;
  float mTimeNearTargetPos;
  bool mDeployingAction;
  bool mAttacking;
  bool mActionStarted;
  bool mCanInterruptAction;
  bool mAllowActionUseInNavigation;
  bool x329_;
};
CHECK_SIZEOF(CCreatureDeployActionBehaviorGOC, 0x340);
