#include "MetroidPrime/Enemies/CAiMP1.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CFluidPlaneManagerMP1.hpp"
#include "MetroidPrime/CFluidPlaneMP1.hpp"
#include "MetroidPrime/CSimpleShadowMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Enemies/CStateMachineMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/algorithm.hpp"

static const float kMinSplashEnergy = 500.f;
static const float kMaxSplashEnergy = 30000.f;
static const float kMaxOcclusionTime = 5.f; // after this many seconds unseen, a room rests

CAiFuncMapMP1* CAiMP1::sFuncMap;

const char* const CAiFuncMapMP1::skStateNames[] = {
    "Patrol", "FollowPattern", "Dead", "PathFind", "Start", "SelectTarget", "TargetPatrol",
    "TargetPlayer", "TargetCover", "Halt", "Walk", "Run", "Generate", "Deactivate", "Attack",
    "LoopedAttack", "JumpBack", "DoubleSnap", "Shuffle", "TurnAround", "Skid", "Active",
    "InActive", "CoverAttack", "Crouch", "FadeIn", "FadeOut", "GetUp", "Taunt", "Suck", "Flee",
    "Lurk", "ProjectileAttack", "Flinch", "Hurled", "TelegraphAttack", "Jump", "Explode", "Dodge",
    "Retreat", "Cover", "Approach", "WallHang", "WallDetach", "Enraged", "SpecialAttack", "Growth",
    "Faint", "Land", "Bounce", "PathFindEx", "Dizzy", "CallForBackup", "BulbAttack", "PodAttack",
    "Ambushing",
};

const CAiStateFuncMP1 CAiFuncMapMP1::skStateFuncs[] = {
    &CAiMP1::Patrol, &CAiMP1::FollowPattern, &CAiMP1::Dead, &CAiMP1::PathFind, &CAiMP1::Start,
    &CAiMP1::SelectTarget, &CAiMP1::TargetPatrol, &CAiMP1::TargetPlayer, &CAiMP1::TargetCover,
    &CAiMP1::Halt, &CAiMP1::Walk, &CAiMP1::Run, &CAiMP1::Generate, &CAiMP1::Deactivate,
    &CAiMP1::Attack, &CAiMP1::LoopedAttack, &CAiMP1::JumpBack, &CAiMP1::DoubleSnap,
    &CAiMP1::Shuffle, &CAiMP1::TurnAround, &CAiMP1::Skid, &CAiMP1::Active, &CAiMP1::InActive,
    &CAiMP1::CoverAttack, &CAiMP1::Crouch, &CAiMP1::FadeIn, &CAiMP1::FadeOut, &CAiMP1::GetUp,
    &CAiMP1::Taunt, &CAiMP1::Suck, &CAiMP1::Flee, &CAiMP1::Lurk, &CAiMP1::ProjectileAttack,
    &CAiMP1::Flinch, &CAiMP1::Hurled, &CAiMP1::TelegraphAttack, &CAiMP1::Jump, &CAiMP1::Explode,
    &CAiMP1::Dodge, &CAiMP1::Retreat, &CAiMP1::Cover, &CAiMP1::Approach, &CAiMP1::WallHang,
    &CAiMP1::WallDetach, &CAiMP1::Enraged, &CAiMP1::SpecialAttack, &CAiMP1::Growth, &CAiMP1::Faint,
    &CAiMP1::Land, &CAiMP1::Bounce, &CAiMP1::PathFindEx, &CAiMP1::Dizzy, &CAiMP1::CallForBackup,
    &CAiMP1::BulbAttack, &CAiMP1::PodAttack, &CAiMP1::Ambushing,
};

