#include "MetroidPrime/Components/CRespawnGOC.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/CValidConnectionPredicate.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Components/CGroupSpawnGOC.hpp"
#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CTouchGOC.hpp"
#include "MetroidPrime/NContainerUtils.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSpawnOverride.hpp"

// The names are guesses.
static const NScriptMsg::EScriptAction skSA_ActivateComponent = {'ACMP'};
static const NScriptMsg::EScriptAction skSA_DeactivateComponent = {'ICMP'};
static const NScriptMsg::EScriptEvent skSE_Deactivate = {0x954743fc};
static const NScriptMsg::EScriptEvent skSE_Activate = {0xc2d62b8c};
static const NScriptMsg::EScriptEvent skSE_Reset = {0x2b8bae1e};
static const NScriptMsg::EScriptEvent skSE_Despawn = {0x4a2cb3dc};
static const NScriptMsg::EScriptEvent skSE_Generated = {0x3b901efc};
static const NScriptMsg::EScriptEvent skSE_Leash = {0x3cf8c2d4};
static const NScriptMsg::EScriptEvent skSE_Delete = {0x9c5a26ce};
static const NScriptMsg::EScriptLink skSL_Child = {0x8a03697c};
static const NScriptMsg::EScriptLink skSL_NeedsTimeToDespawn = {0x7fa9ee66};
static const NScriptMsg::EScriptLink skSL_Touch = {0x7c01290c};
static const NScriptMsg::EScriptLink skSL_LeashPoint = {0x4e81efd5};
static const EComponentInterfaceType skTouchInterface = EComponentInterfaceType(0x3f069be4);
static const EComponentInterfaceType skRespawnInterface = EComponentInterfaceType(0x9373fec0);
static const EComponentInterfaceType skPathFindInterface = EComponentInterfaceType(0xd0368513);
static const EGOComponentType skResetObjectType = EGOComponentType(0x7db10f4c);

namespace {
// Those that come back only count while they are there. The name is a guess.
class CIsActiveChildPredicate : public CValidConnectionPredicate {
public:
  bool IsValid(const CStateManagerObject& objects, TUniqueId id) const override {
    const CEntityGOC* const entity = CEntityGOC::CastToConstPtr(objects.GetComponentById(id));
    if (entity == nullptr || !entity->IsReallyActive()) {
      return false;
    }
    const CRespawnGOC* const respawn = CRespawnGOC::CastToConstPtr(
        objects.GetComponentById(entity->GetFirstComponentByInterfaceType(objects, skRespawnInterface)));
    return respawn == nullptr || respawn->IsActive();
  }
};
} // namespace

static inline bool IsAboutZero(float value) {
  return __builtin_fabsf(value) < 0.00001f;
}
static CAABox BoxAround(const CVector3f& point) {
  return CAABox(point - CVector3f(0.1f, 0.1f, 0.1f), point + CVector3f(0.1f, 0.1f, 0.1f));
}

COMPONENT_CASTS_SOURCE(CRespawnGOC, 0x9373fec0)

COMPONENT_TYPE_SOURCE(CRespawnGOC, 0x9373fec0)

COMPONENT_INTERFACE_SOURCE(CRespawnGOC, 0x9373fec0)

void CRespawnGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x15c77cc7:
    OnAction_IsDead(mgr, msg);
    break;
  case 0x35c6f3aa:
    OnAction_ResetFSM(mgr, msg);
    break;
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
  case 0x64dd110b:
    OnAction_ForceDespawn(mgr, msg);
    break;
  case 0xb494dc19:
    OnAction_NotifyLeashEnded(mgr, msg);
    break;
  case 0xb72b0172:
    OnAction_EnableGroupDespawn(mgr, msg);
    break;
  case 0xd7089f53:
    OnAction_DisableGroupDespawn(mgr, msg);
    break;
  }
}

void CRespawnGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

void CRespawnGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CRespawnGOC::CRespawnGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CRespawnGOC::Think)
, mData(SLdrRespawn::MakeCopy(Properties< SLdrRespawn >()))
, mFSM(CFSMData::BuildFromScriptData(Properties< SLdrRespawn >().x8_))
, mGroup(kInvalidUniqueId)
, mTouch(kInvalidUniqueId)
, mDespawnTimer(0.f)
, mRespawnTimer(0.f)
, mLeashTimer(0.f)
, mState(kS_Waiting)
, mIsDead(false)
, mGroupSpawnAllowed(false)
, mGroupDespawnAllowed(false)
, mDespawnForced(false)
, mDespawnFinished(false)
, mUseGroupSpawn(false)
, mUseGroupDespawn(false)
, mGroupDespawnEnabled(true)
, mGenerated(false)
, mUseGroupPosition(false)
, mWasDespawned(false)
, mLeashing(false)
, mDespawning(false)
, mLeashToGroup(false) {
  mDespawnTimer = mData.x20_;
  mRespawnTimer = mData.x2c_;
  mHasPadding = !IsAboutZero(mData.x30_) || !IsAboutZero(mData.x34_);
}

