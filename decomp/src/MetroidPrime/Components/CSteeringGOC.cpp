#include "MetroidPrime/Components/CSteeringGOC.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CAnimationControllerProxy.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CTerrainAlignmentGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/FSM/CAutoVarFSM.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithIntegerData.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithReal32Data.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NContainerUtils.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/NSteeringBehaviors.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSteering.hpp"
#include "rstl/algorithm.hpp"

static const EGOComponentType kDynamicActorCollisionType = EGOComponentType(0x21c57d2b);
static const EGOComponentType kAnimationControllerType = EGOComponentType(0xbca078f7);
static const EGOComponentType kCreatureMovementType = EGOComponentType(0xa60a6693);
static const EGOComponentType kPathFindType = EGOComponentType(0xd0368513);
static const EGOComponentType kTerrainAlignmentType = EGOComponentType(0x2d0f036c);
static const EGOComponentType kResetObjectType = EGOComponentType(0x7db10f4c);
static const EGOComponentType kFSMControllerType = EGOComponentType(0x8f6c4769);

// The events of the animations it listens to.
enum { kUE_RotateToFaceTarget = 0x4e4a, kUE_SnapToFaceTarget = 0x4e4e, kUE_DisableSteering = 0x4e56 };

COMPONENT_CASTS_SOURCE(CSteeringGOC, 0x2c9d30b)

CSteeringGOC::CSteeringGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mAfterThinkSlot(*this, &CSteeringGOC::AfterThink)
, mPhysicsId(kInvalidUniqueId)
, mAnimationControllerId(kInvalidUniqueId)
, mMovementId(kInvalidUniqueId)
, mPathFindId(kInvalidUniqueId)
, mTerrainAlignmentId(kInvalidUniqueId)
, mSteering(CVector3f::skZeroVector)
, mSeparation(CVector3f::skZeroVector)
, mFaceDirection(CVector3f::skZeroVector)
, mTargetOffsetAngle(CRelAngle::FromDegrees(AsReal(Properties< SLdrSteering >().x8_)))
, mTotalWeight(0.f)
, mFaceTargetMode(kFTM_None)
, mHasCommands(false)
, mSteeringEnabled(true)
, mLastFrame(-1)
, xf4_(0)
, mFaceTargetId()
, mOverrideFaceTargetId() {}

COMPONENT_TYPE_SOURCE(CSteeringGOC, 0x2c9d30b)

COMPONENT_INTERFACE_SOURCE(CSteeringGOC, 0x2c9d30b)

void CSteeringGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xe07145e4:
    OnAction_SetTargetOffsetAngle(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  }
}

CSteeringGOC::~CSteeringGOC() {}

void CSteeringGOC::OnAction_SetTargetOffsetAngle(CStateManager& mgr, const CScriptMsg& msg,
                                                 const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    mTargetOffsetAngle = CRelAngle::FromDegrees(payload.mValue);
  }
}

void CSteeringGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mAfterThinkSlot.Disconnect();
  if (mPreUpdateConnection.get()) {
    mPreUpdateConnection->Clear();
    mPreUpdateConnection.reset();
  }
  mProcessSteeringHandlers.clear();
  mAllowTurnToFaceTarget.clear();
  mPreferredVelocities.clear();
}

void CSteeringGOC::AfterThink(CStateManager& mgr, float dt) {
  if (dt > 0.f && (!close_enough(mSteering, CVector3f::skZeroVector, 0.0001f) ||
                   !close_enough(mSeparation, CVector3f::skZeroVector, 0.0001f))) {
    if (GetAnimationControllerGOC(mgr)->GetMovementHandler().HasAny(
            CAnimationMovementHandler::skMovementFlagsStopTranslation) &&
        mSteeringEnabled) {
      BlendSteeringCommands();
      if (CPhysicsObject* physics = GetPhysicsGOC(mgr)->PhysicsObject(mgr)) {
        const float factor =
            GetAnimationControllerGOC(mgr)->GetCurrentPlaybackRate() * physics->GetState().GetMass();
        physics->State().AddMomentumlessImpulse(mSteering * factor);
      }
      GetMovementGOC(mgr)->SetSteeringDirection(mSteering.AsNormalizedOrZero());
    }
  }
  ClearSteeringCommands();
}

