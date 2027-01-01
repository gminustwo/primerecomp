#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NContextInteraction.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureContextInteractionBehavior.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

namespace NResetObject {
class SResetContext;
}

class CVector3f;
class CTransform4f;
class CCreatureContextInteractionGOC;
class CAnimationController;
class CAnimationControllerGOC;
class CAnimationControllerProxy;
class CCreatureMovementGOC;
class CCreatureNavigateBehaviorGOC;
class CCreatureTurnBehaviorGOC;
class CDataEnumValue;
class CEntityGOC;
class CFSMProperties;
class CFiniteStateMachineInstance;
class CPathFindGOC;
struct SLdrCreatureContextInteractionBehavior;

class CCreatureContextInteractionBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureContextInteractionBehaviorGOC);

  CCreatureContextInteractionBehaviorGOC(SGOComponentInfo& info);
  ~CCreatureContextInteractionBehaviorGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_RequestEndContextInteraction(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  inline bool IsInteracting() const { return mInteracting; }

  inline void RequestEnd() { mEndRequested = true; }

  inline void RequestPart(const CDataEnumValue& part) { mRequestedPart = part; }

  inline const SLdrCreatureContextInteractionBehavior& GetProperties() const {
    return Properties< SLdrCreatureContextInteractionBehavior >();
  }

  typedef TFunctorR< const bool, const CStateManager&, const CEntityGOC& > TShouldAllowInteractionCallback;
  bool SetupRequiredComponents(const CStateManager& mgr);
  const CAnimationControllerProxy* GetAnimationControllerProxy(const CStateManager& mgr) const;
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void ContextInteraction(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  bool ShouldDoContextInteraction(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldDoContextInteraction(const CStateManager& mgr) const;
  bool IsInteractionSourceReady(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsInteractionSourceAtPosition(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldAbortContextInteraction(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldStartInteractionAtSpawn(CStateManager& mgr, const CFSMProperties& properties) const;
  bool EndContextInteractionRequested(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldStartPart(CStateManager& mgr, const CFSMProperties& properties) const;
  bool CanInterrupt(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsInteractionState_None(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsInteractionState_Synchronizing(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsInteractionState_Navigating(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsInteractionState_Interpolating(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsInteractionState_Interacting(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsInteractionState_Completed(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsInteractionState_Aborted(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsInteractionSyncPointInRange(CStateManager& mgr, const CFSMProperties& properties) const;
  void SetInteractionGridValueToSource(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void DeactivateInteraction(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetInteractionState_None(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetInteractionState_Synchronizing(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetInteractionState_Navigating(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetInteractionState_Interpolating(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetInteractionState_Interacting(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetInteractionState_Completed(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetInteractionState_Aborted(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetTargetForNavigation(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetNavigationArrivalDistance(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetNavigationMaxSpeed(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void RestoreNavigationMaxSpeed(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void StartPart(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void StartPart(CStateManager& mgr, const CDataEnumValue& part);
  void InterruptInteraction(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SearchForInteraction(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void Teleport(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void TeleportFacePlayer(CStateManager& mgr, const CFSMProperties& properties, float dt);
  const rstl::optional_object< CVector3f > GetDesiredFaceDir(const CStateManager& mgr, const float dt) const;
  void InterpolateToSyncPoint(CStateManager& mgr, float dt);
  bool TeleportToTransform(CStateManager& mgr, const CTransform4f& xf);
  void ConnectShouldAllowInteraction(const TShouldAllowInteractionCallback& callback);
  bool ShouldAllowInteraction(const CStateManager& mgr, const CEntityGOC& entity) const;
  CTransform4f GetTransformForInteractionSource(const CStateManager& mgr) const;
  void StartContextInteraction(TUniqueId id, int index);
  void EndContextInteraction();
  float GetAngle_RelativeToTransform(const CTransform4f& xf, const CVector3f& direction) const;
  const CAnimationControllerGOC* GetAnimationControllerComponent(const CStateManager& mgr) const;
  const CCreatureMovementGOC* GetMovementComponent(const CStateManager& mgr) const;
  const CCreatureNavigateBehaviorGOC* GetNavigateBehavior(const CStateManager& mgr) const;
  const CCreatureTurnBehaviorGOC* GetTurnBehaviorGOC(const CStateManager& mgr) const;
  const CPathFindGOC* GetPathFindComponent(const CStateManager& mgr) const;
  inline CAnimationController& Animation(const CStateManager& mgr) const;
  inline CCreatureContextInteractionGOC* Interaction(CStateManager& mgr) const;
  inline const CCreatureContextInteractionGOC* GetInteraction(const CStateManager& mgr) const;
  inline CCreatureNavigateBehaviorGOC& Navigation(const CStateManager& mgr) const;
  inline CCreatureTurnBehaviorGOC& Turning(const CStateManager& mgr) const;
  inline CCreatureMovementGOC& Movement(const CStateManager& mgr) const;
  inline bool IsInteractionState(const CStateManager& mgr, NContextInteraction::EInteractionState state) const;
  inline void SetInteractionState(CStateManager& mgr, NContextInteraction::EInteractionState state) const;

private:
  TFrameSignal::slot mThinkSlot;
  TUniqueId mAnimationControllerId;
  TUniqueId mMovementId;
  TUniqueId mNavigateBehaviorId;
  TUniqueId mTurnBehaviorId;
  TUniqueId mPathFindId;
  CDataEnumValue x94_;
  rstl::vector< TShouldAllowInteractionCallback > mShouldAllowCallbacks;
  rstl::vector< NContextInteraction::SInteractionInfo > mFound;
  int mSyncNode;
  TUniqueId mInteraction;
  int mInteractionIndex;
  int mInterruptedIndex;
  float mTimeSinceInteraction;
  CDataEnumValue mRequestedPart;
  CDataEnumValue mPart;
  bool mInteracting;
  bool mInterpolating;
  bool mEndRequested;
  bool mInterrupted;
  char xd8_[0x28];
};
CHECK_SIZEOF(CCreatureContextInteractionBehaviorGOC, 0x100);