CRespawnGOC::~CRespawnGOC() {}

void CRespawnGOC::OnAction_IsDead(CStateManager& mgr, const CScriptMsg& msg) {
  mIsDead = true;
  mState = kS_Dead;
}

void CRespawnGOC::OnAction_ForceDespawn(CStateManager& mgr, const CScriptMsg& msg) {
  mDespawnForced = true;
}

void CRespawnGOC::OnAction_ResetFSM(CStateManager& mgr, const CScriptMsg& msg) {
  mController->ResetStateMachine(mgr, rstl::optional_object< CFSMController::VariableOverrides >());
}

inline CGroupSpawnGOC* CRespawnGOC::Group(CStateManager& mgr) const {
  return mGroup == kInvalidUniqueId ? nullptr
                                    : static_cast< CGroupSpawnGOC* >(mgr.ObjectManager().ComponentById(mGroup));
}

void CRespawnGOC::OnAction_DisableGroupDespawn(CStateManager& mgr, const CScriptMsg& msg) {
  mGroupDespawnEnabled = false;
  if (CGroupSpawnGOC* const group = Group(mgr)) {
    group->IgnoreMember(mgr, GetUniqueId());
  }
}

void CRespawnGOC::OnAction_EnableGroupDespawn(CStateManager& mgr, const CScriptMsg& msg) {
  mGroupDespawnEnabled = true;
  ClearGroupState(mgr);
}

void CRespawnGOC::OnAction_NotifyLeashEnded(CStateManager& mgr, const CScriptMsg& msg) {
  mLeashing = false;
}

void CRespawnGOC::Think(CStateManager& mgr, float dt) {
  mController->Think(mgr, dt);
  switch (mState) {
  case kS_Waiting:
  case kS_Despawned:
  case kS_Dead:
    NotifyDespawnedUpdate(mgr);
    break;
  default:
    break;
  }
}

bool CRespawnGOC::SetSpawnGroup(TUniqueId group) {
  if (mGroup != kInvalidUniqueId) {
    return false;
  }
  mGroup = group;
  return true;
}

void CRespawnGOC::OverrideData(CStateManagerObject& objects, const SLdrSpawnOverride& data) {
  if (data.x24_) {
    mUseGroupSpawn = true;
    mData.x4c_ = data.x27_;
    mData.x18_ = data.x0_;
    mData.x1c_ = data.x4_;
    if (data.x25_) {
      mUseGroupPosition = data.x26_;
      mData.x4c_ = data.x27_;
      mData.x18_ = data.x0_;
      mData.x1c_ = data.x4_;
    }
  }
  if (data.x28_) {
    mUseGroupDespawn = true;
    mData.x20_ = data.x8_;
    mData.x24_ = data.xc_;
    mData.x28_ = data.x10_;
  }
  if (data.x29_) {
    mData.x58_ = true;
    mData.x38_ = data.x14_;
    mData.x3c_ = data.x18_;
    mData.x40_ = data.x1c_;
    mData.x44_ = data.x20_;
    mData.x59_ = data.x2a_;
    mLeashToGroup = data.x2b_;
    if (mLeashToGroup) {
      const CGameObjectComponent* const group = objects.GetComponentById(mGroup);
      if (group != nullptr && group->EntityGOC() != nullptr) {
        mLeashPosition = group->EntityGOC()->Placement().mTranslation;
      }
    }
  }
}

void CRespawnGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mGenerated = info.mGenerated;
}

void CRespawnGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  CRandom16& random = EntityGOC()->GetArea()->Random();
  const CObjectId& area = EntityGOC()->GetAreaAssetId();
  mController.reset(NEW CFSMController(mFSM->GetData().x8_, random, area, 0));
  mController->InitializeStateMachine(mgr, CFSMController::kSF_No);
  if (!mGenerated) {
    mData.x4e_ = true;
  }
}

void CRespawnGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  InitializeData(mgr);
}

