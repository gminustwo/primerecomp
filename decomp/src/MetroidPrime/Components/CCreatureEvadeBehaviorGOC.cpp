#include "MetroidPrime/Components/CCreatureEvadeBehaviorGOC.hpp"

#include "Kyoto/Animation/CAnimNotify.hpp"
#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CharacterCommon.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Physics/CPhysicsState.hpp"
#include "MetroidPrime/CAnimCtrlState_Locomotion.hpp"
#include "MetroidPrime/CAnimationUserEventRouter.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreatureRulesGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/IGameObjectSmallList.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "float.h"
#include "rstl/algorithm.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/reserve_more.hpp"

static const NScriptMsg::EScriptEvent skSE_EvadeTeleported = {0x21d9ce40};    // guess
static const NScriptMsg::EScriptEvent skSE_EvadeTeleportEnded = {0xd19eaa4e}; // guess
static const NScriptMsg::EScriptEvent skSE_EvadeStarted = {0xec6b09e0};       // guess
static const NScriptMsg::EScriptEvent skSE_EvadeEnded = {0x06d6b137};         // guess

// By NCreaturePasDefs::EEvadeDirection.
static const CVector3f skEvadeDirections[] = {
    CVector3f(0.f, 0.f, 0.f),  CVector3f(0.f, 0.f, 1.f), CVector3f(0.f, 0.f, -1.f), CVector3f(1.f, 0.f, 0.f),
    CVector3f(-1.f, 0.f, 0.f), CVector3f(0.f, 1.f, 0.f), CVector3f(0.f, -1.f, 0.f),
};

struct SEvadeDirectionValue {
  inline SEvadeDirectionValue()
  : mDirection(NCreaturePasDefs::kED_Invalid)
  , mValue(-FLT_MAX) {}
  inline SEvadeDirectionValue(NCreaturePasDefs::EEvadeDirection direction, float value)
  : mDirection(direction)
  , mValue(value) {}
  inline bool operator<(const SEvadeDirectionValue& other) const { return mValue > other.mValue; } // the best one first

  NCreaturePasDefs::EEvadeDirection mDirection;
  float mValue;
};

struct SNearestProjectile {
  inline explicit SNearestProjectile(const CVector3f& position)
  : mPosition(position) {}
  inline bool operator()(const IProjectileGOC* a, const IProjectileGOC* b) const {
    return (a->GetEntityGOC()->Placement().mTranslation - mPosition).MagSquared() <
           (b->GetEntityGOC()->Placement().mTranslation - mPosition).MagSquared();
  }

  const CVector3f& mPosition;
};

static uint GetEvadeKey(NCreaturePasDefs::EEvadeDirection direction, NCreaturePasDefs::EEvadeStrength strength,
                        int locomotion) {
  static const int skStrengthBits = CMath::LogBase2(3) + 1;
  static const int skLocomotionBits = CMath::LogBase2(6) + 1;
  static const int skDirectionShift = skStrengthBits + skLocomotionBits;
  static const int skStrengthShift = skLocomotionBits;
  return (direction << skDirectionShift) | (strength << skStrengthShift) | locomotion;
}

static CVector3f GetProjectileVelocity(const CStateManager& mgr, const IProjectileGOC& projectile) {
  const CPhysicsObject* const object = projectile.GetPhysicsGOC()->GetPhysicsObject(mgr);
  if (object == nullptr) {
    return CVector3f::skZeroVector;
  }
  const CPhysicsState& state = object->GetState();
  CVector3f velocity = state.GetVelocity();
  if (close_enough(velocity, CVector3f::skZeroVector, 0.0001f)) {
    velocity = state.GetPreviousVelocity();
  }
  if (close_enough(CVector2f(velocity.GetX(), velocity.GetZ()), svector2_Identity, 0.0001f) &&
      mgr.PhysicsWorld()->GetScaledTimeStep() > 0.f) {
    const CVector3f moved = state.GetTranslation() - state.GetPreviousTranslation();
    velocity = moved * ReciprocalEstimateF(mgr.PhysicsWorld()->GetScaledTimeStep());
  }
  return velocity;
}

static void AddConditions(rstl::vector< rstl::auto_ptr< ICreatureCondition > >& conditions,
                          const TSLdrVector< rstl::rc_ptr< SLdrICreatureCondition > >& data) {
  conditions.reserve(data.size());
  for (const rstl::rc_ptr< SLdrICreatureCondition >& condition : data) {
    conditions.push_back(ICreatureCondition::BuildFromScriptData(condition));
  }
}

inline void CCreatureEvadeBehaviorGOC::FreeReservedPosition(CStateManager& mgr) {
  if (mReservedPosition.valid()) {
    const_cast< CCreaturePositioningGOC* >(GetPositioningComponent(mgr))->FreePosition(mgr, *mReservedPosition);
    mReservedPosition.clear();
  }
}

