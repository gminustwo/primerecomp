#include "MetroidPrime/Components/CPathFindGOC.hpp"

#include "Collision/CIncludeCollisionFilter.hpp"
#include "Collision/NCollisionUtils.hpp"
#include "Kyoto/Animation/CAnimGraph.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CGameArchitectureSupport.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/PathFinding/CPFArea.hpp"
#include "MetroidPrime/PathFinding/CPathFindPointSearch.hpp"
#include "MetroidPrime/PathFinding/NPathFind.hpp"

// The names are guesses.
static const float skLongestLookAhead = 3.4028235e38f;
static const float skShortTaskDelay = 0.1f;
static const float skLongTaskDelay = 0.2f;
static const float skOffMeshTimeToSearchOtherAreas = 0.1f;
static const float skFloorRayLength = 100.f;
static const float skPathMarkHeight = 2.f;
static const int skTurnState = int(0x80c82835); // a state of the animation database: turns on the spot
static const uint skTurnKindParameter = 4;
[[clang::no_destroy]] static const CIncludeCollisionFilter skFloorFilter(CCollisionFilterList(0x2000));

static inline float JumpLookAheadOf(const SLdrPathFindNavigationParameters& parameters) {
  return parameters.x34_ ? parameters.xc_ : 0.f;
}

COMPONENT_CASTS_SOURCE(CPathFindGOC, 0xd0368513)

COMPONENT_TYPE_SOURCE(CPathFindGOC, 0xd0368513)

COMPONENT_INTERFACE_SOURCE(CPathFindGOC, 0xd0368513)

void CPathFindGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

void CPathFindGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mDeleting.Send(mgr);
  mBeforeThinkSlot.Disconnect();
  mPathFindAreaUnloadedSlot.reset();
  ClearMyPath(-1);
  mPathAvoidance.clear();
}

void CPathFindGOC::OnAction_DebugSearchPath(CStateManager& mgr, const CScriptMsg& msg) {}

void CPathFindGOC::OnAction_DumpNavMeshInfo(CStateManager& mgr, const CScriptMsg& msg) {}

uint build_pathmesh_avoidance_flags(const SLdrPathFind& data) {
  const SLdrPathFindNavigationParameters& parameters = data.mPathFindNavigationParameters;
  uint flags = parameters.x38_;
  if (parameters.x39_) {
    flags |= 0x80;
  }
  if (parameters.x3a_) {
    flags |= 2;
  }
  if (parameters.x3b_) {
    flags |= 4;
  }
  return flags;
}

CPathFindGOC::CPathFindGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mBeforeThinkSlot(*this, &CPathFindGOC::BeforeThink)
, mTargetId(kInvalidUniqueId)
, mShortestLookAhead(0.f)
, mLongestLookAhead(skLongestLookAhead)
, mMinimumJumpDistance2D(GetNavigationParameters().x4_)
, mJumpLookAhead(JumpLookAheadOf(GetNavigationParameters()))
, mOffMeshTime(0.f)
, mPathMeshAvoidanceFlags(GetNavigationParameters().x38_)
, mIsPathFinding(false)
, mIsOffMesh(false)
, mCanTurnOnGround(GetNavigationParameters().x35_)
, mCanTurnInAir(GetNavigationParameters().x35_) {
  ResetAvoidanceFilter();
}

inline void CPathFindGOC::ResetAvoidanceFilter() {
  const SLdrPathFindNavigationParameters& parameters = GetNavigationParameters();
  mAvoidanceFilter = parameters.x38_;
  if (parameters.x39_) {
    mAvoidanceFilter |= 0x80;
  }
  if (parameters.x3a_) {
    mAvoidanceFilter |= 2;
  }
  if (parameters.x3b_) {
    mAvoidanceFilter |= 4;
  }
}

inline void CPathFindGOC::CancelRequest(CStateManager& mgr, rstl::optional_object< CAITaskRequest >& request) {
  if (request.valid()) {
    mgr.GameInstanceState()->AITaskMgr(mgr).CancelRequest(*request);
  }
  request.clear();
}

inline CAITaskRequest CPathFindGOC::RequestTask(CStateManager& mgr, EAITaskType type, float shortest,
                                                float longest) const {
  return mgr.GameInstanceState()->AITaskMgr(mgr).RequestTimeRange(EntityGOC()->GetUniqueId(), mgr, type, shortest,
                                                                  longest);
}