void CRespawnGOC::InitializeData(CStateManager& mgr) {
  mTouch = FindLinkedComponent(mgr.GetObjectManager(), skSL_Touch, skTouchInterface);
  mThinkSlot.SetActive(IsReallyActive());
  mSpawnPosition = EntityGOC()->Placement().mTranslation;
  const CGameObjectComponent* const point =
      mgr.GetObjectManager().GetComponentByIdEvenIfInLimbo(FindLinkedObject(mgr.GetObjectManager(), skSL_LeashPoint));
  mLeashPoint =
      point != nullptr && point->EntityGOC() != nullptr ? point->EntityGOC()->Placement().mTranslation : mSpawnPosition;
  mLeashPosition = mLeashPoint;
  SetUpFSM(mController->StateMachine());
  if (mGenerated) {
    QueueScriptMsgs(skSE_Generated, mgr);
  }
}

void CRespawnGOC::SetUpFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("UseEncounterSystem"), SFSMTriggerConnection::TCallback(this, &CRespawnGOC::UseEncounterSystem)},
      {FSM_NAME("UseSpawn"), SFSMTriggerConnection::TCallback(this, &CRespawnGOC::UseSpawn)},
      {FSM_NAME("UseDespawn"), SFSMTriggerConnection::TCallback(this, &CRespawnGOC::UseDespawn)},
      {FSM_NAME("CanSpawnOnScreen"), SFSMTriggerConnection::TCallback(this, &CRespawnGOC::CanSpawnOnScreen)},
      {FSM_NAME("CanInitiallySpawnOnScreen"),
       SFSMTriggerConnection::TCallback(this, &CRespawnGOC::CanInitiallySpawnOnScreen)},
      {FSM_NAME("PlayerSpawnDistanceGood"),
       SFSMTriggerConnection::TCallback(this, &CRespawnGOC::PlayerSpawnDistanceGood)},
      {FSM_NAME("IsDead"), SFSMTriggerConnection::TCallback(this, &CRespawnGOC::IsDead)},
      {FSM_NAME("RespawnTimeGood"), SFSMTriggerConnection::TCallback(this, &CRespawnGOC::RespawnTimeGood)},
      {FSM_NAME("DespawnDistanceGood"), SFSMTriggerConnection::TCallback(this, &CRespawnGOC::DespawnDistanceGood)},
      {FSM_NAME("FarDespawnDistanceGood"),
       SFSMTriggerConnection::TCallback(this, &CRespawnGOC::FarDespawnDistanceGood)},
      {FSM_NAME("DespawnTimeGood"), SFSMTriggerConnection::TCallback(this, &CRespawnGOC::DespawnTimeGood)},
      {FSM_NAME("RespawnAfterDespawn"), SFSMTriggerConnection::TCallback(this, &CRespawnGOC::RespawnAfterDespawn)},
      {FSM_NAME("RespawnAfterDeath"), SFSMTriggerConnection::TCallback(this, &CRespawnGOC::RespawnAfterDeath)},
      {FSM_NAME("WaitForDespawnAfterDeath"),
       SFSMTriggerConnection::TCallback(this, &CRespawnGOC::WaitForDespawnAfterDeath)},
      {FSM_NAME("RespectPlayerRespawnBreak"),
       SFSMTriggerConnection::TCallback(this, &CRespawnGOC::RespectPlayerRespawnBreak)},
      {FSM_NAME("PlayerOnRespawnBreak"), SFSMTriggerConnection::TCallback(this, &CRespawnGOC::PlayerOnRespawnBreak)},
      {FSM_NAME("WaitForChildren"), SFSMTriggerConnection::TCallback(this, &CRespawnGOC::WaitForChildren)},
      {FSM_NAME("HasActiveChild"), SFSMTriggerConnection::TCallback(this, &CRespawnGOC::HasActiveChild)},
      {FSM_NAME("UseGroupSpawn"), SFSMTriggerConnection::TCallback(this, &CRespawnGOC::UseGroupSpawn)},
      {FSM_NAME("UseGroupDespawn"), SFSMTriggerConnection::TCallback(this, &CRespawnGOC::UseGroupDespawn)},
      {FSM_NAME("GroupSpawnAllowed"), SFSMTriggerConnection::TCallback(this, &CRespawnGOC::GroupSpawnAllowed)},
      {FSM_NAME("GroupDespawnAllowed"), SFSMTriggerConnection::TCallback(this, &CRespawnGOC::GroupDespawnAllowed)},
      {FSM_NAME("DespawnForced"), SFSMTriggerConnection::TCallback(this, &CRespawnGOC::DespawnForced)},
      {FSM_NAME("DespawnFinished"), SFSMTriggerConnection::TCallback(this, &CRespawnGOC::DespawnFinished)},
      {FSM_NAME("IsPlayerAlive"), SFSMTriggerConnection::TCallback(this, &CRespawnGOC::IsPlayerAlive)},
      {FSM_NAME("IsOnScreen"), SFSMTriggerConnection::TCallback(this, &CRespawnGOC::IsOnScreen)},
      {FSM_NAME("IsInBonusRoom"), SFSMTriggerConnection::TCallback(this, &CRespawnGOC::IsInBonusRoom)},
      {FSM_NAME("WasRecentlyGenerated"), SFSMTriggerConnection::TCallback(this, &CRespawnGOC::WasRecentlyGenerated)},
      {FSM_NAME("PlayDespawnAnimationOffscreen"),
       SFSMTriggerConnection::TCallback(this, &CRespawnGOC::PlayDespawnAnimationOffscreen)},
      {FSM_NAME("LeashDistanceGood"), SFSMTriggerConnection::TCallback(this, &CRespawnGOC::LeashDistanceGood)},
      {FSM_NAME("FarLeashDistanceGood"), SFSMTriggerConnection::TCallback(this, &CRespawnGOC::FarLeashDistanceGood)},
      {FSM_NAME("LeashTimeGood"), SFSMTriggerConnection::TCallback(this, &CRespawnGOC::LeashTimeGood)},
      {FSM_NAME("CanLeash"), SFSMTriggerConnection::TCallback(this, &CRespawnGOC::CanLeash)},
      {FSM_NAME("PlayerInSameArea"), SFSMTriggerConnection::TCallback(this, &CRespawnGOC::PlayerInSameArea)},
      {FSM_NAME("LeashWhenPlayerLeavesArea"),
       SFSMTriggerConnection::TCallback(this, &CRespawnGOC::LeashWhenPlayerLeavesArea)},
      {FSM_NAME("UsingMultiAreaPathFind"),
       SFSMTriggerConnection::TCallback(this, &CRespawnGOC::UsingMultiAreaPathFind)},
  };
  machine.ConnectTriggers(triggers, 36);
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("ResetDespawnTimer"), SFSMFunctionConnection::TCallback(this, &CRespawnGOC::ResetDespawnTimer)},
      {FSM_NAME("IncrementDespawnTimer"), SFSMFunctionConnection::TCallback(this, &CRespawnGOC::IncrementDespawnTimer)},
      {FSM_NAME("ResetRespawnTimer"), SFSMFunctionConnection::TCallback(this, &CRespawnGOC::ResetRespawnTimer)},
      {FSM_NAME("IncrementRespawnTimer"), SFSMFunctionConnection::TCallback(this, &CRespawnGOC::IncrementRespawnTimer)},
      {FSM_NAME("Deactivate"), SFSMFunctionConnection::TCallback(this, &CRespawnGOC::Deactivate)},
      {FSM_NAME("Dead"), SFSMFunctionConnection::TCallback(this, &CRespawnGOC::Dead)},
      {FSM_NAME("Activate"), SFSMFunctionConnection::TCallback(this, &CRespawnGOC::Activate)},
      {FSM_NAME("Reset"), SFSMFunctionConnection::TCallback(this, &CRespawnGOC::Reset)},
      {FSM_NAME("Delete"), SFSMFunctionConnection::TCallback(this, &CRespawnGOC::Delete)},
      {FSM_NAME("RequestGroupSpawn"), SFSMFunctionConnection::TCallback(this, &CRespawnGOC::RequestGroupSpawn)},
      {FSM_NAME("RequestGroupDespawn"), SFSMFunctionConnection::TCallback(this, &CRespawnGOC::RequestGroupDespawn)},
      {FSM_NAME("CancelGroupRequest"), SFSMFunctionConnection::TCallback(this, &CRespawnGOC::CancelGroupRequest)},
      {FSM_NAME("ClearGroupState"), SFSMFunctionConnection::TCallback(this, &CRespawnGOC::ClearGroupState)},
      {FSM_NAME("Leash"), SFSMFunctionConnection::TCallback(this, &CRespawnGOC::Leash)},
      {FSM_NAME("IncrementLeashTimer"), SFSMFunctionConnection::TCallback(this, &CRespawnGOC::IncrementLeashTimer)},
      {FSM_NAME("ResetLeashTimer"), SFSMFunctionConnection::TCallback(this, &CRespawnGOC::ResetLeashTimer)},
  };
  machine.ConnectFunctions(functions, 16);
  const SFSMStateConnection states[] = {
      {FSM_NAME("Despawn"), SFSMStateConnection::TCallback(this, &CRespawnGOC::Despawn)},
  };
  machine.ConnectStates(states, 1);
}

void CRespawnGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  if (CGroupSpawnGOC* const group = Group(mgr)) {
    if (active) {
      group->ClearMemberState(GetUniqueId());
    } else {
      mIsDead = false;
      mGroupSpawnAllowed = false;
      mGroupDespawnAllowed = false;
      group->IgnoreMember(mgr, GetUniqueId());
      mController->ResetStateMachine(mgr, rstl::optional_object< CFSMController::VariableOverrides >());
    }
  }
  mThinkSlot.SetActive(active);
}

void CRespawnGOC::ClearGroupState(CStateManager& mgr) {
  if (CGroupSpawnGOC* const group = Group(mgr)) {
    group->ClearMemberState(GetUniqueId());
  }
}

bool CRespawnGOC::ShouldUpdateFSM(const CStateManager& mgr) const {
  return true;
}

void CRespawnGOC::NotifyDespawnedUpdate(CStateManager& mgr) {
  for (const TFunctorR< void, CStateManager& >& callback : mDespawnedCallbacks) {
    callback(mgr);
  }
}

void CRespawnGOC::ConnectDespawnedUpdate(const TFunctorR< void, CStateManager& >& callback) {
  NContainerUtils::make_room(mDespawnedCallbacks, mDespawnedCallbacks.size() + 1);
  mDespawnedCallbacks.push_back(callback);
}