const CCreatureEvadeBehaviorGOC::TDirections CCreatureEvadeBehaviorGOC::skEvadeAllDirections(uchar(0x7e));
const CCreatureEvadeBehaviorGOC::TDirections CCreatureEvadeBehaviorGOC::skEvadeLeftRight(uchar(0x18));
const CCreatureEvadeBehaviorGOC::TDirections CCreatureEvadeBehaviorGOC::skEvadeUp(uchar(0x20));

COMPONENT_CASTS_SOURCE(CCreatureEvadeBehaviorGOC, 0xc062fd1a)

COMPONENT_TYPE_SOURCE(CCreatureEvadeBehaviorGOC, 0xc062fd1a)

void CCreatureEvadeBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xa2146cd2:
    OnAction_SetCanEvade(mgr, msg, PayloadOf< SLdrBoolActionPayload >(msg));
    break;
  }
}

void CCreatureEvadeBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mAfterThinkSlot.Disconnect();
  FreeReservedPosition(mgr);
}

void CCreatureEvadeBehaviorGOC::OnAction_SetCanEvade(CStateManager& mgr, const CScriptMsg& msg,
                                                     const SLdrBoolActionPayload& payload) {
  mEvadeAllowed = payload.x8_;
}

CCreatureEvadeBehaviorGOC::CCreatureEvadeBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mAfterThinkSlot(this, &CCreatureEvadeBehaviorGOC::AfterThink)
, mAnimationControllerId(kInvalidUniqueId)
, mPathFindId(kInvalidUniqueId)
, mPhysicsId(kInvalidUniqueId)
, mMovementId(kInvalidUniqueId)
, mTargetingId(kInvalidUniqueId)
, mPositioningId(kInvalidUniqueId)
, mCreatureBaseId(kInvalidUniqueId)
, mLastEvadeTargetId(kInvalidUniqueId)
, mEvadeTargetId(kInvalidUniqueId)
, mEvadeDirection(NCreaturePasDefs::kED_Invalid)
, mLastEvadeDirection(NCreaturePasDefs::kED_Invalid)
, mEvadeStrength(NCreaturePasDefs::kES_Normal)
, mShouldEvadeId(kInvalidUniqueId)
, mNumEvades(0)
, mNumEvadesTimer(0.f)
, mCooldown(0.f)
, mEvadeAllowed(Properties< SLdrCreatureEvadeBehavior >().x130_)
, mEvadingEnabled(Properties< SLdrCreatureEvadeBehavior >().x131_)
, mEvading(false) {
  const SLdrCreatureEvadeBehavior& properties = Properties< SLdrCreatureEvadeBehavior >();
  AddConditions(mConditions, properties.x8_);
  AddConditions(mForwardConditions, properties.x30_);
  AddConditions(mBackwardConditions, properties.x58_);
  AddConditions(mLeftConditions, properties.x80_);
  AddConditions(mRightConditions, properties.xa8_);
  AddConditions(mUpConditions, properties.xd0_);
  AddConditions(mDownConditions, properties.xf8_);
}

void CCreatureEvadeBehaviorGOC::AfterThink(CStateManager& mgr, float dt) {
  if (mCooldown > 0.f) {
    mCooldown -= dt;
  }
  if (mNumEvadesTimer > 0.f) {
    mNumEvadesTimer -= dt;
    if (mNumEvadesTimer <= 0.f) {
      mNumEvades = 0;
      mEvadeStrength = NCreaturePasDefs::kES_Normal;
    }
  }
  UpdateAfterThinkHandle(mgr);
}

CCreatureEvadeBehaviorGOC::~CCreatureEvadeBehaviorGOC() {}

void CCreatureEvadeBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (SetupRequiredComponents(mgr)) {
    ConnectEntityFunctors(mgr);
    AddAnimationUserEventHandlers(mgr);
    mAnimSet.Configure(GetAnimationControllerComponent(mgr)->GetAnimationController().GetChar(),
                       Properties< SLdrCreatureEvadeBehavior >(), NCreaturePasDefs::EAnimationState(0x4c031484),
                       EntityGOC()->Placement().mScale.GetZ());
  } else {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
}

bool CCreatureEvadeBehaviorGOC::SetupRequiredComponents(const CStateManager& mgr) {
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  mPathFindId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_PathFind));
  mPhysicsId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_DynamicActorCollision));
  mMovementId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureMovement));
  mTargetingId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureTargeting));
  mPositioningId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreaturePositioning));
  mCreatureBaseId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureBase));
  return mAnimationControllerId != kInvalidUniqueId && mPathFindId != kInvalidUniqueId &&
         mPhysicsId != kInvalidUniqueId && mMovementId != kInvalidUniqueId && mTargetingId != kInvalidUniqueId &&
         mPositioningId != kInvalidUniqueId && mCreatureBaseId != kInvalidUniqueId;
}