void CPathFindGOC::BeforeThink(CStateManager& mgr, float dt) {
  if (mSearch->SearchesOtherAreas()) {
    if (!GetData().x99_ && mOffMeshTime == 0.f) {
      CGameArea& area = *EntityGOC()->GetArea();
      if (mSearch->GetArea() == NPathFind::CPFAreaFromGameArea(area) && area.GetRoomType() != 1 &&
          area.GetRoomType() != 2) {
        mSearch->SetSearchesOtherAreas(false);
        CancelRequest(mgr, mSearchAreaRequest);
      }
    }
  } else if (GetData().x9a_ && mOffMeshTime >= skOffMeshTimeToSearchOtherAreas) {
    mSearch->SetSearchesOtherAreas(true);
    mSearchAreaRequest = RequestTask(mgr, kAITT_PathFindArea, 0.f, skShortTaskDelay);
  }

  if (mSearch->SearchesOtherAreas() &&
      (mgr.AreaManager()->PathFindAreaManager().GetAreas().size() > 1 || mSearch->GetAreaIndex() == -1)) {
    UpdatePathFindSearchArea(mgr);
  }
  if (mIsOffMesh || mSearch->SearchesOtherAreas()) {
    UpdateOffMeshTime(mgr);
  }
  if (mSearch->IsInAir()) {
    TryUpdateHeightOfFloor(mgr, kAITS_Later);
  }
  if (mPathAvoidance.valid()) {
    mPathAvoidance->Think(*this, dt);
  }
}

CPathFindGOC::~CPathFindGOC() {}

void CPathFindGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  CreatePathFindSearch(mgr);
  if (CCreatureTargetingGOC* const targeting = FindComponent< CCreatureTargetingGOC >(mgr, *EntityGOC(), 0x2095a979)) {
    targeting->ConnectOnTargetChanged(
        TFunctorR< void, CStateManager&, const TUniqueId >(this, &CPathFindGOC::HandleOnTargetChanged));
  }
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), 0x7db10f4c)) {
    reset->ConnectReset(
        TFunctorR< void, CStateManager&, const NResetObject::SResetContext& >(this, &CPathFindGOC::Reset));
  }
}

void CPathFindGOC::CreatePathFindSearch(CStateManager& mgr) {
  CPFAreaManager& areas = mgr.AreaManager()->PathFindAreaManager();
  {
    const TUniqueId owner = GetEntityUniqueId();
    const SLdrPathFindRegionParameters& parameters = GetData().mPathFindRegionParameters;
    const uint regionFlags = NPathFind::build_region_flags(parameters.mPathFindRegionFlags);
    const TPathFindObstructions obstructions = NPathFind::build_obstruction_flags(parameters.x11_);
    const TPathFindObstructions ignorable = NPathFind::build_obstruction_flags(parameters.x16_);
    const CPathFindSearch search(
        areas, owner, regionFlags, obstructions, ignorable, parameters.x20_, parameters.x24_, parameters.x28_,
        parameters.x2c_, parameters.x30_, parameters.x34_, parameters.x38_, parameters.x3c_, parameters.x40_,
        parameters.x1c_, parameters.x48_, parameters.x4c_,
        NPathFind::build_creature_filter_flags(parameters.mPathFindCreatureFilterFlags),
        EPathFindBuilderType(parameters.mPathFindBuilderType), 0, CPFRegion::kRP_Unknown0, 0.f,
        CPFArea::ENearGroundCheckFilter(0), 0.f);
    mSearch.reset(NEW CPathFindSearch(search));
  }
  mSearch->SetXC86(GetNavigationParameters().x3d_);
  mSearch->SetInAir(GetNavigationParameters().x36_);
  mSearch->ConnectPathSearchResult(
      CPathFindSearch::TResultCallback(this, &CPathFindGOC::NotifyPathSearchResult));
  if (GetNavigationParameters().x39_) {
    const CPathFindPathAvoidance avoidance(skPathMarkHeight);
    mPathAvoidance = avoidance;
    mSearch->SetXC7C(1);
  }
  if (GetData().mPathFindRegionParameters.mPathFindRegionFlags.x8_) {
    const CPathFindPointSearch search(areas);
    mPointSearch.reset(NEW CPathFindPointSearch(search));
  }
}