void CRespawnGOC::RequestTimeAtDespawn(const CStateManager& mgr, TUniqueId id) {
  if (rstl::find(mBusy.begin(), mBusy.end(), id) == mBusy.end()) {
    NContainerUtils::make_room(mBusy, mBusy.size() + 1);
    mBusy.push_back(id);
  }
}

void CRespawnGOC::DoneWithRespawn(TUniqueId id) {
  const auto found = rstl::find(mBusy.begin(), mBusy.end(), id);
  if (found != mBusy.end()) {
    mBusy.erase(found);
  }
}

bool CRespawnGOC::UseEncounterSystem(CStateManager& mgr, const CFSMProperties& properties) const {
  return mData.x48_;
}

bool CRespawnGOC::UseSpawn(CStateManager& mgr, const CFSMProperties& properties) const {
  return mData.x48_ && mData.x49_;
}

bool CRespawnGOC::UseDespawn(CStateManager& mgr, const CFSMProperties& properties) const {
  return mData.x48_ && mData.x4f_;
}

bool CRespawnGOC::CanSpawnOnScreen(CStateManager& mgr, const CFSMProperties& properties) const {
  return mData.x4b_;
}

bool CRespawnGOC::CanInitiallySpawnOnScreen(CStateManager& mgr, const CFSMProperties& properties) const {
  return mData.x4a_;
}

bool CRespawnGOC::IsDead(CStateManager& mgr, const CFSMProperties& properties) const {
  return mIsDead;
}

bool CRespawnGOC::RespawnTimeGood(CStateManager& mgr, const CFSMProperties& properties) const {
  return mRespawnTimer >= mData.x2c_;
}

bool CRespawnGOC::DespawnDistanceGood(CStateManager& mgr, const CFSMProperties& properties) const {
  return GetDistanceFromPlayerSquared(mgr) >= mData.x24_ * mData.x24_;
}

bool CRespawnGOC::FarDespawnDistanceGood(CStateManager& mgr, const CFSMProperties& properties) const {
  return GetDistanceFromPlayerSquared(mgr) >= mData.x28_ * mData.x28_;
}

bool CRespawnGOC::DespawnTimeGood(CStateManager& mgr, const CFSMProperties& properties) const {
  return mDespawnTimer >= mData.x20_;
}

bool CRespawnGOC::RespawnAfterDespawn(CStateManager& mgr, const CFSMProperties& properties) const {
  return mData.x50_;
}

bool CRespawnGOC::RespawnAfterDeath(CStateManager& mgr, const CFSMProperties& properties) const {
  return mData.x52_;
}

bool CRespawnGOC::WaitForDespawnAfterDeath(CStateManager& mgr, const CFSMProperties& properties) const {
  return mData.x53_;
}