void CCreatureEvadeBehaviorGOC::ConnectEntityFunctors(CStateManager& mgr) {
  if (CCreatureRulesGOC* const rules = FindComponent< CCreatureRulesGOC >(mgr, *EntityGOC(), kGOC_CreatureRules)) {
    rules->ConnectNotifyShouldEvadeId({this, &CCreatureEvadeBehaviorGOC::CacheShouldEvadeId});
  }
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureEvadeBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureEvadeBehaviorGOC::Reset});
  }
}

void CCreatureEvadeBehaviorGOC::AddAnimationUserEventHandlers(CStateManager& mgr) {
  CAnimationUserEventRouter& router =
      const_cast< CAnimationControllerGOC* >(GetAnimationControllerComponent(mgr))->UserEventRouter();
  router.AddHandler(0x4ef4, {this, &CCreatureEvadeBehaviorGOC::HandleEnableEvading});
  router.AddHandler(0x4ef3, {this, &CCreatureEvadeBehaviorGOC::HandleDisableEvading});
}

const CAnimationControllerGOC*
CCreatureEvadeBehaviorGOC::GetAnimationControllerComponent(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

void CCreatureEvadeBehaviorGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  NCreatureConditionUtils::InitializeConditionList(mgr, *EntityGOC(), mConditions);
  NCreatureConditionUtils::InitializeConditionList(mgr, *EntityGOC(), mForwardConditions);
  NCreatureConditionUtils::InitializeConditionList(mgr, *EntityGOC(), mBackwardConditions);
  NCreatureConditionUtils::InitializeConditionList(mgr, *EntityGOC(), mLeftConditions);
  NCreatureConditionUtils::InitializeConditionList(mgr, *EntityGOC(), mRightConditions);
  NCreatureConditionUtils::InitializeConditionList(mgr, *EntityGOC(), mUpConditions);
  NCreatureConditionUtils::InitializeConditionList(mgr, *EntityGOC(), mDownConditions);
}

void CCreatureEvadeBehaviorGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->AfterThink().Connect(mAfterThinkSlot);
  UpdateAfterThinkHandle(mgr);
}

void CCreatureEvadeBehaviorGOC::UpdateAfterThinkHandle(const CStateManager& mgr) {
  const SLdrCreatureEvadeBehavior& properties = Properties< SLdrCreatureEvadeBehavior >();
  mAfterThinkSlot.SetActive(IsReallyActive() && (!(properties.mCooldown <= 0.f) ||
                                                 (properties.mNumEvadesBeforeMajor > 0 && mNumEvades != 0)));
}

void CCreatureEvadeBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  UpdateAfterThinkHandle(mgr);
  if (!IsReallyActive()) {
    FreeReservedPosition(mgr);
  }
}

void CCreatureEvadeBehaviorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  const SLdrCreatureEvadeBehavior& properties = Properties< SLdrCreatureEvadeBehavior >();
  mLastEvadeTargetId = kInvalidUniqueId;
  mEvadeTargetId = kInvalidUniqueId;
  mShouldEvadeId = kInvalidUniqueId;
  mEvadeDirection = NCreaturePasDefs::kED_Invalid;
  mEvadeAllowed = properties.x130_;
  mEvadingEnabled = properties.x131_;
  mEvading = false;
}

void CCreatureEvadeBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("Evade_ShouldEvade"), {this, &CCreatureEvadeBehaviorGOC::ShouldEvade}},
      {FSM_NAME("Evade_CanEvade"), {this, &CCreatureEvadeBehaviorGOC::CanEvade}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("Evade_CalculateShouldEvade"), {this, &CCreatureEvadeBehaviorGOC::CalculateShouldEvade}},
      {FSM_NAME("Evade_CalculateEvadeDirection"), {this, &CCreatureEvadeBehaviorGOC::CalculateEvadeDirection}},
      {FSM_NAME("Evade_CalculateEvadeDirectionLeftRight"),
       {this, &CCreatureEvadeBehaviorGOC::CalculateEvadeDirectionLeftRight}},
      {FSM_NAME("Evade_CalculateEvadeDirectionUp"), {this, &CCreatureEvadeBehaviorGOC::CalculateEvadeDirectionUp}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
  const SFSMStateConnection states[] = {
      {FSM_NAME("Evade_Evade"), {this, &CCreatureEvadeBehaviorGOC::Evade}},
  };
  machine.ConnectStates(states, sizeof(states) / sizeof(states[0]));
}