void CPathFindGOC::HandleOnTargetChanged(CStateManager& mgr, TUniqueId target) {
  if (mSearch->GetObstructionTarget() == mTargetId) {
    mSearch->SetObstructionTarget(kInvalidPFGameUniqueId);
  }
  mTargetId = target;
}

inline void CPathFindGOC::ResetState() {
  mHeightOfFloor.clear();
  mTargetId = kInvalidUniqueId;
  mShortestLookAhead = 0.f;
  mLongestLookAhead = skLongestLookAhead;
  mMinimumJumpDistance2D = GetNavigationParameters().x4_;
  mJumpLookAhead = JumpLookAheadOf(GetNavigationParameters());
  mOffMeshTime = 0.f;
  mPathMeshAvoidanceFlags = GetNavigationParameters().x38_;
  ResetAvoidanceFilter();
  mAvoidanceFilterOverride.clear();
  mIsPathFinding = false;
  mIsOffMesh = false;
  mSearch->SetInAir(GetNavigationParameters().x36_);
  ClearMyPath(-1);
}

void CPathFindGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) { ResetState(); }

void CPathFindGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->BeforeThink().Connect(mBeforeThinkSlot);
  mBeforeThinkSlot.SetActive(IsReallyActive());
  mPathFindAreaUnloadedSlot = mgr.AreaManager()->ConnectPathFindAreaUnloaded(
      TFunctorR< void, CStateManager&, const CPFArea& >(this, &CPathFindGOC::OnPathFindAreaUnload));
}

void CPathFindGOC::OnPathFindAreaUnload(CStateManager& mgr, const CPFArea& area) {
  mSearch->OnPathFindAreaUnload(area);
  ClearMyPath(area.GetIndex());
}

void CPathFindGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  CGameArea& gameArea = *EntityGOC()->GetArea();
  if (const CPFArea* const area = NPathFind::CPFAreaFromGameArea(gameArea)) {
    SetArea(area);
  }
  if (GetData().x98_) {
    NPathFind::SetPathFindSearchAreaFromPointWR(mgr, EntityGOC()->Placement().mTranslation, *mSearch,
                                                mPointSearch.get());
  }
  if (gameArea.GetRoomType() == 2 || gameArea.GetRoomType() == 1 || GetData().x99_) {
    mSearch->SetSearchesOtherAreas(true);
    mSearchAreaRequest = RequestTask(mgr, kAITT_PathFindArea, 0.f, skShortTaskDelay);
  }
  if (mSearch->IsInAir()) {
    TryUpdateHeightOfFloor(mgr, kAITS_Soon);
  }

  if (GetNavigationParameters().x35_) {
    if (const CAnimationControllerGOC* const animation =
            FindComponent< CAnimationControllerGOC >(mgr, *EntityGOC(), 0xbca078f7)) {
      mCanTurnOnGround = false;
      mCanTurnInAir = false;
      bool hasTurns = false;
      if (const CPASDatabase* const database = animation->GetProxy()->GetAnimationData().GetGraph()->GetParamDatabase()) {
        const CPASAnimState* const state = database->GetAnimState(skTurnState);
        for (uint i = 0; i < uint(state->GetNumAnims()); ++i) {
          const int kind = state->GetAnimParmDataByIndex(i, skTurnKindParameter).GetEnumValue();
          if (kind == 3 || kind == 4) {
            mCanTurnInAir = true;
          } else if (kind == 1) {
            mCanTurnOnGround = true;
          }
        }
        hasTurns = state->GetNumAnims() != 0;
      }
      if (!mCanTurnOnGround && !mCanTurnInAir) { // they don't say which
        mCanTurnOnGround = hasTurns;
        mCanTurnInAir = hasTurns;
      }
    }
  }
}

void CPathFindGOC::SetArea(const CPFArea* area) const {
  const int index = area->GetIndex();
  mSearch->SetArea(index);
  if (mPointSearch.get() != nullptr) {
    mPointSearch->SetArea(index);
  }
}

const CVector3f& CPathFindGOC::GetTranslation() const { return EntityGOC()->Placement().mTranslation; }