const char* const CAiFuncMapMP1::skTriggerNames[] = {
    "InAttackPosition", "Leash", "OffLine", "Attacked", "PathShagged", "PathOver", "PathFound",
    "TooClose", "InRange", "InMaxRange", "InDetectionRange", "SpotPlayer", "PlayerSpot",
    "PatternOver", "PatternShagged", "HasAttackPattern", "HasPatrolPath", "HasRetreatPattern",
    "Delay", "RandomDelay", "FixedDelay", "Default", "AnimOver", "ShouldAttack",
    "ShouldDoubleSnap", "InPosition", "ShouldTurn", "HitSomething", "ShouldJumpBack", "Stuck",
    "NoPathNodes", "Landed", "HearShot", "HearPlayer", "CoverCheck", "CoverFind", "CoverBlown",
    "CoverNearlyBlown", "CoveringFire", "GotUp", "LineOfSight", "AggressionCheck", "AttackOver",
    "ShouldTaunt", "Inside", "ShouldFire", "ShouldFlinch", "PatrolPathOver", "ShouldDodge",
    "ShouldRetreat", "ShouldCrouch", "ShouldMove", "ShotAt", "HasTargetingPoint", "ShouldWallHang",
    "SetAIStage", "AIStage", "StartAttack", "BreakAttack", "ShouldStrafe", "ShouldSpecialAttack",
    "LostInterest", "CodeTrigger", "BounceFind", "Random", "FixedRandom", "IsDizzy",
    "ShouldCallForBackup",
};

const CAiTriggerFuncMP1 CAiFuncMapMP1::skTriggerFuncs[] = {
    &CAiMP1::InAttackPosition, &CAiMP1::Leash, &CAiMP1::OffLine, &CAiMP1::Attacked,
    &CAiMP1::PathShagged, &CAiMP1::PathOver, &CAiMP1::PathFound, &CAiMP1::TooClose,
    &CAiMP1::InRange, &CAiMP1::InMaxRange, &CAiMP1::InDetectionRange, &CAiMP1::SpotPlayer,
    &CAiMP1::PlayerSpot, &CAiMP1::PatternOver, &CAiMP1::PatternShagged, &CAiMP1::HasAttackPattern,
    &CAiMP1::HasPatrolPath, &CAiMP1::HasRetreatPattern, &CAiMP1::Delay, &CAiMP1::RandomDelay,
    &CAiMP1::FixedDelay, &CAiMP1::Default, &CAiMP1::AnimOver, &CAiMP1::ShouldAttack,
    &CAiMP1::ShouldDoubleSnap, &CAiMP1::InPosition, &CAiMP1::ShouldTurn, &CAiMP1::HitSomething,
    &CAiMP1::ShouldJumpBack, &CAiMP1::Stuck, &CAiMP1::NoPathNodes, &CAiMP1::Landed,
    &CAiMP1::HearShot, &CAiMP1::HearPlayer, &CAiMP1::CoverCheck, &CAiMP1::CoverFind,
    &CAiMP1::CoverBlown, &CAiMP1::CoverNearlyBlown, &CAiMP1::CoveringFire, &CAiMP1::GotUp,
    &CAiMP1::LineOfSight, &CAiMP1::AggressionCheck, &CAiMP1::AttackOver, &CAiMP1::ShouldTaunt,
    &CAiMP1::Inside, &CAiMP1::ShouldFire, &CAiMP1::ShouldFlinch, &CAiMP1::PatrolPathOver,
    &CAiMP1::ShouldDodge, &CAiMP1::ShouldRetreat, &CAiMP1::ShouldCrouch, &CAiMP1::ShouldMove,
    &CAiMP1::ShotAt, &CAiMP1::HasTargetingPoint, &CAiMP1::ShouldWallHang, &CAiMP1::SetAIStage,
    &CAiMP1::AIStage, &CAiMP1::StartAttack, &CAiMP1::BreakAttack, &CAiMP1::ShouldStrafe,
    &CAiMP1::ShouldSpecialAttack, &CAiMP1::LostInterest, &CAiMP1::CodeTrigger, &CAiMP1::BounceFind,
    &CAiMP1::Random, &CAiMP1::FixedRandom, &CAiMP1::IsDizzy, &CAiMP1::ShouldCallForBackup,
};

