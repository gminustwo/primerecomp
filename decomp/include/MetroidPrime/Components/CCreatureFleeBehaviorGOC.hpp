#pragma once

#include "Kyoto/CDataEnumBitField.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArchitectureSupport.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CAIPostOwnerGOC.hpp"
#include "MetroidPrime/Components/CCreatureArmorGOC.hpp"
#include "MetroidPrime/Components/CCreatureHealthGOC.hpp"
#include "MetroidPrime/Components/CFleePointGOC.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NCreatureConditionUtils.hpp"
#include "MetroidPrime/NCreatureObstruction.hpp"
#include "MetroidPrime/NDamageUtil.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NFaction.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureFleeBehavior.hpp"
#include "MetroidPrime/TGameObjectIterator.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/array.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class ICreatureCondition;
class CAIPostOwnerGOC;
class CAnimationControllerGOC;
class CCreatureBaseGOC;
class CCreatureMovementGOC;
class CCreatureNavigateBehaviorGOC;
class CDamageInfo;
class CFSMProperties;
class CFiniteStateMachineInstance;
class CPathFindGOC;
class CSteeringGOC;
class CVector3f;

class CCreatureFleeBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureFleeBehaviorGOC);

  CCreatureFleeBehaviorGOC(SGOComponentInfo& info);
  ~CCreatureFleeBehaviorGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Flee(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  bool CacheRequiredComponents(const CStateManager& mgr);
  void ConnectCreatureFunctors(CStateManager& mgr);
  void Flee(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  bool ShouldFlee(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldFlee(const CStateManager& mgr) const;
  void HandleDamaged(CStateManager& mgr, const rstl::array< float, 5 >& damage, const float health, const TUniqueId id,
                     const CDamageInfo& info, const TUniqueId originator);
  void HandleNotDamagedByContact(CStateManager& mgr);
  bool IsDelayed(CStateManager& mgr, const CFSMProperties& properties) const;
  bool HasTargetPos(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsAtTargetPos(const CStateManager& mgr) const;
  const CCreatureNavigateBehaviorGOC* GetNavigationComponent(const CStateManager& mgr) const;
  bool CanExit(CStateManager& mgr, const CFSMProperties& properties) const;
  bool CanExit(const CStateManager& mgr) const;
  const CAIPostOwnerGOC* GetAIPostOwnerComponent(const CStateManager& mgr) const;
  bool IsFleeing(CStateManager& mgr, const CFSMProperties& properties) const;
  void TryPickTargetPos(CStateManager& mgr, const CFSMProperties& properties, float dt);
  bool TryToPickFleePoint(CStateManager& mgr, const CVector3f& position);
  bool FleeInRandomDirection(CStateManager& mgr, const CVector3f& position);
  void UpdateNavigationTarget(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void NotifyArrivedAtFleePoint(CStateManager& mgr, const CFSMProperties& properties, float dt);
  bool CanFleeTo(const CStateManager& mgr, const CVector3f& position) const;
  const CCreatureBaseGOC* GetCreatureBaseComponent(const CStateManager& mgr) const;
  const CPathFindGOC* GetPathFindComponent(const CStateManager& mgr) const;
  CVector3f GetInitialFleeCheckDirection(const CStateManager& mgr) const;
  const CAnimationControllerGOC* GetAnimationControllerComponent(const CStateManager& mgr) const;
  const CSteeringGOC* GetSteeringComponent(const CStateManager& mgr) const;
  const CCreatureMovementGOC* GetMovementComponent(const CStateManager& mgr) const;
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void HandleAssignedAIPostChanged(CStateManager& mgr, const TUniqueId id);
  bool FindLinkedFleePoint(CStateManager& mgr, const CVector3f& position);
  bool FindUnlinkedFleePoint(CStateManager& mgr, const CVector3f& position);

private:
  rstl::single_ptr< ISlot > mAIPostChangedConnection;
  TUniqueId mAnimationControllerId;
  TUniqueId mNavigateBehaviorId;
  TUniqueId mSteeringId;
  TUniqueId mMovementId;
  TUniqueId mPathFindId;
  TUniqueId mAIPostOwnerId;
  TUniqueId mCreatureBaseId;
  rstl::vector< TUniqueId > mLinkedFleePoints;
  CDataEnumBitField mFactions;
  rstl::auto_ptr< ICreatureCondition > mCondition;
  int mLastFleeFrame;
  rstl::optional_object< CVector3f > mTargetPos;
  rstl::optional_object< CVector3f > mPreviousTargetPos;
  float x114_;
  float mDelay;
  int mTimesDamaged;
  int mTimesFled;
  bool mFleeing;
  bool mFleeRequested;
  bool mEnabled;
};
CHECK_SIZEOF(CCreatureFleeBehaviorGOC, 0x140);