bool CCreatureEvadeBehaviorGOC::ShouldEvade(CStateManager& mgr, const CFSMProperties& properties) const {
  return mEvadeDirection != NCreaturePasDefs::kED_Invalid && mEvadeTargetId != kInvalidUniqueId;
}

bool CCreatureEvadeBehaviorGOC::CanEvade(CStateManager& mgr, const CFSMProperties& properties) const {
  return CanEvade();
}

bool CCreatureEvadeBehaviorGOC::CanEvade() const {
  if (!mEvadeAllowed || !mEvadingEnabled || mCooldown > 0.f) {
    return false;
  }
  for (const TCanEvadeCallback& callback : mCanEvade) {
    if (!callback()) {
      return false;
    }
  }
  return true;
}

void CCreatureEvadeBehaviorGOC::CalculateShouldEvade(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  mEvadeTargetId = kInvalidUniqueId;
  if (CanEvade()) {
    TrySelectNewEvadeTarget(mgr);
    CalculateEvadeDirection(mgr, {kCUC_Yes, skEvadeAllDirections});
  }
}

void CCreatureEvadeBehaviorGOC::CalculateEvadeDirection(CStateManager& mgr, const CFSMProperties& properties,
                                                        float dt) {
  TrySelectNewEvadeTarget(mgr);
  CalculateEvadeDirection(mgr, {kCUC_No, skEvadeAllDirections});
}

void CCreatureEvadeBehaviorGOC::CalculateEvadeDirection(CStateManager& mgr, SEvadeOptions options) {
  mEvadeDirection = NCreaturePasDefs::kED_Invalid;
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(mEvadeTargetId);
  const CEntityGOC* const target = component != nullptr ? component->GetEntityGOC() : nullptr;
  if (target == nullptr || !CanEvade()) {
    return;
  }
  const CTransform4f& xf = EntityGOC()->Placement().mTransform;
  CVector3f away = xf.GetTranslation() - target->Placement().mTranslation;
  if (target->IsProjectile()) {
    if (const IProjectileGOC* const projectile = NEntityUtils::GetProjectileGOC(mgr, *target)) {
      const CVector3f velocity = GetProjectileVelocity(mgr, *projectile);
      const CVector3f aim = NEntityUtils::CalculateAimTargetPosition(mgr, *EntityGOC(), -1, 0.f);
      if (close_enough(velocity, CVector3f::skZeroVector, 0.0001f)) {
        away = aim - target->Placement().mTranslation;
      } else {
        away = aim - CLine(target->Placement().mTranslation, CUnitVector3f(velocity)).GetClosestPoint(aim);
      }
      if (close_enough(away, CVector3f::skZeroVector, 0.0001f)) {
        // Straight at it: to any side.
        const CTransform4f look =
            CTransform4f::LookAt(aim, target->Placement().mTranslation, CVector3f::skUpVector, 16.f * FLT_EPSILON);
        CRandom16& random = EntityGOC()->GetArea()->Random();
        const float side = (random.Next() & 1) != 0 ? -1.f : 1.f;
        const float up = (random.Next() & 1) != 0 ? -1.f : 1.f;
        away = aim - (aim + look.GetColumn(0) * side + look.GetColumn(1) * up);
      }
    }
  }
  away.NormalizeOrZero();
  const int locomotion = GetCreatureBaseComponent(mgr)->GetAnimRemapper().CalculateAtRuntime_LocomotionAnimation(mgr);
  rstl::reserved_vector< SEvadeDirectionValue, 6 > values(6, SEvadeDirectionValue());
  for (int i = 1; i < 7; ++i) {
    const NCreaturePasDefs::EEvadeDirection direction = NCreaturePasDefs::EEvadeDirection(i);
    const uint key = GetEvadeKey(direction, mEvadeStrength, locomotion);
    for (const SAnimInfo& info : mAnimSet.mAnims) {
      if (info.mKey == key) {
        if (options.mDirections.Has(direction)) {
          const CVector3f to = xf.Rotate(skEvadeDirections[i]);
          values[i - 1] = SEvadeDirectionValue(direction, away.GetX() * to.GetX() + away.GetY() * to.GetY() +
                                                              to.GetZ() * away.GetZ());
        }
        break;
      }
    }
  }
  rstl::sort(values.begin(), values.end());
  if (values.size() > 1) {
    for (const SEvadeDirectionValue& value : values) {
      if (value.mDirection != NCreaturePasDefs::kED_Invalid &&
          (!Properties< SLdrCreatureEvadeBehavior >().x133_ || value.mDirection != mLastEvadeDirection) &&
          CanEvadeInDirection(mgr, value.mDirection, mEvadeStrength, options.mCheckUseConditions)) {
        mEvadeDirection = value.mDirection;
        mLastEvadeDirection = value.mDirection;
        break;
      }
    }
  } else if (values.size() == 1) {
    if (CanEvadeInDirection(mgr, values[0].mDirection, mEvadeStrength, options.mCheckUseConditions)) {
      mEvadeDirection = values[0].mDirection;
      mLastEvadeDirection = values[0].mDirection;
    }
  }
}

