#pragma once

#include "MetroidPrime/NCommonFunctors.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureNavigationLogic.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CCreatureNavigateBehaviorGOC;
class CFSMProperties;
class CFiniteStateMachineInstance;
class CPathPoint;
class CStateManager;
struct SLdrCommonNavigationData;
enum EFSMStateMsg : int;

// How a creature follows its path.
class ICreatureNavigationLogic : public ITypedefInterface {
public:
  ICreatureNavigationLogic(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~ICreatureNavigationLogic() override;

  TYPEDEF_INTERFACE(CreatureNavigationLogic);

  virtual bool EntityLoaded(CStateManager& mgr, TUniqueId owner) = 0; // false when it can't work
  virtual void AreaEntitiesLoaded(CStateManager& mgr) = 0;
  virtual void Activate(CStateManager& mgr) = 0;
  virtual void Deactivate(CStateManager& mgr) = 0;
  virtual void ConnectFunctors(CStateManager& mgr) = 0;
  virtual void DisconnectFunctors(CStateManager& mgr) = 0;
  virtual void Reset(CStateManager& mgr) = 0;
  virtual void Think(CStateManager& mgr, float dt) = 0;
  virtual void ConnectFSM(CFiniteStateMachineInstance& fsm) = 0;
  virtual float GetMaxSpeed(const CStateManager& mgr) const = 0;
  virtual void AdjustPath(CStateManager& mgr) = 0;
  virtual bool ShouldUsePathFind() const = 0;
  virtual bool ShouldUsePointSearch() const = 0;
  virtual bool ShouldWait(const CStateManager& mgr) const = 0;
  virtual bool AllowCollisionAvoidance(const CStateManager& mgr) const = 0;
  virtual CVector3f GetPreferredVelocity(const CStateManager& mgr) const = 0;
  virtual void IssueJumpRequest(CStateManager& mgr, const CVector3f& target) = 0;
  virtual bool ShouldJump(const CStateManager& mgr) const = 0;
  virtual bool IsJumping() const = 0;
  virtual void IssueClearObstructionRequest(CStateManager& mgr, const CPathPoint& point) = 0;
  virtual bool ShouldClearObstruction(const CStateManager& mgr) const = 0;
  virtual bool ShouldChangeMovementContext(const CStateManager& mgr) const = 0;
  virtual void CheckForLedgeAssist(const CStateManager& mgr, float dt) = 0;
  virtual bool ShouldLedgeAssist() const = 0;
  virtual void ResetLedgeAssist() = 0;
  virtual bool IsSteppingUp() const = 0;
  virtual int GetLedgeAssistStepUpHeight() const = 0; // which of the heights; -1 is none
  virtual bool AllowActiveTurns() const = 0;
  virtual bool AllowSkidTurns() const = 0;
  virtual NCommonFunctors::EUpdateResult ProcessSteeringHandler(CStateManager& mgr, float dt) = 0;
  virtual void OnSteeringFinished(CStateManager& mgr, const CVector3f& direction, float dt) = 0;
  virtual void ForwardLocomotion(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt) = 0;
  virtual void DirectionalLocomotion(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties,
                                     float dt) = 0;
  virtual void LoopingForward(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt) = 0;
  virtual void LoopingDirectional(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt) = 0;
  virtual void JumpToNextPathPoint(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties,
                                   float dt) = 0;
  virtual void ClearObstruction(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt) = 0;
  virtual void LedgeAssist(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt) = 0;
  virtual void SlowToStop(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt) = 0;
  virtual void ActiveTurn(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt) = 0;
  virtual void SkidTurn(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt) = 0;
  virtual void ForwardLocomotionApproach(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties,
                                         float dt) = 0;
  virtual const SLdrCommonNavigationData& GetCommonData() const = 0;
  virtual const CCreatureNavigateBehaviorGOC* GetOwner(const CStateManager& mgr) const = 0;
  virtual CCreatureNavigateBehaviorGOC* Owner(const CStateManager& mgr) const = 0;
};
CHECK_SIZEOF(ICreatureNavigationLogic, 0x18);