void CPathFindGOC::TryUpdateHeightOfFloor(CStateManager& mgr, EAITaskScheduling scheduling) {
  if (!mHeightOfFloorRequest.valid() || mHeightOfFloorRequest->IsExpired(mgr)) {
    const float shortest = scheduling == kAITS_Later ? skShortTaskDelay : 0.f;
    const float longest = scheduling == kAITS_Later ? skLongTaskDelay : skShortTaskDelay;
    mHeightOfFloorRequest = RequestTask(mgr, kAITT_HeightOfFloor, shortest, longest);
  }
  if (mHeightOfFloorRequest.valid() && mHeightOfFloorRequest->TryExecute(mgr)) {
    const CFixedLengthRay ray(EntityGOC()->Placement().mTranslation,
                              static_cast< const CUnitVector3f& >(CVector3f::skDownVector), skFloorRayLength);
    NPhysicsCollision::SRayResult result;
    if (NPhysicsCollision::RayIntersection(*mgr.PhysicsWorld(), ray, skFloorFilter, result)) {
      if (NCollisionUtils::is_floor(result.mMaterial, static_cast< const CUnitVector3f& >(result.mNormal))) {
        mHeightOfFloor = ray.GetStart().GetY() + result.mDistance * ray.GetDirection().GetY();
      }
    } else {
      mHeightOfFloor.clear();
    }
  }
}

void CPathFindGOC::ClearMyPath(int area) {
  if (mPathAvoidance.valid()) {
    mPathAvoidance->ClearMyMarks(*this, area);
  }
}

void CPathFindGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (mSearch->SearchesOtherAreas()) {
      UpdatePathFindSearchArea(mgr);
    }
  } else {
    CancelRequest(mgr, mHeightOfFloorRequest);
    CancelRequest(mgr, mOffMeshRequest);
    CancelRequest(mgr, mSearchAreaRequest);
  }
  mBeforeThinkSlot.SetActive(IsReallyActive());
}

void CPathFindGOC::UpdatePathFindSearchArea(CStateManager& mgr) {
  if (!mSearchAreaRequest.valid() || mSearchAreaRequest->IsExpired(mgr)) {
    mSearchAreaRequest = RequestTask(mgr, kAITT_PathFindArea, skShortTaskDelay, skLongTaskDelay);
  }
  if (mSearchAreaRequest.valid() && mSearchAreaRequest->TryExecute(mgr)) {
    const int lastArea = mSearch->GetAreaIndex();
    const CPathFindSearch::TPoints& points = mSearch->GetWayPoints();
    int area = points.size() > 0 ? points[0].GetLinkArea() : -1;
    if (area == -1) {
      const CVector3f position = EntityGOC()->Placement().mTranslation;
      NPathFind::SetPathFindSearchAreaFromPointWR(mgr, position, *mSearch, mPointSearch.get());
      area = mSearch->GetAreaIndex();
    }
    if (area != lastArea && mIsOffMesh) {
      CancelRequest(mgr, mOffMeshRequest);
      mOffMeshRequest = RequestTask(mgr, kAITT_PathFindArea, 0.f, skShortTaskDelay);
    }
    mSearchAreaRequest.clear();
  }
}

NGeneration::EResetResult CPathFindGOC::ResetForGeneration(CStateManager& mgr,
                                                           const NGeneration::SGenerateOptions& options) {
  ResetState();
  return NGeneration::EResetResult(0);
}

float CPathFindGOC::GetLookAheadDistance() const {
  const float distance =
      mSearch->ExecutingJump() ? GetNavigationParameters().x8_ : GetNavigationParameters().x0_;
  return CMath::FastMin(CMath::FastMax(distance, mShortestLookAhead), mLongestLookAhead);
}

void CPathFindGOC::RestoreObstructionFlags() {
  mSearch->SetObstructions(NPathFind::build_obstruction_flags(GetData().mPathFindRegionParameters.x11_));
  mSearch->SetIgnorableObstructionFlags(
      NPathFind::build_obstruction_flags(GetData().mPathFindRegionParameters.x16_));
}

void CPathFindGOC::RestoreCreatureFilterFlags() {
  mSearch->SetCreatureMask(NPathFind::build_creature_filter_flags(
      GetData().mPathFindRegionParameters.mPathFindCreatureFilterFlags));
}

void CPathFindGOC::RestoreRegionFlags() {
  mSearch->SetFlags(NPathFind::build_region_flags(GetData().mPathFindRegionParameters.mPathFindRegionFlags));
}