void CCreatureEvadeBehaviorGOC::CalculateEvadeDirectionLeftRight(CStateManager& mgr, const CFSMProperties& properties,
                                                                 float dt) {
  TrySelectNewEvadeTarget(mgr);
  CalculateEvadeDirection(mgr, {kCUC_No, skEvadeLeftRight});
}

void CCreatureEvadeBehaviorGOC::CalculateEvadeDirectionUp(CStateManager& mgr, const CFSMProperties& properties,
                                                          float dt) {
  TrySelectNewEvadeTarget(mgr);
  CalculateEvadeDirection(mgr, {kCUC_No, skEvadeUp});
}

void CCreatureEvadeBehaviorGOC::Evade(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties,
                                      float dt) {
  Evade_Internal(mgr, msg);
  GetAnimationControllerComponent(mgr)->GetProxy()->OneShotAnimation(mgr, msg, properties, dt);
}

void CCreatureEvadeBehaviorGOC::StartMajorEvade(CStateManager& mgr) {
  mEvadeStrength = NCreaturePasDefs::kES_Major;
}

rstl::optional_object< CVector3f >
CCreatureEvadeBehaviorGOC::GetEvadeToPosition(CStateManager& mgr, NCreaturePasDefs::EEvadeDirection direction,
                                              NCreaturePasDefs::EEvadeStrength strength,
                                              rstl::reserved_vector< CVector3f, 3 >& points) {
  const uint key =
      GetEvadeKey(direction, strength,
                  GetCreatureBaseComponent(mgr)->GetAnimRemapper().CalculateAtRuntime_LocomotionAnimation(mgr));
  for (const SAnimInfo& info : mAnimSet.mAnims) {
    if (info.mKey != key) {
      continue;
    }
    const float distance = CMath::FastMax(0.01f, info.mDistance);
    const CVector3f position = EntityGOC()->Placement().mTransform.GetTranslation();
    const SLdrCreatureEvadeBehavior& properties = Properties< SLdrCreatureEvadeBehavior >();
    if (mShouldEvadeId == kInvalidUniqueId && (properties.x136_ || properties.x134_) &&
        (direction == NCreaturePasDefs::kED_Left || direction == NCreaturePasDefs::kED_Right)) {
      if (properties.x134_ &&
          GetAnimationControllerComponent(mgr)->GetAnimationController().GetLocomotionState().GetState() ==
              CAnimCtrlState_Locomotion::kLS_Sprint) {
        const float side = direction == NCreaturePasDefs::kED_Left ? info.mMovement.GetX() : -info.mMovement.GetX();
        const CVector3f to = EntityGOC()->Placement().mTranslation + CVector3f(side, 0.f, info.mMovement.GetZ());
        points.push_back(to);
        return to;
      }
      const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(mEvadeTargetId);
      if (const CEntityGOC* const target = component != nullptr ? component->GetEntityGOC() : nullptr) {
        const CVector3f& targetTranslation = target->Placement().mTranslation;
        const CVector3f center(targetTranslation.GetX(), 0.f, targetTranslation.GetZ());
        const CVector3f& translation = EntityGOC()->Placement().mTranslation;
        const CVector3f from(translation.GetX(), 0.f, translation.GetZ());
        const float radius = CVector3f(from.GetX() - center.GetX(), 0.f, from.GetZ() - center.GetZ()).Magnitude();
        if (!close_enough(radius, 0.f)) {
          // Around the target.
          const CTransform4f look = CTransform4f::LookAt(center, from, CVector3f::skUpVector, 16.f * FLT_EPSILON);
          const CRelAngle angle = CRelAngle::FromRadians(direction == NCreaturePasDefs::kED_Left ? -(distance / radius)
                                                                                                 : distance / radius);
          const CVector3f end = look.Rotate(CTransform4f::RotateY(angle) * CVector3f::skForwardVector);
          const CVector3f to(radius * end.GetX() + center.GetX(), position.GetY(), radius * end.GetZ() + center.GetZ());
          const CVector3f half = look.Rotate(CTransform4f::RotateY(CRelAngle::FromRadians(angle.AsRadians() * 0.5f)) *
                                             CVector3f::skForwardVector);
          points.push_back(
              CVector3f(radius * half.GetX() + center.GetX(), position.GetY(), radius * half.GetZ() + center.GetZ()));
          points.push_back(to);
          return to;
        }
      }
    }
    const CVector3f offset = skEvadeDirections[direction];
    const CVector3f to = position + EntityGOC()->Placement().mTransform.Rotate(offset) * distance;
    if (!close_enough(to, position, 0.0001f)) {
      points.push_back(to);
    }
    return to;
  }
  return rstl::optional_object< CVector3f >();
}