// The name is a guess.
inline void CSteeringGOC::ConnectPreUpdate(CStateManager& mgr) {
  mPreUpdateConnection = GetAnimationControllerGOC(mgr)->AnimationController().PreUpdateSignal().Connect(
      SFSMStateConnection::TCallback(this, &CSteeringGOC::UpdateSteering));
}

void CSteeringGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  SetupRequiredComponents(mgr);
  if (mPhysicsId == kInvalidUniqueId || mAnimationControllerId == kInvalidUniqueId ||
      mMovementId == kInvalidUniqueId) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  const TUniqueId resetId = EntityGOC()->GetFirstComponentByComponentType(kResetObjectType);
  if (resetId != kInvalidUniqueId) {
    if (CResetObjectGOC* reset = static_cast< CResetObjectGOC* >(mgr.ObjectManager().ComponentById(resetId))) {
      reset->ConnectReset(TFunctorR< void, CStateManager&, const NResetObject::SResetContext& >(this, &CSteeringGOC::Reset));
    }
  }
  const TUniqueId controllerId = EntityGOC()->GetFirstComponentByComponentType(kFSMControllerType);
  if (controllerId != kInvalidUniqueId) {
    if (CFSMControllerGOC* controller =
            static_cast< CFSMControllerGOC* >(mgr.ObjectManager().ComponentById(controllerId))) {
      controller->ConnectConnectFSM(CFSMControllerGOC::TConnectFSMCallback(this, &CSteeringGOC::ConnectFSM),
                                    CFSMControllerGOC::kCFP_Normal);
    }
  }
  if (!mPreUpdateConnection.get() && IsReallyActive()) {
    ConnectPreUpdate(mgr);
  }
  AddAnimationUserEventHandlers(mgr);
}

void CSteeringGOC::SetupRequiredComponents(const CStateManager& mgr) {
  const CEntityGOC* entity = EntityGOC();
  mPhysicsId = entity->GetFirstComponentByComponentType(kDynamicActorCollisionType);
  if (mPhysicsId == kInvalidUniqueId) {
    return;
  }
  mAnimationControllerId = entity->GetFirstComponentByComponentType(kAnimationControllerType);
  if (mAnimationControllerId == kInvalidUniqueId) {
    return;
  }
  mMovementId = entity->GetFirstComponentByComponentType(kCreatureMovementType);
  if (mMovementId == kInvalidUniqueId) {
    return;
  }
  mPathFindId = entity->GetFirstComponentByComponentType(kPathFindType);
  mTerrainAlignmentId = entity->GetFirstComponentByComponentType(kTerrainAlignmentType);
}

void CSteeringGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  ClearSteeringCommands();
  mSteeringEnabled = true;
  mFaceTargetMode = kFTM_None;
  mTargetOffsetAngle = CRelAngle::FromRadians(0.f);
  mOverrideFaceTargetId = TFaceTargetIdFunctor();
  ClearMaxSpeed(mgr);
  mMinSpeed.clear();
}

void CSteeringGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("UpdateSteering"), SFSMFunctionConnection::TCallback(this, &CSteeringGOC::UpdateSteering)},
      {FSM_NAME("SetTurnSpeed"), SFSMFunctionConnection::TCallback(this, &CSteeringGOC::SetTurnSpeed)},
      {FSM_NAME("RestoreDefaultTurnSpeed"),
       SFSMFunctionConnection::TCallback(this, &CSteeringGOC::RestoreDefaultTurnSpeed)},
      {FSM_NAME("EnableRotateToFaceTarget"),
       SFSMFunctionConnection::TCallback(this, &CSteeringGOC::EnableRotateToFaceTarget)},
      {FSM_NAME("DisableRotateToFaceTarget"),
       SFSMFunctionConnection::TCallback(this, &CSteeringGOC::DisableRotateToFaceTarget)},
  };
  machine.ConnectFunctions(functions, 5);
}

void CSteeringGOC::UpdateSteering(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt) {
  UpdateSteering(mgr, dt);
}