namespace {
// By name.
template < typename T >
struct SFuncLess {
  inline bool operator()(const rstl::pair< const char*, T >& a,
                         const rstl::pair< const char*, T >& b) const {
    return __builtin_strcmp(a.first, b.first) < 0;
  }
  inline bool operator()(const rstl::pair< const char*, T >& a, const char* b) const {
    return __builtin_strcmp(a.first, b) < 0;
  }
  inline bool operator()(const char* a, const rstl::pair< const char*, T >& b) const {
    return __builtin_strcmp(a, b.first) < 0;
  }
};
} // namespace

CAiFuncMapMP1::CAiFuncMapMP1() {
  mStates.reserve(kStateCount);
  for (int i = 0; i < mStates.capacity(); ++i) {
    mStates.push_back(rstl::pair< const char*, CAiStateFuncMP1 >(skStateNames[i], skStateFuncs[i]));
  }
  mTriggers.reserve(kTriggerCount);
  for (int i = 0; i < mTriggers.capacity(); ++i) {
    mTriggers.push_back(
        rstl::pair< const char*, CAiTriggerFuncMP1 >(skTriggerNames[i], skTriggerFuncs[i]));
  }
  rstl::sort(mStates.begin(), mStates.end(), SFuncLess< CAiStateFuncMP1 >());
  rstl::sort(mTriggers.begin(), mTriggers.end(), SFuncLess< CAiTriggerFuncMP1 >());
  CAiMP1::CreateFuncLookup(this);
}

CAiStateFuncMP1 CAiFuncMapMP1::GetStateFunc(const char* name) const {
  const auto it = rstl::binary_find(mStates.begin(), mStates.end(), name,
                                    SFuncLess< CAiStateFuncMP1 >());
  return it != mStates.end() ? it->second : nullptr;
}

CAiTriggerFuncMP1 CAiFuncMapMP1::GetTriggerFunc(const char* name) const {
  // One that isn't there gets whatever follows the last one.
  return rstl::binary_find(mTriggers.begin(), mTriggers.end(), name,
                           SFuncLess< CAiTriggerFuncMP1 >())->second;
}

void CAiMP1::CreateFuncLookup(CAiFuncMapMP1* map) { sFuncMap = map; }

CAiMP1::CAiMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
               const CAABox& box, float mass, const CHealthInfoMP1& health,
               const CDamageVulnerabilityMP1& vulnerability, const CMaterialListMP1& material,
               CObjectId stateMachine, const CActorParametersMP1& params, float stepUp,
               float stepDown)
: CPhysicsActorMP1(info, xf, model,
                   material.Union(CMaterialListMP1(kMT_AIBlock, kMT_CameraPassthrough)), box,
                   SMoverData(mass), params, stepUp, stepDown)
, mHealthInfo(health)
, mDamageVulnerability(vulnerability)
, mStateMachine(gpResourceStore->GetObj(CObjectTag(
      'LFSM', stateMachine, info.GetOwner()->EntityGOC()->GetAreaAssetId(), nullptr))) {
  mStateMachine.Lock();
  CreateShadowIfNeeded();
  if (Shadow() != nullptr) {
    SetDrawShadow(true);
    Shadow()->SetIsAutoResize(false);
    NSimpleShadow::setup_for_anchor_sampled_mode(*Shadow(), 2.f, -2.f, 0.5f);
    Shadow()->SetUserAlpha(NSimpleShadow::default_shadow_strength());
    Shadow()->SetLodParams(NSimpleShadow::resolve_global_shadow_map_lod_params());
  }
  Set_x1a8_29(true);
}

CAiMP1::~CAiMP1() {}

CHealthInfoMP1* CAiMP1::HealthInfo(CStateManager& mgr) { return &mHealthInfo; }

const CDamageVulnerabilityMP1* CAiMP1::GetDamageVulnerability() const {
  return &mDamageVulnerability;
}

CDamageVulnerabilityMP1* CAiMP1::DamageVulnerability() { return &mDamageVulnerability; }