bool CCreatureEvadeBehaviorGOC::LookupEvadeAnimInfo(uint key, SAnimInfo& out) const {
  for (const SAnimInfo& info : mAnimSet.mAnims) {
    if (info.mKey == key) {
      out = info;
      return true;
    }
  }
  return false;
}

bool CCreatureEvadeBehaviorGOC::CanEvadeInDirection(CStateManager& mgr, NCreaturePasDefs::EEvadeDirection direction,
                                                    NCreaturePasDefs::EEvadeStrength strength,
                                                    ECheckUseConditions check) {
  if (check == kCUC_Yes) {
    const TConditions* conditions;
    switch (direction) {
    case NCreaturePasDefs::kED_Forward:
      conditions = &mForwardConditions;
      break;
    case NCreaturePasDefs::kED_Backward:
      conditions = &mBackwardConditions;
      break;
    case NCreaturePasDefs::kED_Left:
      conditions = &mLeftConditions;
      break;
    case NCreaturePasDefs::kED_Right:
      conditions = &mRightConditions;
      break;
    case NCreaturePasDefs::kED_Up:
      conditions = &mUpConditions;
      break;
    case NCreaturePasDefs::kED_Down:
      conditions = &mDownConditions;
      break;
    default:
      return false;
    }
    for (int i = 0; i < conditions->size(); ++i) {
      const ICreatureCondition* const condition = (*conditions)[i].get();
      if (condition != nullptr && !NCreatureConditionUtils::CheckCreatureCondition(
                                      mgr, *condition, *EntityGOC(), rstl::optional_object< CTransform4f >(),
                                      rstl::optional_object< CTransform4f >())) {
        return false;
      }
    }
  }
  rstl::reserved_vector< CVector3f, 3 > points;
  const rstl::optional_object< CVector3f > to = GetEvadeToPosition(mgr, direction, strength, points);
  if (!to.valid()) {
    return false;
  }
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(mEvadeTargetId);
  const CEntityGOC* const target = component != nullptr ? component->GetEntityGOC() : nullptr;
  if (target != nullptr && target->IsProjectile()) {
    if (const IProjectileGOC* const projectile = NEntityUtils::GetProjectileGOC(mgr, *target)) {
      // Not into the projectile's way.
      const CPhysicsObject* const projectileObject = projectile->GetPhysicsGOC()->GetPhysicsObject(mgr);
      const CPhysicsObject* const object =
          projectileObject != nullptr ? GetPhysicsComponent(mgr)->GetPhysicsObject(mgr) : nullptr;
      if (object != nullptr) {
        const CVector3f velocity = GetProjectileVelocity(mgr, *projectile);
        if (!close_enough(velocity, CVector3f::skZeroVector, 0.0001f)) {
          float distance = 10000000.f;
          if (CCollidableObject::GetSweptCollision_Boolean(
                  *projectileObject->GetState().GetCollisionObject(), projectileObject->GetTransform(),
                  *object->GetState().GetCollisionObject(), CTransform4f::Translate(*to), CPassAllCollisionFilter(),
                  CUnitVector3f(velocity), distance)) {
            return false;
          }
        }
      }
    }
  }
  CVector3f position = EntityGOC()->Placement().mTranslation;
  for (const CVector3f& point : points) {
    NCreatureObstruction::SObstructedPathQueryOptions options(
        position, point, CMath::FastMax(0.f, GetPositioningComponent(mgr)->GetProperties().mCollisionRadius + -0.01f));
    options.mFactions = NFaction::AllFactions(mgr);
    options.mIgnored.push_back(EntityGOC()->GetUniqueId());
    if (NCreatureObstruction::IsPathObstructed(mgr, options)) {
      return false;
    }
    const CVector3f delta(point.GetX() - position.GetX(), 0.f, point.GetZ() - position.GetZ());
    const float length = delta.Magnitude();
    if (close_enough(length, 0.f)) {
      return true;
    }
    const CPathFindSearch* const search = GetPathfindingComponent(mgr)->GetSearch();
    float height = 0.f;
    if (search->GetHeightOfPointAboveMesh(position, height, 0.f, 0, 0) == EPathSearchResult(0)) {
      position.SetY(position.GetY() - height);
    }
    const float inverse = 1.f / length;
    const CVector3f ray(inverse * delta.GetX(), inverse * delta.GetY(), inverse * delta.GetZ());
    if (search->NavMeshRayCast(position, static_cast< const CUnitVector3f& >(ray), length, 1.f, 1u).mHit) {
      return false;
    }
    position = point;
  }
  return true;
}