void CSteeringGOC::AddAnimationUserEventHandlers(CStateManager& mgr) {
  CAnimationUserEventRouter& router = GetAnimationControllerGOC(mgr)->UserEventRouter();
  router.AddHandler(kUE_RotateToFaceTarget,
                    CAnimationUserEventRouter::THandler(this, &CSteeringGOC::HandleRotateToFaceTarget));
  router.AddHandler(kUE_SnapToFaceTarget,
                    CAnimationUserEventRouter::THandler(this, &CSteeringGOC::HandleSnapToFaceTarget));
  router.AddHandler(kUE_DisableSteering,
                    CAnimationUserEventRouter::THandler(this, &CSteeringGOC::HandleDisableSteering));
}

void CSteeringGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->AfterThink().Connect(mAfterThinkSlot);
  SetFunctorsActive(mgr, IsReallyActive());
}

void CSteeringGOC::SetFunctorsActive(CStateManager& mgr, bool active) {
  mAfterThinkSlot.SetActive(active);
  if (active) {
    if (!mPreUpdateConnection.get()) {
      ConnectPreUpdate(mgr);
    }
  } else if (mPreUpdateConnection.get()) {
    mPreUpdateConnection->Clear();
    mPreUpdateConnection.reset();
  }
}

void CSteeringGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  SetFunctorsActive(mgr, IsReallyActive());
}

NGeneration::EResetResult CSteeringGOC::ResetForGeneration(CStateManager& mgr,
                                                           const NGeneration::SGenerateOptions& options) {
  SetupRequiredComponents(mgr);
  if (mPhysicsId == kInvalidUniqueId || mAnimationControllerId == kInvalidUniqueId ||
      mMovementId == kInvalidUniqueId) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  } else {
    Reset(mgr, NResetObject::SResetContext(0));
  }
  return NGeneration::EResetResult(0);
}

// Nothing: the states do it.
void CSteeringGOC::UpdateSteering(CStateManager& mgr, const CFSMProperties& properties, float dt) {}

void CSteeringGOC::SetTurnSpeed(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  if (const SLdrFSMEditorFunctionWithReal32Data* data =
          SLdrFSMEditorFunctionWithReal32Data::GetProperties(properties)) {
    GetAnimationControllerGOC(mgr)->AnimationController().SetTurnSpeed(
        CRelAngle::FromDegrees(data->xc_).AsDegrees());
  } else if (const SLdrFSMEditorFunctionWithIntegerData* variable =
                 SLdrFSMEditorFunctionWithIntegerData::GetProperties(properties)) {
    const rstl::optional_object< float > speed =
        GetAnimationControllerGOC(mgr)->GetAnimationController().GetAutoVarFSM().GetReal32FromVar(variable->xc_);
    if (speed.valid()) {
      GetAnimationControllerGOC(mgr)->AnimationController().SetTurnSpeed(CRelAngle::FromDegrees(*speed).AsDegrees());
    }
  }
}

void CSteeringGOC::RestoreDefaultTurnSpeed(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  GetAnimationControllerGOC(mgr)->RestoreDefaultTurnSpeed();
}

void CSteeringGOC::EnableRotateToFaceTarget(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  SetFaceTargetMode(kFTM_Rotate);
}

void CSteeringGOC::DisableRotateToFaceTarget(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  SetFaceTargetMode(kFTM_None);
}

void CSteeringGOC::ClearSteeringCommands() {
  mSteering = CVector3f::skZeroVector;
  mSeparation = CVector3f::skZeroVector;
  mFaceDirection = CVector3f::skZeroVector;
  mTotalWeight = 0.f;
  mHasCommands = false;
}

void CSteeringGOC::ClearMaxSpeed(CStateManager& mgr) {
  if (mMaxSpeed.valid()) {
    mMaxSpeed.clear();
    for (const TMaxSpeedChangedFunctor& functor : mMaxSpeedChanged) {
      functor(mgr, mMaxSpeed);
    }
  }
}