const CDamageVulnerabilityMP1* CAiMP1::GetDamageVulnerability(TUniqueId sender,
                                                              const CVector3f& pos,
                                                              const CVector3f& dir,
                                                              const CDamageInfoMP1& info) const {
  return GetDamageVulnerability();
}

void CAiMP1::TakeDamage(const CVector3f& direction, float magnitude) {}

void CAiMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  switch (msg) {
  case kSM_InitializedInArea:
    SetMaterialFilter(mgr, CMaterialFilterMP1::MakeIncludeExclude(
                               GetMaterialFilter().GetIncludeList().Union(
                                   CMaterialListMP1(kMT_AIBlock)),
                               GetMaterialFilter().GetExcludeList()));
    break;
  default:
    break;
  }
  CPhysicsActorMP1::AcceptScriptMsg(msg, sender, mgr);
}

void CAiMP1::FluidFXThink(EFluidState state, CScriptWaterMP1& water, CStateManager& mgr) {
  CStateManagerGameLogicMP1& gameLogic =
      static_cast< CStateManagerGameLogicMP1& >(*mgr.GameLogic());
  switch (state) {
  case kFS_EnteredFluid:
  case kFS_LeftFluid:
    if (gameLogic.GetFluidPlaneManager()->GetLastSplashDeltaTime(GetUniqueId()) >= 0.2f) {
      const float energy = GetMass(mgr) * 0.5f * GetVelocityWR(mgr).MagSquared();
      if (energy > kMinSplashEnergy) {
        const float scale =
            energy >= kMaxSplashEnergy
                ? 0.5f
                : (energy - kMinSplashEnergy) * 0.4f / (kMaxSplashEnergy - kMinSplashEnergy) + 0.1f;
        const float x = GetTransform().Get(0, 3);
        const float z = GetTransform().Get(2, 3);
        const CVector3f pos(x, water.GetTriggerBoundsWR().GetMaxPoint().GetY(), z);
        gameLogic.GetFluidPlaneManager()->CreateSplash(GetUniqueId(), mgr, water, pos, scale, true,
                                                       true);
      }
    }
    // and a ripple
  case kFS_InFluid: {
    const float time = gameLogic.GetFluidPlaneManager()->GetLastRippleDeltaTime(GetUniqueId());
    if (time >= (HealthInfo(mgr)->GetHP() > 0.f ? 0.2f : 0.7f)) {
      const float x = GetTransform().Get(0, 3);
      const float z = GetTransform().Get(2, 3);
      const CVector3f pos(x, water.GetTriggerBoundsWR().GetMaxPoint().GetY(), z);
      CFluidPlaneMP1& plane = water.FluidPlane();
      const TUniqueId id = GetUniqueId();
      const float mass = GetMass(mgr);
      const CVector3f& velocity = GetVelocityWR(mgr);
      plane.CreateRipple(id, pos, mass, velocity, water, mgr,
                         CPlane(static_cast< const CUnitVector3f& >(CVector3f::skUpVector),
                                water.GetTriggerBoundsWR().GetMaxPoint().GetY()));
    }
    break;
  }
  default:
    break;
  }
}

CAiStateFuncMP1 CAiMP1::GetStateFunc(const char* name) { return sFuncMap->GetStateFunc(name); }

CAiTriggerFuncMP1 CAiMP1::GetTriggerFunc(const char* name) {
  return sFuncMap->GetTriggerFunc(name);
}

CStateMachineMP1* CAiMP1::GetStateMachine() { return mStateMachine.TryCache(); }

EWeaponCollisionResponseTypes
CAiMP1::GetCollisionResponseType(CStateManager& mgr, const CVector3f& pos, const CVector3f& dir,
                                 const CWeaponModeMP1& mode, int attributes) const {
  return kWCR_EnemyNormal;
}