const CDynamicActorCollisionGOC* CCreatureEvadeBehaviorGOC::GetPhysicsComponent(const CStateManager& mgr) const {
  return CDynamicActorCollisionGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPhysicsId));
}

const CCreaturePositioningGOC* CCreatureEvadeBehaviorGOC::GetPositioningComponent(const CStateManager& mgr) const {
  return CCreaturePositioningGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPositioningId));
}

const CPathFindGOC* CCreatureEvadeBehaviorGOC::GetPathfindingComponent(const CStateManager& mgr) const {
  return CPathFindGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPathFindId));
}

void CCreatureEvadeBehaviorGOC::TrySelectNewEvadeTarget(const CStateManager& mgr) {
  mEvadeTargetId = kInvalidUniqueId;
  const TUniqueId target = TrySelectEvadeTarget(mgr);
  if (!mEvading || mLastEvadeTargetId != target) {
    mEvadeTargetId = target;
  }
}

void CCreatureEvadeBehaviorGOC::Evade_Internal(CStateManager& mgr, EFSMStateMsg msg) {
  const SLdrCreatureEvadeBehavior& properties = Properties< SLdrCreatureEvadeBehavior >();
  switch (msg) {
  case kFSM_Activate: {
    rstl::reserved_vector< CVector3f, 3 > points;
    const rstl::optional_object< CVector3f > to = GetEvadeToPosition(mgr, mEvadeDirection, mEvadeStrength, points);
    mReservedPosition = to;
    if (to.valid()) {
      const_cast< CCreaturePositioningGOC* >(GetPositioningComponent(mgr))->ForceReservePosition(mgr, *to);
      const_cast< CCreaturePositioningGOC* >(GetPositioningComponent(mgr))->SetDesiredPosition(mgr, *to);
      const_cast< CPathFindGOC* >(GetPathfindingComponent(mgr))->MarkThisSpot(*to);
      if (properties.x135_) {
        if (const CEntityGOC* const target = GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr)) {
          const CTransform4f xf =
              CTransform4f::LookAt(*to, target->Placement().mTranslation, CVector3f::skUpVector, 16.f * FLT_EPSILON);
          const_cast< CCreatureMovementGOC* >(GetMovementComponent(mgr))->Teleport(mgr, xf, CPhysicsObject::kRP_Yes);
          QueueScriptMsgs(skSE_EvadeTeleported, mgr);
        }
      }
      QueueScriptMsgs(skSE_EvadeStarted, mgr);
      if (properties.mNumEvadesBeforeMajor > 0) {
        ++mNumEvades;
        mNumEvadesTimer = properties.mNumEvadesTime;
        if (mNumEvades >= properties.mNumEvadesBeforeMajor) {
          mEvadeStrength = NCreaturePasDefs::kES_Major;
        }
        UpdateAfterThinkHandle(mgr);
      }
      if (properties.mCooldown > 0.f) {
        mCooldown = properties.mCooldown;
      }
    }
    mLastEvadeTargetId = mEvadeTargetId;
    mEvadeTargetId = kInvalidUniqueId;
    mEvading = true;
    break;
  }
  case kFSM_Deactivate:
    if (properties.x135_) {
      QueueScriptMsgs(skSE_EvadeTeleportEnded, mgr);
    }
    QueueScriptMsgs(skSE_EvadeEnded, mgr);
    mEvading = false;
    mShouldEvadeId = kInvalidUniqueId;
    FreeReservedPosition(mgr);
    if (properties.mNumEvadesBeforeMajor > 0 && mEvadeStrength == NCreaturePasDefs::kES_Major) {
      mNumEvades = 0;
      mNumEvadesTimer = 0.f;
      mEvadeStrength = NCreaturePasDefs::kES_Normal;
      UpdateAfterThinkHandle(mgr);
    }
    break;
  default:
    break;
  }
}

const CCreatureTargetingGOC* CCreatureEvadeBehaviorGOC::GetTargetingComponent(const CStateManager& mgr) const {
  return CCreatureTargetingGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTargetingId));
}

void CCreatureEvadeBehaviorGOC::ConnectCanEvade(const TCanEvadeCallback& callback) {
  rstl::reserve_more(mCanEvade, 1);
  mCanEvade.push_back(callback);
}

