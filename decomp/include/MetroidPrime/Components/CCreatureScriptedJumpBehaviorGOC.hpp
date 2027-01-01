#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/Math/CMotionSpline.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CVector3f;
class CDataEnumValue;
struct SLdrScriptedJumpData;

namespace NResetObject {
class SResetContext;
}

class CAnimationControllerGOC;
class CCreatureMovementGOC;
class CDynamicActorCollisionGOC;
class CTerrainAlignmentGOC;
class CFSMProperties;
class CFiniteStateMachineInstance;

class CCreatureScriptedJumpBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureScriptedJumpBehaviorGOC);

  CCreatureScriptedJumpBehaviorGOC(SGOComponentInfo& info);
  ~CCreatureScriptedJumpBehaviorGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Jump(const CVector3f& target, const SLdrScriptedJumpData* data);
  const CDataEnumValue& GetJumpAnimation() const;

  inline bool IsJumping() const { return mJumping; } // the name is a guess
  bool CacheRequiredComponents(const CStateManager& mgr);
  void ConnectCallbacks(CStateManager& mgr);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  bool ShouldJump(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldLand(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldLand() const;
  void UpdateLandedState(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void Launch(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt);
  void Arc(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt);
  void Fall(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt);
  void Land(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt);
  void Land(CStateManager& mgr, bool force);
  void ScriptedJump(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt);
  void PullTowardTarget(CStateManager& mgr, float dt);
  bool PullTowardJumpSpline(CStateManager& mgr, float dt);
  void BuildJumpSpline();
  const CAnimationControllerGOC* GetAnimationControllerGOC(const CStateManager& mgr) const;
  const CDynamicActorCollisionGOC* GetPhysicsGOC(CStateManager& mgr) const;
  const CTerrainAlignmentGOC* GetTerrainAlignmentGOC(const CStateManager& mgr) const;
  const CCreatureMovementGOC* GetMovementGOC(const CStateManager& mgr) const;
  inline CAnimationControllerGOC& Animation(const CStateManager& mgr) const;
  inline CCreatureMovementGOC& Movement(const CStateManager& mgr) const;
  inline CTerrainAlignmentGOC& TerrainAlignment(const CStateManager& mgr) const;

private:
  int x40_;
  const SLdrScriptedJumpData* mData;
  CMotionSpline mSpline;
  CVector3f mTarget;
  CVector3f mStart;
  TUniqueId mAnimationControllerId;
  TUniqueId mPhysicsId;
  TUniqueId mTerrainAlignmentId;
  TUniqueId mMovementId;
  rstl::optional_object< CPlane > mTargetPlane;
  float mSpeed;
  float mWantedLength;
  float mLength;
  float mSplineLength;
  CDataEnumValue mAnimation;
  bool mLanded;
  bool mJumping;
};
CHECK_SIZEOF(CCreatureScriptedJumpBehaviorGOC, 0x180);