void CSteeringGOC::UpdateSteering(CStateManager& mgr, float dt) {
  if (mLastFrame == mgr.GetFrameCount()) {
    return;
  }
  mLastFrame = mgr.GetFrameCount();
  for (const TProcessSteeringHandler& handler : mProcessSteeringHandlers) {
    if (handler(mgr, dt) == NCommonFunctors::kUR_Done) {
      break;
    }
  }
  if (AllowTurnToFaceTarget(mgr)) {
    switch (mFaceTargetMode) {
    case kFTM_Rotate:
      TurnToFaceTarget(mgr);
      break;
    case kFTM_Snap:
      SnapToFaceTarget(mgr);
      break;
    case kFTM_TargetsFacing:
      TurnToFaceTargetsFacing(mgr);
      break;
    default:
      break;
    }
  }
  BlendSteeringCommands();
  if (!mSteeringEnabled) {
    mSteering = CVector3f::skZeroVector;
    mSeparation = CVector3f::skZeroVector;
  }
  CAnimationControllerGOC* controller = GetAnimationControllerGOC(mgr);
  controller->AnimationController().SetSteering(mSteering);
  controller->AnimationController().SetFaceDirection(mFaceDirection);
  controller->AnimationController().SetTargetFacing(mFaceDirection);
  controller->AnimationController().SetUp(mUp);
  if (!close_enough(mSteering, CVector3f::skZeroVector, 0.0001f)) {
    GetMovementGOC(mgr)->SetSteeringDirection(mSteering.AsNormalized());
  }
  for (const TSteeringFinishedFunctor& functor : mSteeringFinished) {
    functor(mgr, mSteering, dt);
  }
}

bool CSteeringGOC::AllowTurnToFaceTarget(const CStateManager& mgr) const {
  if (!Properties< SLdrSteering >().xc_) {
    return false;
  }
  for (const TAllowTurnFunctor& functor : mAllowTurnToFaceTarget) {
    if (!functor(mgr)) {
      return false;
    }
  }
  return true;
}

void CSteeringGOC::TurnToFaceTarget(const CStateManager& mgr) {
  const CGameObjectComponent* target = mgr.GetObjectManager().GetComponentById(GetFaceTargetId(mgr));
  if (!target || !target->EntityGOC()) {
    return;
  }
  const CVector3f delta =
      target->EntityGOC()->Placement().mTranslation - EntityGOC()->Placement().mTranslation;
  if (!delta.IsNormalizable()) {
    return;
  }
  if (!Properties< SLdrSteering >().xd_) {
    mFaceDirection = CVector3f(delta.GetX(), 0.f, delta.GetZ()).AsNormalizedOrZero();
    mUp.clear();
    if (mTargetOffsetAngle.AsRadians() != 0.f) {
      mFaceDirection = CTransform4f::RotateY(mTargetOffsetAngle) * mFaceDirection;
    }
  } else if (const CTerrainAlignmentGOC* terrain = GetTerrainAlignmentComponent(mgr)) {
    const rstl::optional_object< CPlane > plane = terrain->GetAlignment()->GetPlane();
    if (!plane.valid()) {
      return;
    }
    mUp = plane->GetNormal();
    if (!Properties< SLdrSteering >().xe_) {
      mFaceDirection = plane->ProjectVectorOntoPlane(delta).AsNormalizedOrZero();
    } else {
      CVector3f largest = CVector3f(0.f, 0.f, 0.f);
      const int dimension = delta.GetLargestMagnitudeDim();
      largest[dimension] = delta[dimension];
      mFaceDirection = plane->ProjectVectorOntoPlane(largest).AsNormalizedOrZero();
    }
    if (mTargetOffsetAngle.AsRadians() != 0.f) {
      mFaceDirection = CTransform4f::RotateAxisAngle(CUnitVector3f(*mUp), mTargetOffsetAngle) * mFaceDirection;
    }
  }
}

void CSteeringGOC::TurnToFaceTargetsFacing(const CStateManager& mgr) {
  const CGameObjectComponent* target = mgr.GetObjectManager().GetComponentById(GetFaceTargetId(mgr));
  if (!target || !target->EntityGOC()) {
    return;
  }
  const CVector3f facing = target->EntityGOC()->Placement().mTransform.GetColumn(2);
  if (facing.IsNormalizable()) {
    mFaceDirection = CVector3f(facing.GetX(), 0.f, facing.GetZ()).AsNormalizedOrZero();
  }
}

