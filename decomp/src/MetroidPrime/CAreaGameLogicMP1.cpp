#include "MetroidPrime/CAreaGameLogicMP1.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGameObjectSmallList.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/GameObjectSmallListsMP1.hpp"
#include "MetroidPrime/PathFinding/CPFAreaMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptAreaAttributesMP1.hpp"

template < typename T >
using CBlock = rstl::rc_ptr_private::rc_ptr_emplace_control_block< T >;
CHECK_SIZEOF(CBlock< TEntityMP1List >, 0x60);
CHECK_SIZEOF(CBlock< TActorMP1List >, 0x60);
CHECK_SIZEOF(CBlock< TPhysicsActorMP1List >, 0x60);
CHECK_SIZEOF(CBlock< TGameCameraMP1List >, 0x60);
CHECK_SIZEOF(CBlock< TListeningAiMP1List >, 0x60);
CHECK_SIZEOF(CBlock< TAiWaypointMP1List >, 0x60);
CHECK_SIZEOF(CBlock< TPlatformAndDoorMP1List >, 0x60);
CHECK_SIZEOF(CBlock< TDockMP1List >, 0x60);
CHECK_SIZEOF(CBlock< TGrapplePointMP1List >, 0x60);
CHECK_SIZEOF(CBlock< TRoomAcousticsMP1List >, 0x60);
CHECK_SIZEOF(CBlock< TTriggerMP1List >, 0x60);

CGameAreaPostConstructedMP1::CGameAreaPostConstructedMP1()
: mPath(nullptr)
, x20_(nullptr)
, mAreaAttributes(nullptr)
, mOcclusionState(NGameAreaMP1::kOS_Occluded)
, mOcclusionPinger(0)
, mOcclusionTime(5.f)
, mFinishedOccluding(false)
, mSkipOcclusionPing(false)
, mShouldRender(true)
, mThermalCurrent(0.f)
, mThermalSpeed(0.f)
, mThermalTarget(0.f)
, mWorldLightingLevel(1.f)
, mWorldLightingSpeed(0.f)
, mWorldLightingTarget(1.f)
, mWorldLightingSpeed2(0.f)
, mWorldLightingTarget2(1.f)
, mPlayerActorsLoading(0) {}

void CGameAreaPostConstructedMP1::AreaPreloaded(const CGameArea& area) {
  if (mPathToken.valid()) {
    mPath = (*mPathToken).GetT();
    mPath->SetTransform(area.GetTransform());
  }
}

// Where a value on its way to a target is next. How far it still is gets asked for another one, and the speed that is no
// longer needed isn't always its own: the game mixes them up for the light.
static inline float Approach(float value, float near, float target, float step, float& done) {
  if (__builtin_fabsf(target - near) < step) {
    done = 0.f;
    return target;
  }
  return target < value ? value - step : step + value;
}

CAreaGameLogicMP1::CAreaGameLogicMP1(CGameArea& area)
: IAreaGameLogic(area, '1RPM'), x15_(true), mWe2AssetId(CObjectId::Invalid()) {}

void CAreaGameLogicMP1::AliveUpdate(float dt) {
  if (mPostConstructed.mOcclusionState == NGameAreaMP1::kOS_Occluded) {
    mPostConstructed.mOcclusionTime += dt;
  } else {
    mPostConstructed.mOcclusionTime = 0.f;
  }
  UpdateThermalHeat(dt);
  UpdateWorldLight(dt);
}

void CAreaGameLogicMP1::UpdateThermalHeat(float dt) {
  CGameAreaPostConstructedMP1& post = mPostConstructed;
  if (post.mThermalSpeed != 0.f) {
    post.mThermalCurrent = Approach(post.mThermalCurrent, post.mThermalCurrent, post.mThermalTarget,
                                    post.mThermalSpeed * dt, post.mThermalSpeed);
  }
}