TUniqueId CCreatureEvadeBehaviorGOC::TrySelectEvadeTarget(const CStateManager& mgr) const {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(mShouldEvadeId);
  const CEntityGOC* const entity = component != nullptr ? component->GetEntityGOC() : nullptr;
  if (entity != nullptr && CheckEvadeConditionsForTarget(mgr, *entity)) {
    return mShouldEvadeId;
  }
  if (Properties< SLdrCreatureEvadeBehavior >().x132_) {
    rstl::growable_reserved_vector< const IProjectileGOC*, 24 > projectiles;
    TGameObjectIterator< TProjectileList > it(
        mgr.GetObjectManager().GetGameObjectSmallList(NGameObjectList::kSL_Projectiles));
    while (const IProjectileGOC* const projectile = it.Next()) {
      projectiles.reserve_by_double_for_push_back_if_overflowed();
      projectiles.push_back(projectile);
    }
    if (projectiles.size() != 0) {
      rstl::sort(projectiles.begin(), projectiles.end(), SNearestProjectile(EntityGOC()->Placement().mTranslation));
      for (const IProjectileGOC* const projectile : projectiles) {
        if (CheckEvadeConditionsForTarget(mgr, *projectile->GetEntityGOC())) {
          return projectile->GetEntityGOC()->GetEntityUniqueId();
        }
      }
    }
  }
  const CEntityGOC* const target = NActorTargeting::GetTargetEntityGoc(mgr, *EntityGOC());
  if (target == nullptr || !CheckEvadeConditionsForTarget(mgr, *target)) {
    return kInvalidUniqueId;
  }
  return target->GetEntityUniqueId();
}

bool CCreatureEvadeBehaviorGOC::CheckEvadeConditionsForTarget(const CStateManager& mgr,
                                                              const CEntityGOC& target) const {
  for (int i = 0; i < mConditions.size(); ++i) {
    const ICreatureCondition* const condition = mConditions[i].get();
    if (condition != nullptr && !NCreatureConditionUtils::CheckCreatureCondition(
                                    mgr, *condition, *EntityGOC(), &target, rstl::optional_object< CTransform4f >(),
                                    rstl::optional_object< CTransform4f >())) {
      return false;
    }
  }
  return true;
}

void CCreatureEvadeBehaviorGOC::CacheShouldEvadeId(TUniqueId id) {
  mShouldEvadeId = id;
}

const CAnimationControllerProxy*
CCreatureEvadeBehaviorGOC::GetAnimationControllerProxy(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId))
      ->GetProxy();
}

const CCreatureMovementGOC* CCreatureEvadeBehaviorGOC::GetMovementComponent(const CStateManager& mgr) const {
  return CCreatureMovementGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mMovementId));
}

const CCreatureBaseGOC* CCreatureEvadeBehaviorGOC::GetCreatureBaseComponent(const CStateManager& mgr) const {
  return CCreatureBaseGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mCreatureBaseId));
}

void CCreatureEvadeBehaviorGOC::HandleEnableEvading(CStateManager& mgr, const CAnimUserNotify& notify) {
  mEvadingEnabled = uint(notify.GetValue()) < 2;
}

void CCreatureEvadeBehaviorGOC::HandleDisableEvading(CStateManager& mgr, const CAnimUserNotify& notify) {
  mEvadingEnabled = uint(notify.GetValue()) > 1;
}

CCreatureEvadeBehaviorGOC::SAnimSetInfo::SAnimSetInfo() {
  mAnims.reserve(2);
}

void CCreatureEvadeBehaviorGOC::SAnimSetInfo::Configure(const CChar& character,
                                                        const SLdrCreatureEvadeBehavior& properties,
                                                        NCreaturePasDefs::EAnimationState state, float scale) {
  for (int locomotion = 0; locomotion < 5; ++locomotion) {
    for (int strength = 1; strength < 3; ++strength) {
      for (int direction = 1; direction < 7; ++direction) {
        const int anim = character
                             .FindFirstPASAnimation(CPASAnimParmData(state, CPASAnimParm::FromEnum(direction),
                                                                     CPASAnimParm::FromEnum(strength),
                                                                     CPASAnimParm::FromEnum(locomotion)),
                                                    100.f)
                             .second;
        if (anim == -1) {
          continue;
        }
        SAnimInfo info;
        info.mKey = GetEvadeKey(NCreaturePasDefs::EEvadeDirection(direction),
                                NCreaturePasDefs::EEvadeStrength(strength), locomotion);
        info.mMovement = CVector3f::skZeroVector;
        if (properties.x135_) {
          info.mDistance = properties.x120_;
        } else {
          const float velocity = character.GetAverageVelocity(anim, nullptr);
          info.mDistance = velocity * character.GetAnimationDuration(anim, nullptr) * scale;
          CCoordsNoScale movement;
          if (character.GetAverageMovement(anim, &movement) != nullptr) {
            info.mMovement = movement.GetTranslation();
          }
        }
        rstl::reserve_more(mAnims, 1);
        mAnims.push_back(info);
      }
    }
  }
}

COMPONENT_CONSTRUCT(CCreatureEvadeBehaviorGOC)
COMPONENT_SIZE(CCreatureEvadeBehaviorGOC)
