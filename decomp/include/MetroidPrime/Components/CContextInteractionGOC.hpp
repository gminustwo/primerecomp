#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/bit_vector.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrCRC32ActionPayload;
struct SLdrIntActionPayload;
class CPhysicsObject;
class CTouchableTriggerGOC;
class ISlot;
struct SLdrContextInteractionAnimation;
class CEntityGOC;
class CTransform4f;

class CContextInteractionGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CContextInteractionGOC);

  CContextInteractionGOC(SGOComponentInfo& info);
  ~CContextInteractionGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_NotifyPlayerExited(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Unlock(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_FinishInteraction_Cancel(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_NotifyInteractionAttemptFailed(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_FinishInteraction_Fail(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_NotifyInteractionAttemptSucceeded(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_NotifyPlayerExitedLocked(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_GenericContextInteractionAction(CStateManager& mgr, const CScriptMsg& msg,
                                                const SLdrIntActionPayload& payload);
  void OnAction_NotifyPlayerEnteredLocked(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_NotifyPlayerEntered(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartInteraction(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Lock(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_FinishInteraction_Success(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ContextInteractionAction(CStateManager& mgr, const CScriptMsg& msg,
                                         const SLdrCRC32ActionPayload& payload);

  void AfterThink(CStateManager& mgr, float dt);
  void SetInteractionGridPhase(float phase);
  enum EInteractionResult { kIR_None = -1, kIR_Fail, kIR_Success, kIR_Cancel };

  enum EPlayerInside { kPI_No, kPI_Yes, kPI_YesLocked }; // the names of these are guesses
  NScriptMsg::EScriptAction GetInteractionAttemptSucceededAction();
  NScriptMsg::EScriptAction GetInteractionAttemptFailedAction();
  NScriptMsg::EScriptAction GetInteractionStartAction();
  NScriptMsg::EScriptAction GetInteractionFinishInteractionSuccess();
  NScriptMsg::EScriptAction GetInteractionFinishInteractionFail();
  NScriptMsg::EScriptAction GetInteractionFinishInteractionCancel();
  NScriptMsg::EScriptAction GetPlayerEnteredAction();
  NScriptMsg::EScriptAction GetPlayerExitedAction();
  NScriptMsg::EScriptAction GetPlayerEnteredLockedAction();
  NScriptMsg::EScriptAction GetPlayerExitedLockedAction();
  void InteractorAdded(CStateManager& mgr, const TUniqueId& id, CTouchableTriggerGOC& trigger);
  void InteractorRemoved(CStateManager& mgr, const TUniqueId& id, CTouchableTriggerGOC& trigger);
  void SetupFromScriptData(CStateManager& mgr);
  void SetupIdealTransformAndTriggerBounds(CStateManager& mgr);
  const rstl::optional_object< CToken >& GetPlayerExternalSubFlowToken() const;
  float GetInteractionFacingThresholdCosine() const;
  CVector3f GetIdealFacingDirection() const;
  CVector3f GetIdealPosition() const;
  CTransform4f GetIdealTransform() const;
  EInteractionResult GetInteractionResult() const;
  int GetInteractionMountState() const;
  bool GetGenericActionReceived(int action) const;
  bool GetReceivedContextInteractionAction(uint action) const;
  bool GetStartWithoutButtonPress() const;
  void SetupPlayerForInteraction(CStateManager& mgr);
  void YawInteractionTowardsPlayer(CStateManager& mgr);
  void ForceMount(CStateManager& mgr);
  void DismountPerch(CStateManager& mgr);
  void BeginMountingIfReady(CStateManager& mgr);
  void BeginDismountingIfReady(CStateManager& mgr);
  bool CanYawInteraction(CStateManager& mgr, float angle) const;
  bool HasYawInteraction() const;
  void YawInteraction(CStateManager& mgr, float angle);
  CPhysicsObject* PhysicsObject(CStateManager& mgr);
  const CPhysicsObject* GetPhysicsObject(const CStateManager& mgr) const;
  void NotifyPlayerInside(CStateManager& mgr);
  void NotifyPlayerInsideLocked(CStateManager& mgr);
  void NotifyPlayerOutside(CStateManager& mgr);
  void NotifyGenericContextInteractionEvent(CStateManager& mgr, int event);
  void QueueContextInteractionEvent(CStateManager& mgr, uint event);
  bool CheckInteractorRequirements(const CStateManager& mgr, const CTransform4f& xf) const;
  bool CheckLocked(CStateManager& mgr) const;
  void SetupIdealTransform(CStateManager& mgr);
  void SetupTriggerBounds(CStateManager& mgr);
  int GetInteractionType() const;
  const SLdrContextInteractionAnimation& GetAnim_Simple_Loop_MoveToInteractionPoint() const;
  const SLdrContextInteractionAnimation& GetAnim_Simple_OneShot_Interaction() const;
  const SLdrContextInteractionAnimation& GetAnim_LoopGrid_Loop_MoveToInteraction() const;
  const SLdrContextInteractionAnimation& GetAnim_LoopGrid_OneShot_Into() const;
  const SLdrContextInteractionAnimation& GetAnim_LoopGrid_Loop_Interaction() const;
  const SLdrContextInteractionAnimation& GetAnim_LoopGrid_OneShot_Out_Succeed() const;
  const SLdrContextInteractionAnimation& GetAnim_LoopGrid_OneShot_Out_Fail() const;
  const SLdrContextInteractionAnimation& GetAnim_LoopGrid_OneShot_Out_Cancel() const;
  float GetInteractionGridPhase() const;
  inline void TurnTarget(CStateManager& mgr, CEntityGOC& target);
  inline void ClearReceivedActions();

private:
  TFrameSignal::slot mAfterThinkSlot;
  TUniqueId mTriggerId;
  rstl::optional_object< CTransform4f > mIdealTransform;
  rstl::single_ptr< ISlot > mInteractorAddedSlot;
  rstl::single_ptr< ISlot > mInteractorRemovedSlot;
  float mInteractionGridPhase;
  EInteractionResult mResult;
  int mMountState;
  bool mInteracting;
  bool mLocked;
  rstl::optional_object< CToken > mPlayerExternalSubFlow;
  rstl::reserved_vector< int, 4 > mGenericActions;
  rstl::reserved_vector< int, 4 > mLastGenericActions;
  int x114_;
  EPlayerInside mPlayerInside;
  float mYaw;
  CTransform4f mTargetTransform;
  rstl::bit_vector< rstl::vector< uint > > mActions;
  rstl::bit_vector< rstl::vector< uint > > mLastActions;
  rstl::vector< int > mActionIds;
  char x190_[0x30];
};
CHECK_SIZEOF(CContextInteractionGOC, 0x1c0);