bool CRespawnGOC::RespectPlayerRespawnBreak(CStateManager& mgr, const CFSMProperties& properties) const {
  return mData.x55_;
}

bool CRespawnGOC::PlayerOnRespawnBreak(CStateManager& mgr, const CFSMProperties& properties) const {
  return mgr.GameData()->IsPlayerOnRespawnBreak();
}

bool CRespawnGOC::WaitForChildren(CStateManager& mgr, const CFSMProperties& properties) const {
  return mData.x56_;
}

bool CRespawnGOC::HasActiveChild(CStateManager& mgr, const CFSMProperties& properties) const {
  return HasLinkedObject_if(mgr.GetObjectManager(), skSL_Child, CIsActiveChildPredicate());
}

bool CRespawnGOC::UseGroupSpawn(CStateManager& mgr, const CFSMProperties& properties) const {
  return mUseGroupSpawn;
}

bool CRespawnGOC::UseGroupDespawn(CStateManager& mgr, const CFSMProperties& properties) const {
  return mUseGroupDespawn && mGroupDespawnEnabled;
}

bool CRespawnGOC::GroupSpawnAllowed(CStateManager& mgr, const CFSMProperties& properties) const {
  return mGroupSpawnAllowed;
}

bool CRespawnGOC::GroupDespawnAllowed(CStateManager& mgr, const CFSMProperties& properties) const {
  return mGroupDespawnAllowed;
}

bool CRespawnGOC::DespawnForced(CStateManager& mgr, const CFSMProperties& properties) const {
  return mDespawnForced;
}

bool CRespawnGOC::DespawnFinished(CStateManager& mgr, const CFSMProperties& properties) const {
  return mDespawnFinished;
}

bool CRespawnGOC::IsPlayerAlive(CStateManager& mgr, const CFSMProperties& properties) const {
  return !mData.x4e_ || mgr.GameData()->GetPlayer() != nullptr;
}

bool CRespawnGOC::IsOnScreen(CStateManager& mgr, const CFSMProperties& properties) const {
  return IsOnScreenAndVisible(mgr);
}

bool CRespawnGOC::IsInBonusRoom(CStateManager& mgr, const CFSMProperties& properties) const {
  return false;
}

bool CRespawnGOC::WasRecentlyGenerated(CStateManager& mgr, const CFSMProperties& properties) const {
  return mGenerated && !mWasDespawned;
}

bool CRespawnGOC::PlayDespawnAnimationOffscreen(CStateManager& mgr, const CFSMProperties& properties) const {
  return mData.x54_;
}

bool CRespawnGOC::FarLeashDistanceGood(CStateManager& mgr, const CFSMProperties& properties) const {
  return (mLeashPosition - EntityGOC()->Placement().mTranslation).MagSquared() >= mData.x3c_ * mData.x3c_;
}

bool CRespawnGOC::LeashTimeGood(CStateManager& mgr, const CFSMProperties& properties) const {
  return mLeashTimer >= mData.x40_;
}

bool CRespawnGOC::CanLeash(CStateManager& mgr, const CFSMProperties& properties) const {
  return mData.x58_;
}

bool CRespawnGOC::PlayerInSameArea(CStateManager& mgr, const CFSMProperties& properties) const {
  return EntityGOC()->GetAreaId() == mgr.AreaManager()->GetCurrentAreaId();
}

bool CRespawnGOC::LeashWhenPlayerLeavesArea(CStateManager& mgr, const CFSMProperties& properties) const {
  return mData.x59_;
}

inline float CRespawnGOC::GetDistanceSquared(const CVector3f& from, const CVector3f& to) const {
  const float x = from.GetX() - to.GetX();
  const float y = from.GetY() - to.GetY();
  const float z = from.GetZ() - to.GetZ();
  return mData.x4d_ ? x * x + z * z : x * x + y * y + z * z;
}

bool CRespawnGOC::PlayerSpawnDistanceGood(CStateManager& mgr, const CFSMProperties& properties) const {
  if (!mData.x4c_) {
    return true;
  }
  const CVector3f& position = GetTranslationForDistanceChecks(mgr, mUseGroupPosition);
  if (const CEntityGOC* const player = mgr.GameData()->GetPlayer()) {
    const float distance = GetDistanceSquared(position, player->Placement().mTranslation);
    return distance <= mData.x1c_ * mData.x1c_ && distance >= mData.x18_ * mData.x18_;
  }
  return false;
}