void CSteeringGOC::SnapToFaceTarget(CStateManager& mgr) {
  const CGameObjectComponent* target = mgr.GetObjectManager().GetComponentById(GetFaceTargetId(mgr));
  if (!target || !target->EntityGOC()) {
    return;
  }
  const CVector3f delta =
      target->EntityGOC()->Placement().mTranslation - EntityGOC()->Placement().mTranslation;
  if (CVector2f(delta.GetX(), delta.GetZ()).IsNormalizable()) {
    SnapToFaceDirection(mgr, delta);
  }
}

void CSteeringGOC::BlendSteeringCommands() {
  if (!mHasCommands) {
    return;
  }
  if (mTotalWeight > 1.1920929e-07f) {
    const float scale = 1.f / mTotalWeight;
    mFaceDirection = mFaceDirection * scale;
    mFaceDirection.NormalizeOrZero();
    if (xf4_ == 0) {
      mSteering = mSteering * scale;
    }
  }
  mSteering += mSeparation;
  if (!close_enough(mSteering, CVector3f::skZeroVector, 0.0001f) && (mMinSpeed.valid() || mMaxSpeed.valid())) {
    const float minSpeed = mMinSpeed.valid() ? *mMinSpeed : 0.f;
    const float maxSpeed = mMaxSpeed.valid() ? *mMaxSpeed : 3.4028235e+38f;
    const float speed = mSteering.Magnitude();
    mSteering = mSteering * (1.f / speed) * CMath::FastMin(CMath::FastMax(minSpeed, speed), maxSpeed);
  }
  mHasCommands = false;
}

CAnimationControllerGOC* CSteeringGOC::GetAnimationControllerGOC(const CStateManager& mgr) const {
  return const_cast< CAnimationControllerGOC* >(
      CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId)));
}

void CSteeringGOC::AddSteeringCommand(const CVector3f& steering, const CVector3f& faceDirection, float weight) {
  if (weight > 1.1920929e-07f) {
    mTotalWeight += weight;
    mSteering += steering * weight;
    mFaceDirection += faceDirection * weight;
    mHasCommands = true;
  }
}

void CSteeringGOC::AddSeparationSteeringCommand(const CVector3f& separation) {
  mSeparation += separation;
  mHasCommands = true;
}

void CSteeringGOC::AvoidActors(const CStateManager& mgr, float weight, float range, float maxSpeed,
                               TSeparationFunctor functor) {
  if (range <= 0.f || maxSpeed <= 0.f) {
    return;
  }
  const CVector3f separation = CalculateSeparationMovement(mgr, weight, range, functor);
  if (!close_enough(separation, CVector3f::skZeroVector, 0.0001f)) {
    const float length = separation.Magnitude();
    const float speed = CMath::Clamp(0.f, length, 1.f) * maxSpeed + 0.f;
    AddSeparationSteeringCommand(separation * (1.f / length) * speed);
  }
}

// The first creature of the areas from this one on, whose list it leaves in the iterator.
template < typename Iterator >
static inline const CCreatureBaseGOC* FirstCreature(Iterator& list, const Iterator& end) {
  for (; list != end; ++list) {
    if (*list) {
      if (const CCreatureBaseGOC* const first =
              static_cast< const TCreatureBaseList& >(**list).GetObjects().first()) {
        return first;
      }
    }
  }
  return nullptr;
}

CVector3f CSteeringGOC::CalculateSeparationMovement(const CStateManager& mgr, float weight, float range,
                                                    TSeparationFunctor functor) {
  CVector3f separation = CVector3f::skZeroVector;
  if (range <= 0.f) {
    return separation;
  }
  const CTransform4f& xf = EntityGOC()->Placement().mTransform;
  const float radius = NActorTargeting::GetEntityRadius(mgr, *EntityGOC());
  const auto& lists = mgr.GetObjectManager().GetGameObjectSmallList(NGameObjectList::kSL_Creatures);
  auto list = lists.begin();
  const auto end = lists.end();
  const CCreatureBaseGOC* creature = FirstCreature(list, end);
  while (creature != nullptr) {
    // Looked up before anything is done with this one.
    const CCreatureBaseGOC* next = creature->GetNextCreature();
    if (next == nullptr) {
      ++list;
      next = FirstCreature(list, end);
    }
    if (NActorTargeting::HasPhysicalRadius(*creature->EntityGOC())) {
      separation += CalculateSeparationMovement(mgr, weight, range, *creature->EntityGOC(), xf, radius, functor);
    }
    creature = next;
  }
  if (const CEntityGOC* player = mgr.GameData()->GetPlayer()) {
    separation += CalculateSeparationMovement(mgr, weight, range, *player, xf, radius, functor);
  }
  return separation;
}