void CPathFindGOC::AdjustCreatureUp(const CStateManager& mgr, CVector3f& position, const CEntityGOC* target,
                                    rstl::optional_object< float > height) const {
  if (!mSearch->IsInAir()) {
    return;
  }
  float up;
  if (height.valid()) {
    up = *height;
  } else {
    up = GetNavigationParameters().x1c_;
    const rstl::optional_object< float > floor = mHeightOfFloor;
    if (floor.valid()) {
      position.SetY(*floor);
    }
    if (target != nullptr) {
      const CVector3f& targetPosition = target->Placement().mTranslation;
      if (NActorTargeting::IsPlayerJumping(mgr, *target)) {
        float aboveMesh;
        if (mSearch->GetHeightOfPointAboveMesh(targetPosition, aboveMesh, 0.f, 0, 0) == kPSR_Success) {
          position.SetY(CMath::FastMax(position.GetY(), aboveMesh));
        }
      } else {
        position.SetY(targetPosition.GetY());
      }
      if (GetNavigationParameters().x37_) {
        up = AsReal(GetNavigationParameters().x20_);
      }
    }
  }
  position.SetY(position.GetY() + up);
}

bool CPathFindGOC::FacingPoint2D(const CVector3f& point, float angle) const {
  const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
  const CVector2f toPoint(point.GetX() - placement.mTranslation.GetX(),
                          point.GetZ() - placement.mTranslation.GetZ());
  const CVector2f forward(placement.mTransform.Get(0, 2), placement.mTransform.Get(2, 2));
  return CVector2f::IsAngleBetweenLessThan(toPoint, forward, CRelAngle::FromRadians(angle));
}

void CPathFindGOC::NotifyPathSearchResult(EPathSearchResult result) {
  if (result == kPSR_InvalidArea || result == kPSR_NoSourcePoint) {
    mIsOffMesh = true;
  }
}

void CPathFindGOC::UpdateOffMeshTime(CStateManager& mgr) {
  if (!mOffMeshRequest.valid() || mOffMeshRequest->IsExpired(mgr)) {
    mOffMeshRequest = RequestTask(mgr, kAITT_PathFindArea, skShortTaskDelay, skLongTaskDelay);
  }
  if (mOffMeshRequest.valid() && mOffMeshRequest->TryExecute(mgr)) {
    const CVector3f position = EntityGOC()->Placement().mTranslation;
    float height = 0.f;
    uint flags = mSearch->GetRegionFlags();
    if ((flags & 2) == 0 || !mSearch->IsInAir()) {
      flags &= ~0x18;
    }
    if (mSearch->GetHeightOfPointAboveMesh(position, height, 0.f, flags, 0) != kPSR_Success) {
      const uint frames = mgr.GetFrameCount() - mOffMeshRequest->GetFrameRequestedIn() + 1;
      mOffMeshTime += CGameArchitectureSupport::GetSimulationTimeStep() * float(frames);
    } else {
      mOffMeshTime = 0.f;
    }
    mOffMeshRequest.clear();
  }
}

rstl::single_ptr< ISlot > CPathFindGOC::ConnectDeletingCallback(TFunctorR< void, CStateManager& > callback) {
  return mDeleting.Connect(callback);
}

void CPathFindGOC::MarkMyPath() {
  if (mPathAvoidance.valid()) {
    mPathAvoidance->MarkMyPath(*this);
  }
}

void CPathFindGOC::MarkMySpot() {
  if (mPathAvoidance.valid()) {
    mPathAvoidance->MarkMySpot(*this);
  }
}

void CPathFindGOC::MarkThisSpot(const CVector3f& position) {
  if (mPathAvoidance.valid()) {
    mPathAvoidance->MarkThisSpot(*this, position);
  }
}

void CPathFindGOC::MarkThisArea(const CAABox& box) {
  if (mPathAvoidance.valid()) {
    mPathAvoidance->MarkThisArea(*this, box);
  }
}

bool CPathFindGOC::IsThisSpotMarked(const CVector3f& position) const {
  return mPathAvoidance.valid() && mPathAvoidance->IsThisSpotMarked(*this, position);
}

COMPONENT_CONSTRUCT(CPathFindGOC)
COMPONENT_SIZE(CPathFindGOC)