// The darker of the two fades counts, or the only one.
void CAreaGameLogicMP1::UpdateWorldLight(float dt) {
  CGameAreaPostConstructedMP1& post = mPostConstructed;
  const float level = post.mWorldLightingLevel;
  const bool first = post.mWorldLightingSpeed != 0.f;
  float next = level;
  if (first) {
    next = Approach(level, level, post.mWorldLightingTarget, post.mWorldLightingSpeed * dt,
                    post.mWorldLightingSpeed2);
  }
  if (post.mWorldLightingSpeed2 != 0.f) {
    const float second = Approach(level, next, post.mWorldLightingTarget2,
                                  post.mWorldLightingSpeed2 * dt, post.mWorldLightingSpeed2);
    next = !first || second < next ? second : next;
  }
  if (!(__builtin_fabsf(level - next) < 1e-5f)) {
    post.mWorldLightingLevel = next;
  }
}

void CAreaGameLogicMP1::AreaPreloaded(CStateManager&) { mPostConstructed.AreaPreloaded(mArea); }

void CAreaGameLogicMP1::AreaLoaded(CStateManager& mgr) {
  if (mArea.IsGlobalArea() || mArea.GetRoomType() == NGameArea::kRT_Zone ||
      mArea.GetRoomType() == NGameArea::kRT_Unknown2) {
    SetOcclusionState(mgr, NGameAreaMP1::kOS_Visible);
  }
  SetSceneActiveState(mgr, GetOcclusionState() == NGameAreaMP1::kOS_Visible);
}

void CAreaGameLogicMP1::SetOcclusionState(CStateManager& mgr, NGameAreaMP1::EOcclusionState state) {
  if (!mArea.IsFullyLoaded()) {
    return;
  }
  if (mPostConstructed.mOcclusionState != state) {
    if (state == NGameAreaMP1::kOS_Occluded) {
      mPostConstructed.mFinishedOccluding = false;
      RemoveStaticGeometry();
    } else {
      AddStaticGeometry();
    }
  }
  SetSceneActiveState(mgr, state == NGameAreaMP1::kOS_Visible);
}

void CAreaGameLogicMP1::SetSceneActiveState(CStateManager& mgr, bool active) {
  CSceneProxy* scene = mArea.GetSceneProxy().get();
  if (scene != nullptr && scene->IsActive() != active) {
    scene->SetActive(active);
    mArea.SceneVisibility().Emit(mgr, active);
  }
}

NGameAreaMP1::EOcclusionState CAreaGameLogicMP1::GetOcclusionState() const {
  return mArea.IsFullyLoaded() ? mPostConstructed.mOcclusionState : NGameAreaMP1::kOS_Occluded;
}