CVector3f CSteeringGOC::CalculateSeparationMovement(const CStateManager& mgr, float weight, float range,
                                                    const CEntityGOC& other, const CTransform4f& xf, float radius,
                                                    TSeparationFunctor functor) {
  if (!other.IsReallyActive() || other.GetUniqueId() == GetEntityUniqueId()) {
    return CVector3f::skZeroVector;
  }
  const CVector3f delta = other.Placement().mTransform.GetTranslation() - xf.GetTranslation();
  const float otherRadius = NActorTargeting::GetEntityRadius(mgr, other);
  if (functor) {
    functor(mgr, other, weight, range);
  } else {
    const CPathFindGOC* pathFind = GetPathfindingComponent(mgr);
    if (pathFind && pathFind->GetSearch()->GetObstructionEntities().Contains(other.GetUniqueId())) {
      return CVector3f::skZeroVector;
    }
  }
  const float reach = otherRadius + (range + radius);
  if (delta.MagSquared() > reach * reach || !NActorTargeting::IsAlive(mgr, other)) {
    return CVector3f::skZeroVector;
  }
  const CVector3f separation =
      NSteeringBehaviors::Separation(xf, radius, other.Placement().mTranslation, otherRadius, weight, range);
  return CVector3f(separation.GetX(), 0.f, separation.GetZ());
}

CPathFindGOC* CSteeringGOC::GetPathfindingComponent(const CStateManager& mgr) const {
  return const_cast< CPathFindGOC* >(
      CPathFindGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPathFindId)));
}

void CSteeringGOC::SetFaceTargetMode(EFaceTargetMode mode) {
  if (mFaceTargetMode != mode) {
    mFaceTargetMode = mode;
  }
}

TUniqueId CSteeringGOC::GetFaceTargetId(const CStateManager& mgr) const {
  if (mOverrideFaceTargetId) {
    return mOverrideFaceTargetId(mgr);
  }
  if (mFaceTargetId) {
    return mFaceTargetId(mgr);
  }
  return kInvalidUniqueId;
}

bool CSteeringGOC::HasFaceTargetEntity(const CStateManager& mgr) const {
  return GetFaceTargetId(mgr) != kInvalidUniqueId;
}

void CSteeringGOC::ConnectFaceTargetId(const TFaceTargetIdFunctor& functor) { mFaceTargetId = functor; }

void CSteeringGOC::ConnectOverrideFaceTargetId(const TFaceTargetIdFunctor& functor) {
  mOverrideFaceTargetId = functor;
}

void CSteeringGOC::SetMaxSpeed(CStateManager& mgr, float speed) {
  if (!mMaxSpeed.valid() || *mMaxSpeed != speed) {
    mMaxSpeed = speed;
    for (const TMaxSpeedChangedFunctor& functor : mMaxSpeedChanged) {
      functor(mgr, mMaxSpeed);
    }
  }
}

void CSteeringGOC::ConnectMaxSpeedChanged(const TMaxSpeedChangedFunctor& functor) {
  NContainerUtils::make_room(mMaxSpeedChanged, mMaxSpeedChanged.size() + 1);
  mMaxSpeedChanged.push_back(functor);
}

void CSteeringGOC::ConnectAllowTurnToFaceTarget(const TAllowTurnFunctor& functor) {
  NContainerUtils::make_room(mAllowTurnToFaceTarget, mAllowTurnToFaceTarget.size() + 1);
  mAllowTurnToFaceTarget.push_back(functor);
}

void CSteeringGOC::ConnectCollisionAvoidancePreferredVelocity(const TPreferredVelocityFunctor& functor,
                                                              NCreature::EPreferredVelocityPriority priority) {
  NContainerUtils::make_room(mPreferredVelocities, mPreferredVelocities.size() + 1);
  mPreferredVelocities.push_back(CSortedFunctor< TPreferredVelocityFunctor >(int(priority), functor));
  rstl::sort(mPreferredVelocities.begin(), mPreferredVelocities.end());
}