bool CAiMP1::ShouldUpdateAi(const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& gameLogic =
      static_cast< const CStateManagerGameLogicMP1& >(*mgr.GameLogic());
  if (gameLogic.GetAiStopped()) {
    return false;
  }
  const TAreaId area = GetAreaId();
  return area == kInvalidAreaUniqueId ||
         !(gameLogic.GetAreaGameLogic(area)->GetOcclusionTime() > kMaxOcclusionTime);
}

bool CAiMP1::IsPhysicsObjectActive(const CStateManager& mgr) const {
  return CPhysicsActorMP1::IsPhysicsObjectActive(mgr) && ShouldUpdateAi(mgr);
}

void CAiMP1::Patrol(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::FollowPattern(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Dead(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::PathFind(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Start(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::SelectTarget(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::TargetPatrol(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::TargetPlayer(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::TargetCover(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Halt(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Walk(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Run(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Generate(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Deactivate(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Attack(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::LoopedAttack(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::JumpBack(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::DoubleSnap(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Shuffle(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::TurnAround(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Skid(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Active(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::InActive(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::CoverAttack(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Crouch(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::FadeIn(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::FadeOut(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::GetUp(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Taunt(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Suck(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Flee(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Lurk(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::ProjectileAttack(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Flinch(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Hurled(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::TelegraphAttack(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Jump(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Explode(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Dodge(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Retreat(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Cover(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Approach(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::WallHang(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::WallDetach(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Enraged(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::SpecialAttack(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Growth(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Faint(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Land(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Bounce(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::PathFindEx(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Dizzy(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::CallForBackup(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::BulbAttack(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::PodAttack(CStateManager& mgr, EStateMsg msg, float arg) {}
void CAiMP1::Ambushing(CStateManager& mgr, EStateMsg msg, float arg) {}

bool CAiMP1::InAttackPosition(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::Leash(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::OffLine(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::Attacked(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::PathShagged(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::PathOver(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::PathFound(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::TooClose(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::InRange(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::InMaxRange(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::InDetectionRange(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::SpotPlayer(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::PlayerSpot(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::PatternOver(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::PatternShagged(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::HasAttackPattern(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::HasPatrolPath(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::HasRetreatPattern(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::Delay(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::RandomDelay(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::FixedDelay(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::Default(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::AnimOver(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::ShouldAttack(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::ShouldDoubleSnap(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::InPosition(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::ShouldTurn(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::HitSomething(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::ShouldJumpBack(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::Stuck(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::NoPathNodes(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::Landed(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::HearShot(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::HearPlayer(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::CoverCheck(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::CoverFind(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::CoverBlown(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::CoverNearlyBlown(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::CoveringFire(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::GotUp(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::LineOfSight(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::AggressionCheck(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::AttackOver(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::ShouldTaunt(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::Inside(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::ShouldFire(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::ShouldFlinch(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::PatrolPathOver(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::ShouldDodge(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::ShouldRetreat(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::ShouldCrouch(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::ShouldMove(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::ShotAt(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::HasTargetingPoint(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::ShouldWallHang(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::SetAIStage(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::AIStage(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::StartAttack(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::BreakAttack(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::ShouldStrafe(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::ShouldSpecialAttack(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::LostInterest(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::CodeTrigger(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::BounceFind(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::Random(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::FixedRandom(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::IsDizzy(CStateManager& mgr, float arg) { return false; }
bool CAiMP1::ShouldCallForBackup(CStateManager& mgr, float arg) { return false; }

bool CAiMP1::CanBeShot(const CStateManager& mgr, int) { return true; }
bool CAiMP1::IsListening() const { return false; }
bool CAiMP1::Listen(const CVector3f& pos, EListenNoiseType type) { return false; }

CVector3f CAiMP1::UpdateTeamPosition(const CStateManager& mgr, const CTeamAiRoleMP1& role,
                                     const CVector3f& aimPos) {
  return GetTransform().GetColumn(3);
}

void* CAiMP1::TypesMatch(int type) const {
  if (type == kTI_CAiMP1) {
    return const_cast< CAiMP1* >(this);
  }
  return CPhysicsActorMP1::TypesMatch(type);
}
