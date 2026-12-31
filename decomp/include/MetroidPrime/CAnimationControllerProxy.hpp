#pragma once

#include "Kyoto/Animation/CPASAnimState.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/IActorAnimFSMAccessors.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// Has a controller, for actors that are driven by a state machine, and does what that asks for.
class CAnimationControllerProxy {
public:
  CAnimationControllerProxy(CEntityGOC& entity, CChar& character, IPhysicsGOC* physics, CFSMController* controller,
                            const rstl::ncrc_ptr< IActorAnimFSMAccessors >& accessors,
                            CAnimationController::EAnimationChannel channel, float turnSpeed, float playbackRate);
  // The game has no destructor of its own.

  void Update(CStateManager& mgr, float dt, float scaledDt, float timeScale);
  void SetupAnimStateMachine(CFiniteStateMachineInstance& instance);

  // What the state machine asks.
  bool OneShotOver(CStateManager& mgr, const CFSMProperties& properties) const;
  bool LoopOver(CStateManager& mgr, const CFSMProperties& properties) const;
  bool CycleOver(CStateManager& mgr, const CFSMProperties& properties) const;
  bool LocomotionCycleOver(CStateManager& mgr, const CFSMProperties& properties) const;
  bool JumpOver(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ParkourJumpOver(CStateManager& mgr, const CFSMProperties& properties) const;
  bool InJumpStateLaunch(CStateManager& mgr, const CFSMProperties& properties) const;
  bool InJumpStateArc(CStateManager& mgr, const CFSMProperties& properties) const;
  bool InJumpStateLoop(CStateManager& mgr, const CFSMProperties& properties) const;
  bool InJumpStateLand(CStateManager& mgr, const CFSMProperties& properties) const;
  bool InCycleStateEnter(CStateManager& mgr, const CFSMProperties& properties) const;
  bool InCycleStateCycle(CStateManager& mgr, const CFSMProperties& properties) const;
  bool InCycleStateExit(CStateManager& mgr, const CFSMProperties& properties) const;
  bool InCycleStateOver(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldJump(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ScriptedAnimationRequested(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ScriptedAnimationOver(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsSlave(CStateManager& mgr, const CFSMProperties& properties) const;
  bool HasPASAnimation(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsAnimActive(CStateManager& mgr, const CFSMProperties& properties) const;

  // What it does once.
  void SyncToCurrentCycleState(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void BreakCycleLoop(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void PauseAnimation(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void ResumeAnimation(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void StopAnimation(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void UpdateAnimationRate(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void MasterSlaveSetSnapToNextAnimation(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void UpdateGridXY(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void PlayDirectAnim(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void StopDirectAnim(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void PlayAnim(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void StopAnim(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void GetAnimationDuration(CStateManager& mgr, const CFSMProperties& properties, const float dt);

  // What it does in its states.
  void ScriptedAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt);
  void OneShotAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt);
  void MasterSlaveOneShotAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                                   const float dt);
  void PASMasterSlaveOneShotAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                                      const float dt);
  void LoopingAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt);
  void MasterSlaveLoopingAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                                   const float dt);
  void PASMasterSlaveLoopingAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                                      const float dt);
  void CycleAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt);
  void JumpAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt);
  void MasterSlaveJumpAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                                const float dt);
  void ParkourJumpAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                            const float dt);
  void LocomotionAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                           const float dt);
  void HalfCycleLocomotionAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                                    const float dt);
  void FlyerLocomotionAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                                const float dt);
  void PASFlyerLocomotionAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                                   const float dt);
  void MasterSlaveFlyerLocomotionAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                                           const float dt);
  void PASMasterSlaveFlyerLocomotionAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                                              const float dt);
  void FlyerTimeScaledLocomotionAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                                          const float dt);
  void PASFlyerTimeScaledLocomotionAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                                             const float dt);
  void MasterSlaveFlyerTimeScaledLocomotionAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                                                     const float dt);
  void PASMasterSlaveFlyerTimeScaledLocomotionAnimation(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                                                        const float dt);

  CChar& AnimationData();
  const CChar& GetAnimationData() const;
  int ResolveAnimIdReference(int id) const;
  void ResetAndStartFSM(CStateManager& mgr, NAnimationController::ESnapTransitionAfterReset snap,
                        NAnimationController::ESnapSlavesAfterReset snapSlaves);
  CPASSearchResult FindPASAnimation(const CStateManager& mgr, int state, const CPASAnimState::Parms& parms,
                                    float weight) const;
  void MasterSlaveSetSnapToNextAnimation(CStateManager& mgr);
  void MasterSlaveGridParametersUpdate(CStateManager& mgr, EFSMStateMsg msg, float dt);
  void GridParametersUpdate(CStateManager& mgr, EFSMStateMsg msg, float dt);
  void AnimPlaybackParmsFunctorUpdate(EFSMStateMsg msg, const TFunctorR< void, CStateManager&, CAnimPlaybackParms& >& update);
  bool HasPASAnimation(const CStateManager& mgr, int state, const CPASAnimState::Parms& parms, float weight) const;
  bool HasAnyPASAnimation(int state) const;
  rstl::optional_object< float > GetPASAnimParmWeight(const CStateManager& mgr, int state, int parm) const;
  void UpdateSlaveAnimPlaybackParms(CStateManager& mgr, const CAnimPlaybackParms& parms) const;

  inline const CEntityGOC& GetEntity() const { return mController->GetEntity(); } // name is a guess
  inline CAnimationController& GetController() const { return *mController; } // name is a guess
  inline bool HasController() const { return mController.get() != nullptr; } // name is a guess

private:
  rstl::single_ptr< CAnimationController > mController; // null without a state machine
  rstl::ncrc_ptr< IActorAnimFSMAccessors > mAccessors;
};
CHECK_SIZEOF(CAnimationControllerProxy, 0x18);