bool CRespawnGOC::LeashDistanceGood(CStateManager& mgr, const CFSMProperties& properties) const {
  const CVector3f& position = EntityGOC()->Placement().mTranslation;
  if (!((mLeashPosition - position).MagSquared() >= mData.x38_ * mData.x38_)) {
    return false;
  }
  if (const CEntityGOC* const player = mgr.GameData()->GetPlayer()) {
    return (position - player->Placement().mTranslation).MagSquared() > mData.x44_ * mData.x44_;
  }
  return true;
}

bool CRespawnGOC::UsingMultiAreaPathFind(CStateManager& mgr, const CFSMProperties& properties) const {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(
      EntityGOC()->GetFirstComponentByInterfaceType(mgr.GetObjectManager(), skPathFindInterface));
  return component != nullptr && static_cast< const CPathFindGOC* >(component)->GetSearch()->GetXC85();
}

void CRespawnGOC::ResetDespawnTimer(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  mDespawnTimer = 0.f;
}

void CRespawnGOC::IncrementDespawnTimer(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  if (!mgr.DisplayManager()->GetCameraManager()->IsInCinematicCamera()) {
    mDespawnTimer += dt;
  }
}

void CRespawnGOC::ResetRespawnTimer(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  mRespawnTimer = 0.f;
}

void CRespawnGOC::IncrementRespawnTimer(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  if (!mgr.DisplayManager()->GetCameraManager()->IsInCinematicCamera()) {
    mRespawnTimer += dt;
  }
}

inline void CRespawnGOC::SetOthersActive(CStateManager& mgr, NScriptMsg::EScriptAction action) {
  for (const TUniqueId id : EntityGOC()->GetComponentIds()) {
    if (id == GetUniqueId()) {
      continue;
    }
    if (CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id)) {
      component->OnActivationStateChange(mgr, CScriptMsg::Create(action, GetUniqueId(), id,
                                                                 rstl::rc_ptr< const SLdrActionPayload >(),
                                                                 NScriptMsg::EScriptEvent{0}));
    }
  }
}

void CRespawnGOC::Deactivate(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  if (mState == kS_Active || mState == kS_Dead) {
    mState = kS_Despawned;
    mWasDespawned = true;
  }
  QueueScriptMsgs(skSE_Deactivate, mgr);
  SetOthersActive(mgr, skSA_DeactivateComponent);
}

void CRespawnGOC::Dead(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  if (uint(mState) < 4) {
    mState = kS_Dead;
  }
  QueueScriptMsgs(skSE_Deactivate, mgr);
}

void CRespawnGOC::Activate(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  mState = kS_Active;
  if (mGenerated && !mWasDespawned) {
    CGroupSpawnGOC* const group = static_cast< CGroupSpawnGOC* >(mgr.ObjectManager().ComponentById(mGroup));
    if (group != nullptr && !group->IsGroupSpawned(mgr.GetObjectManager(), GetUniqueId())) {
      group->IgnoreMember(mgr, GetUniqueId());
    }
  }
  QueueScriptMsgs(skSE_Activate, mgr);
  SetOthersActive(mgr, skSA_ActivateComponent);
}

void CRespawnGOC::Reset(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  Reset(mgr);
}

void CRespawnGOC::Delete(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  mState = kS_Deleted;
  LeaveGroup(mgr);
  QueueScriptMsgs(skSE_Delete, mgr);
  mgr.ObjectManager().DeleteEntityRequest(*EntityGOC());
}

void CRespawnGOC::RequestGroupSpawn(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  if (CGroupSpawnGOC* const group = Group(mgr)) {
    group->RequestGroupSpawn(mgr, GetUniqueId());
  }
}

void CRespawnGOC::RequestGroupDespawn(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  if (CGroupSpawnGOC* const group = Group(mgr)) {
    group->RequestGroupDespawn(mgr, GetUniqueId());
  }
}

// The game asks for the opposite here.
void CRespawnGOC::CancelGroupRequest(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  if (CGroupSpawnGOC* const group = Group(mgr)) {
    group->RequestGroupDespawn(mgr, GetUniqueId());
  }
}

void CRespawnGOC::ClearGroupState(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  ClearGroupState(mgr);
}

void CRespawnGOC::Leash(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  QueueScriptMsgs(skSE_Leash, mgr);
  mLeashing = true;
}

void CRespawnGOC::IncrementLeashTimer(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  if (!mgr.DisplayManager()->GetCameraManager()->IsInCinematicCamera()) {
    mLeashTimer += dt;
  }
}

