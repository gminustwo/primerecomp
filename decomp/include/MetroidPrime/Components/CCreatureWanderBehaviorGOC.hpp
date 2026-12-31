#pragma once

#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/Typedefs/AIPostScoringCriterion/IAIPostScoringCriterion.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CWanderPointGOC;
class CAIPostOwnerGOC;
class CCreatureBaseGOC;
class CCreatureNavigateBehaviorGOC;
class CCreatureTargetingGOC;
class CCreatureTurnBehaviorGOC;
class CFSMProperties;
class CFiniteStateMachineInstance;
class CStateManagerObject;

class CCreatureWanderBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureWanderBehaviorGOC);

  CCreatureWanderBehaviorGOC(SGOComponentInfo& info);
  ~CCreatureWanderBehaviorGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  // The game inlines it; the name is a guess.
  inline const rstl::vector< TUniqueId >& GetLinkedWanderPoints() const { return mLinkedWanderPoints; }
  struct SScoredWanderPoint {
    inline explicit SScoredWanderPoint(CWanderPointGOC& point)
    : mPoint(&point)
    , mScore(0.f) {}
    inline bool operator<(const SScoredWanderPoint& other) const { return mScore > other.mScore; }

    CWanderPointGOC* mPoint;
    float mScore;
  };

  typedef TFunctorR< void, CStateManager&, const TUniqueId& > TArrivedAtWanderLocationCallback;

  typedef TFunctorR< void, CStateManager& > TDepartedWanderLocationCallback;
  bool CacheRequiredComponents();
  void ConnectFunctors(CStateManager& mgr);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void Wander(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  const rstl::optional_object< CVector3f > GetDesiredFaceDir(const CStateManager& mgr, const float dt) const;
  const CRelAngle GetTurnThreshold(const CStateManager& mgr) const;
  const CAIPostOwnerGOC* GetAIPostOwnerGOC(const CStateManager& mgr) const;
  const CCreatureNavigateBehaviorGOC* GetCreatureNavigateBehaviorGOC(const CStateManager& mgr) const;
  bool ReachedPoint(const CStateManager& mgr) const;
  void NotifyReachedPoint(CStateManager& mgr);
  void InitializePointTimer(CStateManager& mgr);
  void UpdatePointTimer(float dt);
  bool IsBusyAtPoint() const;
  void ReleasePost(CStateManager& mgr);
  void RebuildPotentialWanderPointsList(CStateManager& mgr);
  bool PointIsUnreachable(const TUniqueId id) const;
  void FindLinkedActiveWanderPoints(const CStateManagerObject& objects, rstl::vector< TUniqueId >& points) const;
  void ScorePotentialPoint(CStateManager& mgr, SScoredWanderPoint& point);
  bool TryToClaimWanderPoint(CStateManager& mgr, CWanderPointGOC& point);
  bool PathToPointIsObstructed(const CStateManager& mgr, const TUniqueId id) const;
  void ConnectArrivedAtWanderLocation(const TArrivedAtWanderLocationCallback& callback);
  void ConnectDepartedWanderLocation(const TDepartedWanderLocationCallback& callback);
  const CCreatureTargetingGOC* GetCreatureTargetingGOC(const CStateManager& mgr) const;
  const CCreatureTurnBehaviorGOC* GetCreatureTurnBehaviorGOC(const CStateManager& mgr) const;
  const CCreatureBaseGOC* GetCreatureBaseGOC(const CStateManager& mgr) const;
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void HandleOnPointChanged(CStateManager& mgr, const TUniqueId id);
  bool HasWanderPoint(CStateManager& mgr, const CFSMProperties& properties) const;
  bool CanSeekWanderPoint(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsEnabled(CStateManager& mgr, const CFSMProperties& properties) const;
  bool CanWander(CStateManager& mgr, const CFSMProperties& properties) const;
  void SelectPoint(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetPointForNavigation(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void ReleaseLostPoint(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void UpdateCanWander(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void NotifyHeadingForNextPoint(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void MarkAsUnreachable(CStateManager& mgr, const CFSMProperties& properties, float dt);

private:
  rstl::single_ptr< ISlot > mAIPostChangedConnection;
  TUniqueId mNavigateBehaviorId;
  TUniqueId mTargetingId;
  TUniqueId mTurnBehaviorId;
  TUniqueId mAIPostOwnerId;
  TUniqueId mCreatureBaseId;
  rstl::vector< rstl::ncrc_ptr< IAIPostScoringCriterion > > mScoringCriteria;
  rstl::growable_reserved_vector< SScoredWanderPoint, 32 > mPotentialPoints;
  rstl::growable_reserved_vector< TUniqueId, 32 > mUnreachablePoints;
  rstl::vector< TUniqueId > mLinkedWanderPoints;
  rstl::vector< TFunctorR< void, CStateManager&, const TUniqueId& > > mArrivedAtWanderLocation;
  rstl::vector< TFunctorR< void, CStateManager& > > mDepartedWanderLocation;
  float mPointTimer;
  float mRebuildTimer;
  float mUnreachableTimer;
  bool mEnabled;
  char x37d_[0x1];
  bool mListRebuilt;
  bool mReachedPoint;
  bool mWandering;
};
CHECK_SIZEOF(CCreatureWanderBehaviorGOC, 0x3c0);