// A few at a time, and not at all while another area needs it.
bool CAreaGameLogicMP1::AreaUnloading(CStateManager& mgr) {
  if (mgr.AreaManager()->HasAnyActiveChildAreas(mArea.GetAssetId())) {
    return false;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (const TEntityMP1List* list = static_cast< const TEntityMP1List* >(GameObjectSmallList(kGOL_All))) {
    int left = 60;
    uint active = 0;
    typedef rstl::intrusive_list< TSmallListAccessor< IMP1EntityBaseGOC, &IMP1EntityBaseGOC::mLinkEntityMP1 > > TList;
    for (IMP1EntityBaseGOC* it = list->GetObjects().first(); it != nullptr; it = TList::next(*it)) {
      if (left-- == 0) {
        return false;
      }
      const bool ai = it->mIsAi;
      if (active >= 2 && ai) {
        return false;
      }
      logic.DeleteObjectRequest(*it->EntityMP1());
      active += ai;
    }
  }
  return true;
}

IGameObjectSmallList* CAreaGameLogicMP1::GameObjectSmallList(EGameObjectListMP1 list) {
  return mArea.GameObjectSmallListByIndex(NGameObjectList::kSL_Count + list);
}

void CAreaGameLogicMP1::UpdatePathFindAreaTransform() {
  if (mPostConstructed.mPath != nullptr) {
    mPostConstructed.mPath->SetTransform(mArea.GetTransform());
  }
}

static inline rstl::optional_object< TToken< CPFAreaMP1 > > FindPath(const CObjectTag& tag) {
  if (tag.GetId() != gkInvalidAssetId) {
    return TToken< CPFAreaMP1 >(gpResourceStore->GetObj(tag));
  }
  return rstl::optional_object< TToken< CPFAreaMP1 > >();
}

void CAreaGameLogicMP1::BeginLoadingContent() {
  mTokens.reserve(1);
  if (mArea.GetLegacyPathfindingId() != gkInvalidAssetId) {
    mPostConstructed.mPathToken =
        FindPath(CObjectTag('LPTH', mArea.GetLegacyPathfindingId(), mArea.GetAssetId(), nullptr));
    (*mPostConstructed.mPathToken).Lock();
    mTokens.push_back(*mPostConstructed.mPathToken);
  }
}

bool CAreaGameLogicMP1::UpdateLoadingContent() {
  for (rstl::vector< CToken >::const_iterator it = mTokens.begin(); it != mTokens.end(); ++it) {
    if (!it->HasLoaded()) {
      return true;
    }
  }
  return false;
}

void CAreaGameLogicMP1::BeginUnloadingContent() {
  mPostConstructed.mPathToken.clear();
  mTokens = rstl::vector< CToken >();
}

bool CAreaGameLogicMP1::UpdateUnloadingContent() { return false; }

void CAreaGameLogicMP1::CacheTokenList(rstl::vector< CToken >& tokens) {
  if (!mTokens.empty()) {
    tokens.reserve(tokens.size() + mTokens.size());
    tokens.insert_into(tokens.end(), mTokens.size(), mTokens.begin());
  }
}

TGameObjectSmallLists CAreaGameLogicMP1::BuildAdditionalObjectSmallLists() const {
  TGameObjectSmallLists lists;
  lists.resize(kGOL_Max);
  lists[kGOL_All] = rstl::make_ncrc_ptr< TEntityMP1List >();
  lists[kGOL_Actor] = rstl::make_ncrc_ptr< TActorMP1List >();
  lists[kGOL_PhysicsActor] = rstl::make_ncrc_ptr< TPhysicsActorMP1List >();
  lists[kGOL_GameCamera] = rstl::make_ncrc_ptr< TGameCameraMP1List >();
  lists[kGOL_ListeningAi] = rstl::make_ncrc_ptr< TListeningAiMP1List >();
  lists[kGOL_AiWaypoint] = rstl::make_ncrc_ptr< TAiWaypointMP1List >();
  lists[kGOL_PlatformAndDoor] = rstl::make_ncrc_ptr< TPlatformAndDoorMP1List >();
  lists[kGOL_Dock] = rstl::make_ncrc_ptr< TDockMP1List >();
  lists[kGOL_GrapplePoint] = rstl::make_ncrc_ptr< TGrapplePointMP1List >();
  lists[kGOL_RoomAcoustics] = rstl::make_ncrc_ptr< TRoomAcousticsMP1List >();
  lists[kGOL_Trigger] = rstl::make_ncrc_ptr< TTriggerMP1List >();
  return lists;
}

void CAreaGameLogicMP1::OnObjectCreated(CStateManager& mgr, CEntityMP1& entity) {
  for (int i = 0; i < kGOL_Max; ++i) {
    if (IGameObjectSmallList* list = GameObjectSmallList(EGameObjectListMP1(i))) {
      list->AddObject(mgr.ObjectManager(), *entity.GetOwnerGOC(), true);
    }
  }
}

void CAreaGameLogicMP1::OnObjectDeleted(CEntityMP1& entity) {
  for (int i = 0; i < kGOL_Max; ++i) {
    if (IGameObjectSmallList* list = GameObjectSmallList(EGameObjectListMP1(i))) {
      list->RemoveObject(*entity.GetOwnerGOC());
    }
  }
}

const IGameObjectSmallList* CAreaGameLogicMP1::GetGameObjectSmallList(EGameObjectListMP1 list) const {
  return mArea.GetGameObjectSmallListByIndex(NGameObjectList::kSL_Count + list);
}

// Unlike the GameCube game's, the lighting level becomes the target of the heat's fade.
void CAreaGameLogicMP1::SetAreaAttributes(CScriptAreaAttributesMP1* attributes) {
  mPostConstructed.mAreaAttributes = attributes;
  if (attributes != nullptr) {
    mPostConstructed.mThermalCurrent = attributes->GetThermalHeat();
    mPostConstructed.mThermalTarget = attributes->GetWorldLightingLevel();
  }
}

void CAreaGameLogicMP1::PreRender() {
  if (mPostConstructed.mSkipOcclusionPing) {
    mPostConstructed.mSkipOcclusionPing = false;
  } else {
    PingOcclusionState();
  }
}

void CAreaGameLogicMP1::PingOcclusionState() {
  if (mPostConstructed.mOcclusionState == NGameAreaMP1::kOS_Occluded) {
    mPostConstructed.PingOcclusion();
  }
}

bool CAreaGameLogicMP1::IsFinishedOccluding() const {
  return mPostConstructed.mOcclusionState != NGameAreaMP1::kOS_Occluded || mPostConstructed.mFinishedOccluding;
}

void CAreaGameLogicMP1::RemoveStaticGeometry() {
  if (mArea.IsFullyLoaded()) {
    mPostConstructed.SetOcclusionState(NGameAreaMP1::kOS_Occluded);
  }
}

void CAreaGameLogicMP1::AddStaticGeometry() { mPostConstructed.SetOcclusionState(NGameAreaMP1::kOS_Visible); }

bool CAreaGameLogicMP1::GetShouldRender() const {
  const CSceneProxy* scene = mPostConstructed.mShouldRender ? mArea.GetSceneProxy().get() : nullptr;
  return scene != nullptr && scene->IsActive();
}

void CAreaGameLogicMP1::SetShouldRender(CStateManager& mgr, bool render) {
  if (mArea.GetSceneProxy().get() == nullptr) {
    mPostConstructed.mShouldRender = false;
    return;
  }
  mPostConstructed.mShouldRender = render && mPostConstructed.mOcclusionState == NGameAreaMP1::kOS_Visible;
  SetSceneActiveState(mgr, mPostConstructed.mShouldRender);
}

float CAreaGameLogicMP1::GetOcclusionTime() const {
  return mArea.IsFullyLoaded() ? mPostConstructed.mOcclusionTime : 0.f;
}

void CAreaGameLogicMP1::OtherAreaOcclusionChanged() {
  if (mPostConstructed.mOcclusionPinger == 3 && mPostConstructed.mOcclusionState == NGameAreaMP1::kOS_Occluded) {
    mPostConstructed.mFinishedOccluding = true;
  }
}

void CAreaGameLogicMP1::SetThermalHeatFade(float speed, float target) {
  mPostConstructed.mThermalSpeed = speed;
  mPostConstructed.mThermalTarget = target;
}

void CAreaGameLogicMP1::SetWorldLightFade(float speed, float target) {
  mPostConstructed.mWorldLightingSpeed = speed;
  mPostConstructed.mWorldLightingTarget = target;
}

void CAreaGameLogicMP1::SetSecondaryWorldLightFade(float speed, float target) {
  mPostConstructed.mWorldLightingSpeed2 = speed;
  mPostConstructed.mWorldLightingTarget2 = target;
}

// Nothing at full light, all of it from 0.7 down.
float CAreaGameLogicMP1::GetWorldLightExposureBias(float scale) const {
  const float level = CMath::FastMax(0.7f, mPostConstructed.mWorldLightingLevel);
  const float dark = level - 1.f >= 0.f ? 0.f : 1.f - level;
  return scale / 0.3f * dark;
}

float CAreaGameLogicMP1::GetXrayLight() const {
  return mPostConstructed.mAreaAttributes != nullptr ? mPostConstructed.mAreaAttributes->GetXrayLight() : 1.f;
}

NGameAreaMP1::EEnvFxType CAreaGameLogicMP1::GetEnvFxType() const {
  if (mPostConstructed.mAreaAttributes != nullptr && mPostConstructed.mOcclusionState == NGameAreaMP1::kOS_Visible) {
    return mPostConstructed.mAreaAttributes->GetEnvFxType();
  }
  return NGameAreaMP1::kEFX_None;
}

CAreaGameLogicMP1::~CAreaGameLogicMP1() {}