rstl::optional_object< CVector3f > CSteeringGOC::GetPreferredVelocity(const CStateManager& mgr) const {
  for (const CSortedFunctor< TPreferredVelocityFunctor >& sorted : mPreferredVelocities) {
    const rstl::optional_object< CVector3f > velocity = sorted.GetFunctor()(mgr);
    if (velocity.valid()) {
      return velocity;
    }
  }
  return rstl::optional_object< CVector3f >();
}

CTerrainAlignmentGOC* CSteeringGOC::GetTerrainAlignmentComponent(const CStateManager& mgr) const {
  return const_cast< CTerrainAlignmentGOC* >(
      CTerrainAlignmentGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTerrainAlignmentId)));
}

void CSteeringGOC::SnapToFaceDirection(CStateManager& mgr, const CVector3f& direction) {
  if (!CVector2f(direction.GetX(), direction.GetZ()).IsNormalizable()) {
    return;
  }
  const CVector3f position = EntityGOC()->Placement().mTranslation;
  mFaceDirection = CVector3f(direction.GetX(), 0.f, direction.GetZ()).AsNormalizedOrZero();
  if (mTargetOffsetAngle.AsRadians() != 0.f) {
    mFaceDirection = CTransform4f::RotateY(mTargetOffsetAngle) * mFaceDirection;
  }
  const CTransform4f xf =
      CTransform4f::LookAt(position, position + mFaceDirection, CVector3f::skUpVector, 1.9073486e-06f);
  GetMovementGOC(mgr)->Teleport(mgr, xf, CPhysicsObject::kRP_Yes);
}

CDynamicActorCollisionGOC* CSteeringGOC::GetPhysicsGOC(const CStateManager& mgr) const {
  return const_cast< CDynamicActorCollisionGOC* >(
      CDynamicActorCollisionGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPhysicsId)));
}

CCreatureMovementGOC* CSteeringGOC::GetMovementGOC(const CStateManager& mgr) const {
  return const_cast< CCreatureMovementGOC* >(
      CCreatureMovementGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mMovementId)));
}

void CSteeringGOC::HandleRotateToFaceTarget(CStateManager& mgr, const CAnimUserNotify& notify) {
  SetFaceTargetMode(notify.GetValue() == 1 ? kFTM_Rotate : kFTM_None);
}

void CSteeringGOC::HandleSnapToFaceTarget(CStateManager& mgr, const CAnimUserNotify& notify) {
  if (notify.GetValue() != 0) {
    SetFaceTargetMode(notify.GetValue() == 1 ? kFTM_Snap : kFTM_None);
  } else {
    SnapToFaceTarget(mgr);
  }
}

void CSteeringGOC::HandleDisableSteering(CStateManager& mgr, const CAnimUserNotify& notify) {
  mSteeringEnabled = notify.GetValue() == 2;
}

void CSteeringGOC::ConnectProcessSteeringHandler(const TProcessSteeringHandler& handler) {
  NContainerUtils::make_room(mProcessSteeringHandlers, mProcessSteeringHandlers.size() + 1);
  mProcessSteeringHandlers.push_back(handler);
}

void CSteeringGOC::DisconnectProcessSteeringHandler(const TProcessSteeringHandler& handler) {
  for (int i = 0; i < mProcessSteeringHandlers.size(); ++i) {
    if (mProcessSteeringHandlers[i] == handler) {
      const int last = mProcessSteeringHandlers.size() - 1;
      if (i != last) {
        mProcessSteeringHandlers[i] = mProcessSteeringHandlers[last];
      }
      mProcessSteeringHandlers.pop_back();
      return;
    }
  }
}

void CSteeringGOC::ConnectSteeringFinished(const TSteeringFinishedFunctor& functor) {
  NContainerUtils::make_room(mSteeringFinished, mSteeringFinished.size() + 1);
  mSteeringFinished.push_back(functor);
}

COMPONENT_CONSTRUCT(CSteeringGOC)
COMPONENT_SIZE(CSteeringGOC)