void CRespawnGOC::ResetLeashTimer(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  mLeashTimer = 0.f;
}

void CRespawnGOC::Despawn(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt) {
  switch (msg) {
  case kFSM_Activate:
    mDespawning = true;
    mDespawnFinished = false;
    FindLinkedObjects(mgr.GetObjectManager(), skSL_NeedsTimeToDespawn, mBusy);
    QueueScriptMsgs(skSE_Despawn, mgr);
    break;
  case kFSM_Update:
    if (mBusy.empty()) {
      mDespawnFinished = true;
    }
    break;
  case kFSM_Deactivate:
    mDespawnForced = false;
    mDespawnFinished = false;
    mWasDespawned = true;
    mDespawning = false;
    break;
  default:
    break;
  }
}

const CVector3f& CRespawnGOC::GetTranslationForDistanceChecks(const CStateManager& mgr, bool ofGroup) const {
  const CGameObjectComponent* const component = ofGroup ? mgr.GetObjectManager().GetComponentById(mGroup) : this;
  return component->EntityGOC()->Placement().mTranslation;
}

CAABox CRespawnGOC::GetBoxForFrustumCheck(const CStateManager& mgr, bool ofGroup) const {
  if (ofGroup) {
    return BoxAround(GetTranslationForDistanceChecks(mgr, true));
  }
  rstl::optional_object< CAABox > bounds;
  if (const CTouchGOC* const touch = CTouchGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTouch))) {
    bounds = touch->GetTouchBounds(mgr);
  } else {
    bounds = NEntityUtils::GetTouchBounds(*EntityGOC(), mgr);
    if (!bounds.valid()) {
      bounds = BoxAround(EntityGOC()->Placement().mTranslation);
    }
  }
  return mHasPadding ? bounds->MakePaddedAABox(CVector3f(mData.x30_, mData.x34_, mData.x30_)) : *bounds;
}

float CRespawnGOC::GetDistanceFromPlayerSquared(CStateManager& mgr) const {
  const CVector3f& position = GetTranslationForDistanceChecks(mgr, mUseGroupPosition);
  const CEntityGOC* const player = mgr.GameData()->GetPlayer();
  return player == nullptr ? 0.f : GetDistanceSquared(position, player->Placement().mTranslation);
}

bool CRespawnGOC::IsOnScreenAndVisible(const CStateManager& mgr) const {
  return NEntityUtils::IsBoxOnScreenAndVisible(mgr, GetBoxForFrustumCheck(mgr, false));
}

void CRespawnGOC::Reset(CStateManager& mgr) {
  if ((mIsDead && mData.x52_) || mData.x51_ || mLeashing) {
    QueueScriptMsgs(skSE_Reset, mgr);
    const TUniqueId id = EntityGOC()->GetFirstComponentByComponentType(skResetObjectType);
    if (id != kInvalidUniqueId) {
      if (CResetObjectGOC* const object = static_cast< CResetObjectGOC* >(mgr.ObjectManager().ComponentById(id))) {
        object->NotifyResetObject(mgr, NResetObject::SResetContext(0));
      }
    }
  }
  mIsDead = false;
  mGroupSpawnAllowed = false;
  mGroupDespawnAllowed = false;
  mGroupDespawnEnabled = true;
  mLeashing = false;
}

void CRespawnGOC::LeaveGroup(CStateManager& mgr) {
  if (CGroupSpawnGOC* const group = Group(mgr)) {
    group->RemoveFromGroup(mgr, GetUniqueId());
  }
}

NScriptMsg::EScriptEvent CRespawnGOC::GetDeActivateScriptEvent() {
  return skSE_Deactivate;
}

NScriptMsg::EScriptEvent CRespawnGOC::GetActivateScriptEvent() {
  return skSE_Activate;
}

// One that neither respawns nor despawns isn't made at all.
rstl::memory_description ComputeSizeForRespawnGOC(rstl::memory_description size, const SGOComponentInstanceData&,
                                                  const SGOComponentProperties& properties) {
  const SLdrRespawn& from = static_cast< const SLdrRespawn& >(properties);
  if (from.x48_ || from.x58_) {
    size += rstl::memory_description::of< CRespawnGOC >();
  }
  return size;
}

CGameObjectComponent* LoadRespawnGOC(CInputStream& in, SGOComponentInfo& info) {
  return NScriptLoader::ConstructComponent< CRespawnGOC >(in, info);
}
