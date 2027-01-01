#pragma once

#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CAnimState_Turn.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimationControllerGOC;
class CCreatureTargetingGOC;
class CFSMProperties;
class CFiniteStateMachineInstance;

class CCreatureTurnBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureTurnBehaviorGOC);

  CCreatureTurnBehaviorGOC(SGOComponentInfo& info);
  ~CCreatureTurnBehaviorGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  typedef TFunctorR< const rstl::optional_object< CVector3f >, const CStateManager&, const float >
      TGetDesiredFaceDirCallback;
  typedef TFunctorR< const CRelAngle, const CStateManager& > TGetTurnThresholdCallback;

  void AfterThink(CStateManager& mgr, float dt);
  void PushGetDesiredFaceDirOverrideFunctor(const TGetDesiredFaceDirCallback& callback);
  void PopGetDesiredFaceDirOverrideFunctor(const TGetDesiredFaceDirCallback& callback);
  void PushGetTurnThresholdOverrideFunctor(const TGetTurnThresholdCallback& callback);
  void PopGetTurnThresholdOverrideFunctor(const TGetTurnThresholdCallback& callback);

  // The game inlines these; the names are guesses.
  inline bool IsTurning() const { return mIsTurning; }
  inline float GetTimeSinceTurn() const { return mTimeSinceTurn; }
  inline float GetLastTurnAngle() const { return mLastTurnAngle; } // radians
  typedef TFunctorR< void, CStateManager& > TStartedTurnCallback;

  typedef TFunctorR< const bool, const CStateManager& > TAllowTurnFunctorCallback;
  bool CacheRequiredComponents();
  void ConnectFunctors(CStateManager& mgr);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void ConnectStartedTurn(const TStartedTurnCallback& callback);
  void ConnectAllowTurnFunctor(const TAllowTurnFunctorCallback& callback);
  const CAnimationControllerGOC* GetAnimationControllerGOC(const CStateManager& mgr) const;
  const CCreatureTargetingGOC* GetTargetingGOC(const CStateManager& mgr) const;
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void Turn(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  bool ShouldTurn(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldAbortTurn(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsTurning(CStateManager& mgr, const CFSMProperties& properties) const;
  const rstl::optional_object< CVector3f > GetDesiredFaceDir(const CStateManager& mgr, const float dt) const;
  const CRelAngle GetTurnThreshold(const CStateManager& mgr) const;
  bool AllowTurn(const CStateManager& mgr) const;
  float CalculateTurnAngle(const CStateManager& mgr, float dt) const;

private:
  TFrameSignal::slot mAfterThinkSlot;
  TUniqueId mAnimationControllerId;
  TUniqueId mTargetingId;
  rstl::vector< TFunctorR< void, CStateManager& > > mStartedTurn;
  rstl::growable_reserved_vector< TGetDesiredFaceDirCallback, 10 > mGetDesiredFaceDirOverrides;
  rstl::growable_reserved_vector< TGetTurnThresholdCallback, 10 > mGetTurnThresholdOverrides;
  rstl::vector< TFunctorR< const bool, const CStateManager& > > mAllowTurn;
  CAnimState_Turn mTurnState;
  bool mIsTurning;
  float mTimeSinceTurn;
  float mLastTurnAngle;
};
CHECK_SIZEOF(CCreatureTurnBehaviorGOC, 0x3c0);
