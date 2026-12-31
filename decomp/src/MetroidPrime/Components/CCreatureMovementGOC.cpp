#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"

#include "Collision/CCollidableObject.hpp"
#include "Collision/CCollisionMaterial.hpp"
#include "Collision/CExcludeCollisionFilter.hpp"
#include "Collision/CIncludeCollisionFilter.hpp"
#include "Collision/CIncludeExcludeCollisionFilter.hpp"
#include "Kyoto/Animation/CAnimNotify.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/NCollisionRayCast.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CAnimationUserEventRouter.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureHealthGOC.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/Components/IPhysicsGOC.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithIntegerData.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithPASEnum.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithReal32Data.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithPASEnum.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureMovement.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMovementContextActionPayload.hpp"
#include "rstl/reserve_more.hpp"

static const NScriptMsg::EScriptEvent skLanded = {0xb637e6ae};
static const NScriptMsg::EScriptEvent skTeleported = {0xbaf6c3f1};
static const EComponentInterfaceType skPhysicsInterface = EComponentInterfaceType(0xfbbdacd);
static const CCollisionFilterList skGroundInclude(0x2000);
static const CCollisionFilterList skGroundExclude(5);
static const float skTolerance = 0.0001f;

static inline int OppositeDirection(const int direction) {
  static const int skOpposites[] = {1, 0, 3, 2, 5, 4};
  return skOpposites[direction];
}

static inline NActorMovement::EContext ContextOf(const int parameter) {
  static const int skContexts[] = {-1, 0, 1, 2, 3, 4, 5};
  return NActorMovement::EContext(skContexts[parameter]);
}

static inline CVector3f PlaceOf(const CTransform4f& xf) {
  return CVector3f(xf.Get(0, 3), xf.Get(1, 3), xf.Get(2, 3));
}

inline void CCreatureMovementGOC::StopRiding() {
  mTerrainAlignment.reset(nullptr);
  mPlatformId = kInvalidPhysicsObjectId;
}
inline CPhysicsObject* CCreatureMovementGOC::PhysicsOf(CStateManager& mgr) const {
  return const_cast< CDynamicActorCollisionGOC* >(GetPhysicsComponent(mgr))->PhysicsObject(mgr);
}

COMPONENT_CASTS_SOURCE(CCreatureMovementGOC, 0xa60a6693)

COMPONENT_TYPE_SOURCE(CCreatureMovementGOC, 0xa60a6693)

void CCreatureMovementGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xd895af6:
    OnAction_RequestChangeMovementContext(mgr, msg, PayloadOf< SLdrMovementContextActionPayload >(msg));
    break;
  case 0x35ed46ea:
    OnAction_Teleport(mgr, msg);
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
  }
}

void CCreatureMovementGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->BeforeThink().Connect(mBeforeThinkSlot);
  mBeforeThinkSlot.SetActive(IsReallyActive());
}

void CCreatureMovementGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mBeforeThinkSlot.Disconnect();
  mPostUpdateConnection.reset(nullptr);
  mTerrainAlignment.reset(nullptr);
}

void CCreatureMovementGOC::OnAction_RequestChangeMovementContext(CStateManager& mgr, const CScriptMsg& msg,
                                                                 const SLdrMovementContextActionPayload& payload) {
  if (IsReallyActive()) {
    RequestChangeMovementContext(mgr, NActorMovement::EContext(payload.mMovementContext));
  }
}

void CCreatureMovementGOC::OnAction_Teleport(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && msg.GetOriginator().mTransform.valid()) {
    const CCreatureHealthGOC* const health =
        FindComponent< CCreatureHealthGOC >(mgr, *EntityGOC(), kGOC_CreatureHealth);
    if (health == nullptr || !health->IsDead()) {
      Teleport(mgr, *msg.GetOriginator().mTransform, CPhysicsObject::kRP_Yes);
      QueueScriptMsgs(skTeleported, mgr);
    }
  }
}

CCreatureMovementGOC::CCreatureMovementGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mBeforeThinkSlot(this, &CCreatureMovementGOC::BeforeThink)
, mPhysicsId(kInvalidUniqueId)
, mAnimationControllerId(kInvalidUniqueId)
, mPathFindId(kInvalidUniqueId)
, mCustomMoveContext()
, mMovementContext(NActorMovement::EContext(Properties< SLdrCreatureMovement >().mMovementContext))
, mRequestedMovementContext(-1)
, mMovementDirection(Properties< SLdrCreatureMovement >().mMovementDirection)
, xc0_(Properties< SLdrCreatureMovement >().mAlignmentMode)
, mInitialTransform(CTransform4f::skIdentity)
, mGroundFilter(rstl::make_rc_ptr< CIncludeExcludeCollisionFilter >(CIncludeCollisionFilter(skGroundInclude),
                                                                    CExcludeCollisionFilter(skGroundExclude)))
, mPlatformId(kInvalidPhysicsObjectId)
, mShouldRidePlatform(false)
, mRidesPlatform(false) {}

void CCreatureMovementGOC::BeforeThink(CStateManager& mgr, float dt) {
  mSteeringDirection.clear();
  if (!mShouldRidePlatform) {
    if (mRidesPlatform) {
      StopRiding();
      mRidesPlatform = false;
    }
    return;
  }
  if (mTerrainAlignment.get() == nullptr) {
    CreateTerrainAlignment();
    FindPlatformToRide(mgr);
  }
  if (!mRidesPlatform) {
    StopRiding();
    mShouldRidePlatform = false;
  } else if (CPhysicsObject* const physics = PhysicsOf(mgr)) {
    physics->State().SetRiderController(TPhysicsObjectId(mPlatformId));
  }
}

CCreatureMovementGOC::~CCreatureMovementGOC() {}

void CCreatureMovementGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (!CacheRequiredComponentIds()) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  CacheOptionalComponentIds();
  if (Properties< SLdrCreatureMovement >().x2d_) {
    mMovementTypeConnection =
        const_cast< CDynamicActorCollisionGOC* >(GetPhysicsComponent(mgr))
            ->AddMovementTypeChangedCallback({this, &CCreatureMovementGOC::PhysicsMovementTypeChanged});
  }
  mInitialTransform = EntityGOC()->Placement().mTransform;
  if (int(Properties< SLdrCreatureMovement >().mMovementContext) == 0) {
    SnapToGround(mgr);
  }
  ConnectCreatureFunctors(mgr);
  AddAnimationUserEventHandlers(mgr);
}

bool CCreatureMovementGOC::CacheRequiredComponentIds() {
  mPhysicsId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_DynamicActorCollision));
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  return mPhysicsId != kInvalidUniqueId && mAnimationControllerId != kInvalidUniqueId;
}

void CCreatureMovementGOC::CacheOptionalComponentIds() {
  mPathFindId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_PathFind));
}

void CCreatureMovementGOC::PhysicsMovementTypeChanged(CStateManager& mgr, CDynamicActorCollisionGOC& physics) {
  if (mMovementContext != 4 && mMovementContext != 5) {
    static const int skContexts[] = {0, 1, 2, 2};
    SetMovementContext(mgr, NActorMovement::EContext(skContexts[physics.GetFramesInAir()]));
  }
}

void CCreatureMovementGOC::SnapToGround(CStateManager& mgr) {
  if (CPhysicsObject* const physics = PhysicsOf(mgr)) {
    const CPhysicsWorld& world = *mgr.PhysicsWorld();
    const rstl::optional_object< CVector3f > offset = NPhysicsCollision::CalculateOffsetToSafeCollisionPoint(
        world, *physics, physics->GetTransform(), GetPhysicsComponent(mgr)->GetStepDownDistance());
    if (offset.valid()) {
      CTransform4f xf = EntityGOC()->Placement().mTransform;
      xf.AddTranslation(*offset);
      Teleport(mgr, xf, CPhysicsObject::kRP_Yes);
    }
  }
}

void CCreatureMovementGOC::ConnectCreatureFunctors(CStateManager& mgr) {
  mPostUpdateConnection = const_cast< CDynamicActorCollisionGOC* >(GetPhysicsComponent(mgr))
                              ->AddPostUpdateCallback({this, &CCreatureMovementGOC::PostPhysicsUpdate});
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureMovementGOC::Reset});
  }
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureMovementGOC::ConnectFSM}, CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CAnimationControllerGOC* const animation =
          FindComponent< CAnimationControllerGOC >(mgr, *EntityGOC(), kGOC_AnimationController)) {
    animation->ConnectAnimationRotation({this, &CCreatureMovementGOC::RotateOR}, CAnimationControllerGOC::kARP_First);
    animation->ConnectAnimationDisplacement({this, &CCreatureMovementGOC::MoveOR}, CAnimationControllerGOC::kADP_First);
  }
}

void CCreatureMovementGOC::AddAnimationUserEventHandlers(CStateManager& mgr) {
  CAnimationUserEventRouter& router =
      const_cast< CAnimationControllerGOC* >(GetAnimationControllerGOC(mgr))->UserEventRouter();
  router.AddHandler(0, {this, &CCreatureMovementGOC::HandleLanding});
  router.AddHandler(1, {this, &CCreatureMovementGOC::HandleTakeoff});
  router.AddHandler(20000, {this, &CCreatureMovementGOC::HandleFlipMovementDirection});
  router.AddHandler(0x4e57, {this, &CCreatureMovementGOC::HandleStop});
  router.AddHandler(0x4e79, {this, &CCreatureMovementGOC::HandleGravity});
  router.AddHandler(0x4e55, {this, &CCreatureMovementGOC::HandleGravity});
  router.AddHandler(0x4e42, {this, &CCreatureMovementGOC::HandleRidePlatform});
  router.AddHandler(0x4e6c, {this, &CCreatureMovementGOC::HandleSetMovementContextToRequested});
}

void CCreatureMovementGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mBeforeThinkSlot.SetActive(IsReallyActive());
  if (IsReallyActive()) {
    if (mPostUpdateConnection.get() == nullptr) {
      mPostUpdateConnection = const_cast< CDynamicActorCollisionGOC* >(GetPhysicsComponent(mgr))
                                  ->AddPostUpdateCallback({this, &CCreatureMovementGOC::PostPhysicsUpdate});
    }
  } else {
    mPostUpdateConnection.reset(nullptr);
  }
}

// Keeps it upright.
void CCreatureMovementGOC::PostPhysicsUpdate(CStateManager& mgr, CDynamicActorCollisionGOC& physicsComponent,
                                             const float dt) {
  if (xc0_ != 1) {
    return;
  }
  if (const CPhysicsObject* const physics = GetPhysicsComponent(mgr)->GetPhysicsObject(mgr)) {
    CTransform4f xf = physics->GetTransform();
    if (xf.CanMakeUpright()) {
      xf.MakeUpright();
    } else {
      xf = xf * CTransform4f::RotateX(CRelAngle::FromRadians(xf.Get(1, 2) > 0.f ? 1.5707964f : -1.5707964f));
    }
    Teleport(mgr, xf, CPhysicsObject::kRP_Yes);
  }
}

NGeneration::EResetResult CCreatureMovementGOC::ResetForGeneration(CStateManager& mgr,
                                                                   const NGeneration::SGenerateOptions& options) {
  if (!CacheRequiredComponentIds()) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  } else {
    CacheOptionalComponentIds();
    mInitialTransform = EntityGOC()->Placement().mTransform;
    Reset(mgr, NResetObject::SResetContext(0));
  }
  return NGeneration::EResetResult(0);
}

void CCreatureMovementGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mMovementContext = NActorMovement::EContext(Properties< SLdrCreatureMovement >().mMovementContext);
  if (mMovementContext == NActorMovement::kC_Unknown2) {
    SetGravityEnabled(mgr, false);
  }
  const SLdrCreatureMovement& properties = Properties< SLdrCreatureMovement >();
  mRequestedMovementContext = -1;
  mMovementDirection = properties.mMovementDirection;
  xc0_ = properties.mAlignmentMode;
  mSteeringDirection.clear();
  if (properties.x2c_) {
    Teleport(mgr, mInitialTransform, CPhysicsObject::kRP_No);
  }
  if (int(Properties< SLdrCreatureMovement >().mMovementContext) == 0) {
    SnapToGround(mgr);
  }
  StopRiding();
  mShouldRidePlatform = false;
  mRidesPlatform = false;
}

void CCreatureMovementGOC::RequestChangeMovementContext(CStateManager& mgr, const NActorMovement::EContext context) {
  if (mMovementContext != context) {
    mRequestedMovementContext = context;
  }
}

void CCreatureMovementGOC::RequestChangeMovementContext(CStateManager& mgr, const CFSMProperties& properties,
                                                        const float dt) {
  if (const SLdrFSMEditorFunctionWithPASEnum* const data =
          SLdrFSMEditorFunctionWithPASEnum::GetProperties(properties)) {
    RequestChangeMovementContext(mgr, ContextOf(data->mParameter.GetValue()));
  }
}

void CCreatureMovementGOC::Teleport(CStateManager& mgr, const CTransform4f& xf,
                                    const CPhysicsObject::ERetainPrevious retain) {
  if (CPhysicsObject* const physics = PhysicsOf(mgr)) {
    physics->TeleportObject(xf, retain);
    EntityGOC()->SetTransform(xf);
  }
}

[[gnu::noinline]] void CCreatureMovementGOC::SetGravityEnabled(CStateManager& mgr, const bool enabled) {
  const CVector3f force = enabled ? GetPhysicsComponent(mgr)->GetWeight() : CVector3f(0.f, 0.f, 0.f);
  if (CPhysicsObject* const physics = PhysicsOf(mgr)) {
    physics->State().SetConstantForce(force);
  }
}

void CCreatureMovementGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("IsSideStepping"), {this, &CCreatureMovementGOC::IsSideStepping}},
      {FSM_NAME("IsMovementDirectionForwards"), {this, &CCreatureMovementGOC::IsMovementDirectionForwards}},
      {FSM_NAME("IsMovingAwayFromCamera"), {this, &CCreatureMovementGOC::IsMovingAwayFromCamera}},
      {FSM_NAME("IsPhysicsMoving"), {this, &CCreatureMovementGOC::IsPhysicsMoving}},
      {FSM_NAME("IsCurrentMovementContext"), {this, &CCreatureMovementGOC::IsCurrentMovementContext}},
      {FSM_NAME("IsGravityEnabled"), {this, &CCreatureMovementGOC::IsGravityEnabled}},
      {FSM_NAME("HasRequestedMovementContext"), {this, &CCreatureMovementGOC::HasRequestedMovementContext}},
      {FSM_NAME("IsMovementDirectionLeft"), {this, &CCreatureMovementGOC::IsMovementDirectionLeft}},
      {FSM_NAME("IsMovementDirectionRight"), {this, &CCreatureMovementGOC::IsMovementDirectionRight}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("FlipMovementDirection"), {this, &CCreatureMovementGOC::FlipMovementDirection}},
      {FSM_NAME("Stop"), {this, &CCreatureMovementGOC::Stop}},
      {FSM_NAME("EnableGravity"), {this, &CCreatureMovementGOC::EnableGravity}},
      {FSM_NAME("SetMovementContext"), {this, &CCreatureMovementGOC::SetMovementContext}},
      {FSM_NAME("RequestChangeMovementContext"), {this, &CCreatureMovementGOC::RequestChangeMovementContext}},
      {FSM_NAME("RotateTowardTarget"), {this, &CCreatureMovementGOC::RotateTowardTarget}},
      {FSM_NAME("RotateAwayFromTarget"), {this, &CCreatureMovementGOC::RotateAwayFromTarget}},
      {FSM_NAME("RestoreFlightForFlyers"), {this, &CCreatureMovementGOC::RestoreFlightForFlyers}},
      {FSM_NAME("TransferAnimationVelocityToPhysics"),
       {this, &CCreatureMovementGOC::TransferAnimationVelocityToPhysics}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
}

void CCreatureMovementGOC::RotateOR(CStateManager& mgr, const CQuaternion& rotation) {
  const_cast< CDynamicActorCollisionGOC* >(GetPhysicsComponent(mgr))->RotateInOneFrameOR(mgr, rotation);
}

void CCreatureMovementGOC::MoveOR(CStateManager& mgr, const CVector3f& move) {
  if (const CPhysicsObject* const physics = GetPhysicsComponent(mgr)->GetPhysicsObject(mgr)) {
    const CVector3f to = physics->GetTransform() * move;
    ConstrainedMoveWR(mgr, to - physics->GetState().GetTranslation());
  }
}

bool CCreatureMovementGOC::IsSideStepping(CStateManager& mgr, const CFSMProperties& properties) const {
  return mMovementDirection == 2 || mMovementDirection == 3;
}

bool CCreatureMovementGOC::IsMovementDirectionForwards(CStateManager& mgr, const CFSMProperties& properties) const {
  return mMovementDirection == 0;
}

bool CCreatureMovementGOC::IsMovingAwayFromCamera(CStateManager& mgr, const CFSMProperties& properties) const {
  return IsMovingAwayFromCamera(mgr);
}

bool CCreatureMovementGOC::IsMovingAwayFromCamera(const CStateManager& mgr) const {
  const CVector3f& position = EntityGOC()->Placement().mTranslation;
  const CVector3f velocity = GetVelocityWR(mgr);
  const CGameCamera& camera = mgr.GetDisplayManager()->GetCameraManager()->GetGameCamera(mgr);
  return CVector3f::Dot(velocity, camera.Placement().mTranslation - position) < 0.f;
}

bool CCreatureMovementGOC::IsPhysicsMoving(CStateManager& mgr, const CFSMProperties& properties) const {
  return IsPhysicsMoving(mgr);
}

bool CCreatureMovementGOC::IsPhysicsMoving(const CStateManager& mgr) const {
  return !close_enough(GetVelocityWR(mgr), CVector3f::skZeroVector, skTolerance);
}

bool CCreatureMovementGOC::IsCurrentMovementContext(CStateManager& mgr, const CFSMProperties& properties) const {
  if (const SLdrFSMEditorTriggerWithPASEnum* const data = SLdrFSMEditorTriggerWithPASEnum::GetProperties(properties)) {
    return mMovementContext == ContextOf(data->mParameter.GetValue());
  }
  return false;
}

bool CCreatureMovementGOC::IsGravityEnabled(CStateManager& mgr, const CFSMProperties& properties) const {
  return IsGravityEnabled(mgr);
}

bool CCreatureMovementGOC::IsGravityEnabled(const CStateManager& mgr) const {
  if (const CPhysicsObject* const physics = GetPhysicsComponent(mgr)->GetPhysicsObject(mgr)) {
    return !close_enough(physics->GetState().GetConstantForce(), CVector3f::skZeroVector, skTolerance);
  }
  return false;
}

bool CCreatureMovementGOC::HasRequestedMovementContext(CStateManager& mgr, const CFSMProperties& properties) const {
  return mRequestedMovementContext != -1;
}

bool CCreatureMovementGOC::IsMovementDirectionLeft(CStateManager& mgr, const CFSMProperties& properties) const {
  return mMovementDirection == 2;
}

bool CCreatureMovementGOC::IsMovementDirectionRight(CStateManager& mgr, const CFSMProperties& properties) const {
  return mMovementDirection == 3;
}

void CCreatureMovementGOC::FlipMovementDirection(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  FlipMovementDirection(mgr);
}

void CCreatureMovementGOC::FlipMovementDirection(CStateManager& mgr) {
  SetMovementDirectionOR(mgr, NActorMovement::EDirection(OppositeDirection(mMovementDirection)));
}

void CCreatureMovementGOC::Stop(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  Stop(mgr);
}

void CCreatureMovementGOC::Stop(CStateManager& mgr) {
  if (CPhysicsObject* const physics = PhysicsOf(mgr)) {
    physics->Stop();
  }
}

void CCreatureMovementGOC::EnableGravity(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  const SLdrFSMEditorFunctionWithIntegerData* const data =
      SLdrFSMEditorFunctionWithIntegerData::GetProperties(properties);
  EnableGravity(mgr, data == nullptr || data->xc_ != 0);
}

void CCreatureMovementGOC::EnableGravity(CStateManager& mgr, const bool enabled) {
  SetGravityEnabled(mgr, enabled);
  mRequestedMovementContext = -1;
  mMovementContext = enabled ? NActorMovement::kC_Unknown1 : NActorMovement::kC_Unknown2;
  NotifyMovementContextChanged(mgr);
  if (!enabled) {
    const_cast< CDynamicActorCollisionGOC* >(GetPhysicsComponent(mgr))
        ->SetMovementType(mgr, CDynamicActorCollisionGOC::kMT_Unknown1);
  }
}

void CCreatureMovementGOC::SetMovementContext(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  if (const SLdrFSMEditorFunctionWithPASEnum* const data =
          SLdrFSMEditorFunctionWithPASEnum::GetProperties(properties)) {
    SetMovementContext(mgr, ContextOf(data->mParameter.GetValue()));
  }
}

void CCreatureMovementGOC::SetMovementContext(CStateManager& mgr, const NActorMovement::EContext context) {
  mRequestedMovementContext = -1;
  mMovementContext = context;
  NotifyMovementContextChanged(mgr);
  if (context == NActorMovement::kC_Unknown0) {
    NotifyLanded(mgr);
  }
}

void CCreatureMovementGOC::RotateTowardTarget(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  RotateTargetRelative(mgr, properties, dt, kRD_Toward);
}

void CCreatureMovementGOC::RotateAwayFromTarget(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  RotateTargetRelative(mgr, properties, dt, kRD_Away);
}

void CCreatureMovementGOC::RestoreFlightForFlyers(CStateManager& mgr, const CFSMProperties& properties,
                                                  const float dt) {
  const TUniqueId id = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_PathFind));
  if (static_cast< const CPathFindGOC* >(mgr.ObjectManager().ComponentById(id))->GetSearch()->IsInAir()) {
    SetGravityEnabled(mgr, false);
    SetMovementContext(mgr, NActorMovement::kC_Unknown2);
    const_cast< CDynamicActorCollisionGOC* >(GetPhysicsComponent(mgr))
        ->SetMovementType(mgr, CDynamicActorCollisionGOC::kMT_Unknown2);
  }
}

void CCreatureMovementGOC::TransferAnimationVelocityToPhysics(CStateManager& mgr, const CFSMProperties& properties,
                                                              const float dt) {
  TransferAnimationVelocityToPhysics(mgr, dt);
}

void CCreatureMovementGOC::TransferAnimationVelocityToPhysics(CStateManager& mgr, const float dt) {
  const CVector3f move = GetAnimationControllerGOC(mgr)->GetMovementHandler().GetAdjustedTranslation();
  const CVector3f moved = EntityGOC()->Placement().mTransform.Rotate(move);
  SetVelocityWR(mgr, moved * (0.f < dt ? 1.f / dt : 1.f));
}

void CCreatureMovementGOC::ConnectMovementContextChanged(const TMovementContextChangedCallback& callback) {
  rstl::reserve_more(mMovementContextChanged, 1);
  mMovementContextChanged.push_back(callback);
}

void CCreatureMovementGOC::ConnectAnimationFacingDirectionChanged(
    const TAnimationFacingDirectionChangedCallback& callback) {
  rstl::reserve_more(mFacingDirectionChanged, 1);
  mFacingDirectionChanged.push_back(callback);
}

void CCreatureMovementGOC::ConnectConstrainMotion(const TConstrainMotionCallback& callback) {
  rstl::reserve_more(mConstrainMotion, 1);
  mConstrainMotion.push_back(callback);
}

void CCreatureMovementGOC::ConnectCustomMoveContext(const TFunctorR< const NActorMovement::EContext >& callback) {
  mCustomMoveContext = callback;
}

void CCreatureMovementGOC::SplineMovementDirectionChanged(CStateManager& mgr, const CVector3f& direction) {
  NotifyAnimationFacingDirectionChanged(mgr);
}

void CCreatureMovementGOC::NotifyAnimationFacingDirectionChanged(CStateManager& mgr) {
  const CVector3f direction = GetAnimationFacingDirectionWR(mgr);
  for (const TAnimationFacingDirectionChangedCallback& callback : mFacingDirectionChanged) {
    callback(mgr, direction);
  }
}

void CCreatureMovementGOC::NotifyMovementContextChanged(CStateManager& mgr) {
  for (const TMovementContextChangedCallback& callback : mMovementContextChanged) {
    callback(mgr, *this, mMovementContext);
  }
}

void CCreatureMovementGOC::NotifyLanded(CStateManager& mgr) {
  QueueScriptMsgs(skLanded, mgr);
}

void CCreatureMovementGOC::RotateTargetRelative(CStateManager& mgr, const CFSMProperties& properties, const float dt,
                                                const ERotateDirection direction) {
  const CCreatureTargetingGOC* const targeting =
      FindComponent< CCreatureTargetingGOC >(mgr, *EntityGOC(), kGOC_CreatureTargeting);
  if (targeting == nullptr) {
    return;
  }
  const CEntityGOC* const target = targeting->GetTargetEntityGOC(mgr);
  if (target == nullptr) {
    return;
  }
  const SLdrFSMEditorFunctionWithReal32Data* const data =
      SLdrFSMEditorFunctionWithReal32Data::GetProperties(properties);
  if (data == nullptr) {
    return;
  }
  CTransform4f xf = EntityGOC()->Placement().mTransform;
  const CVector3f facing(xf.Get(0, 2), 0.f, xf.Get(2, 2));
  const CVector3f toTarget = target->Placement().mTranslation - PlaceOf(xf);
  const CVector3f directions[] = {toTarget, -toTarget};
  const CVector3f wanted(directions[direction].GetX(), 0.f, directions[direction].GetZ());
  const float angle = CVector3f::GetAngleDiff(facing, wanted);
  if (!(__builtin_fabsf(angle) < 1e-05f)) {
    float turn = data->xc_ * dt * 0.017453292f;
    if (!(turn < angle)) {
      turn = angle;
    }
    if (CVector3f::Dot(CVector3f(xf.Get(0, 0), xf.Get(1, 0), xf.Get(2, 0)), wanted) < 0.f) {
      turn = -turn;
    }
    xf.RotateLocalY(CRelAngle::FromRadians(turn));
    Teleport(mgr, xf, CPhysicsObject::kRP_Yes);
  }
}

void CCreatureMovementGOC::SetMovementDirectionOR(CStateManager& mgr, const NActorMovement::EDirection direction) {
  if (mMovementDirection != int(direction)) {
    mMovementDirection = int(direction);
    NotifyAnimationFacingDirectionChanged(mgr);
  }
}

CVector3f CCreatureMovementGOC::GetMovementDirectionVectorWR(const CStateManager& mgr) const {
  return mSteeringDirection.valid() ? *mSteeringDirection
                                    : GetDirectionVectorWR(mgr, NActorMovement::EDirection(mMovementDirection));
}

CVector3f CCreatureMovementGOC::GetDirectionVectorWR(const CStateManager& mgr,
                                                     const NActorMovement::EDirection direction) const {
  if (const CPhysicsObject* const physics = GetPhysicsComponent(mgr)->GetPhysicsObject(mgr)) {
    switch (int(direction)) {
    case 0:
      return physics->GetTransform().GetColumn(2);
    case 1:
      return -physics->GetTransform().GetColumn(2);
    case 2:
      return physics->GetTransform().GetColumn(0);
    case 3:
      return -physics->GetTransform().GetColumn(0);
    case 4:
      return physics->GetTransform().GetColumn(1);
    case 5:
      return -physics->GetTransform().GetColumn(1);
    }
  }
  return CVector3f::skForwardVector;
}

const CDynamicActorCollisionGOC* CCreatureMovementGOC::GetPhysicsComponent(const CStateManager& mgr) const {
  return CDynamicActorCollisionGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPhysicsId));
}

CVector3f CCreatureMovementGOC::GetHorizontalDirectionVectorWR(const CStateManager& mgr,
                                                               const NActorMovement::EDirection direction) const {
  const CVector3f wanted = mSteeringDirection.valid() ? *mSteeringDirection : GetDirectionVectorWR(mgr, direction);
  return CVector3f(wanted.GetX(), 0.f, wanted.GetZ()).AsNormalizedOrZero();
}

void CCreatureMovementGOC::MoveInCurrentDirection(CStateManager& mgr, const float speed, const float dt) {
  ConstrainedMoveWR(mgr, GetMovementDirectionVectorWR(mgr) * (speed * dt));
}

void CCreatureMovementGOC::MoveWR(CStateManager& mgr, const CVector3f& direction, const float speed, const float dt) {
  ConstrainedMoveWR(mgr, direction * (speed * dt));
}

void CCreatureMovementGOC::MoveWR(CStateManager& mgr, const CVector3f& move) {
  ConstrainedMoveWR(mgr, move);
}

void CCreatureMovementGOC::MoveHorizontallyInCurrentDirection(CStateManager& mgr, const float speed, const float dt) {
  ConstrainedMoveWR(mgr,
                    GetHorizontalDirectionVectorWR(mgr, NActorMovement::EDirection(mMovementDirection)) * (speed * dt));
}

void CCreatureMovementGOC::MoveToWR(CStateManager& mgr, const CVector3f& position) {
  if (const CPhysicsObject* const physics = GetPhysicsComponent(mgr)->GetPhysicsObject(mgr)) {
    ConstrainedMoveWR(mgr, position - physics->GetState().GetTranslation());
  }
}

void CCreatureMovementGOC::ConstrainedMoveWR(CStateManager& mgr, const CVector3f& move) {
  CVector3f constrained = move;
  for (const TConstrainMotionCallback& callback : mConstrainMotion) {
    callback(mgr, constrained);
  }
  if (const CPhysicsObject* const physics = GetPhysicsComponent(mgr)->GetPhysicsObject(mgr)) {
    const CVector3f to = physics->GetState().GetTranslation() + constrained;
    const_cast< CDynamicActorCollisionGOC* >(GetPhysicsComponent(mgr))->MoveInOneFrameWR(mgr, to);
  }
}

float CCreatureMovementGOC::GetGravity(CStateManager& mgr) const {
  if (const CPhysicsObject* const physics = GetPhysicsComponent(mgr)->GetPhysicsObject(mgr)) {
    const float mass = GetPhysicsComponent(mgr)->GetMass();
    if (0.f < mass) {
      return physics->GetState().GetConstantForce().Magnitude() / mass;
    }
  }
  return 0.f;
}

void CCreatureMovementGOC::SetGravity(CStateManager& mgr, const float gravity) {
  if (CPhysicsObject* const physics = PhysicsOf(mgr)) {
    physics->State().SetConstantForce(CVector3f::skDownVector * GetPhysicsComponent(mgr)->GetMass() * gravity);
  }
}

void CCreatureMovementGOC::ResetGravityAndMovementMode(CStateManager& mgr) {
  CDynamicActorCollisionGOC* const physics = const_cast< CDynamicActorCollisionGOC* >(GetPhysicsComponent(mgr));
  physics->ResetGravity(mgr);
  physics->ResetMovementType(mgr);
}

NActorMovement::EContext CCreatureMovementGOC::DetectMovementContext() const {
  return mCustomMoveContext ? mCustomMoveContext() : mMovementContext;
}

void CCreatureMovementGOC::SetVelocityWR(CStateManager& mgr, const CVector3f& velocity) {
  if (CPhysicsObject* const physics = PhysicsOf(mgr)) {
    physics->State().SetVelocity(velocity);
  }
}

CVector3f CCreatureMovementGOC::GetVelocityWR(const CStateManager& mgr) const {
  const CPhysicsObject* const physics = GetPhysicsComponent(mgr)->GetPhysicsObject(mgr);
  return physics != nullptr ? physics->GetState().GetVelocity() : CVector3f::skZeroVector;
}

CVector3f CCreatureMovementGOC::GetVelocityOR(const CStateManager& mgr) const {
  const CPhysicsObject* const physics = GetPhysicsComponent(mgr)->GetPhysicsObject(mgr);
  if (physics == nullptr) {
    return CVector3f(0.f, 0.f, 0.f);
  }
  const CEntityGOC& entity = *GetPhysicsComponent(mgr)->EntityGOC();
  return entity.Placement().mTransform.TransposeRotate(
      physics->GetState().GetVelocity() + entity.Placement().mTranslation - PlaceOf(entity.Placement().mTransform));
}

CVector3f CCreatureMovementGOC::FindGroundPosition(CStateManager& mgr, const CVector3f& position) {
  if (const CPhysicsObject* const physics = GetPhysicsComponent(mgr)->GetPhysicsObject(mgr)) {
    const CAABox bounds = physics->GetState().GetCollisionObject()->GetAABox();
    const float height = bounds.GetMaxPoint().GetY() - bounds.GetMinPoint().GetY();
    const CFixedLengthRay ray(position + CVector3f::skUpVector * height, static_cast< const CUnitVector3f& >(CVector3f::skDownVector),
                              height + height);
    const CIncludeCollisionFilter filter(CCollisionFilterList(0x2000));
    NPhysicsCollision::SRayResult result;
    if (NPhysicsCollision::RayIntersection(*mgr.PhysicsWorld(), ray, filter, result) != NCollisionRayCast::kRR_Miss) {
      return ray.GetStart() + ray.GetDirection() * result.mDistance;
    }
  }
  return position;
}

const CAnimationControllerGOC* CCreatureMovementGOC::GetAnimationControllerGOC(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

CVector3f CCreatureMovementGOC::GetAnimationFacingDirectionWR(const CStateManager& mgr) const {
  const CPhysicsObject* const physics = GetPhysicsComponent(mgr)->GetPhysicsObject(mgr);
  return physics != nullptr ? physics->GetTransform().GetColumn(2) : CVector3f::skForwardVector;
}

void CCreatureMovementGOC::CreateTerrainAlignment() {
  mTerrainAlignment.reset(NEW CTerrainAlignment(mGroundFilter));
  const SLdrTerrainAlignmentData& data = Properties< SLdrCreatureMovement >().mTerrainAlignmentData;
  mTerrainAlignment->SetAlignmentMode(CTerrainAlignment::kAM_Unknown1);
  mTerrainAlignment->SetF4(data.x14_);
  mTerrainAlignment->SetE8(data.x4_);
  mTerrainAlignment->SetEC(data.x0_);
}

void CCreatureMovementGOC::FindPlatformToRide(CStateManager& mgr) {
  if (const CPhysicsObject* const physics = GetPhysicsComponent(mgr)->GetPhysicsObject(mgr)) {
    if (mTerrainAlignment
            ->SearchForTerrainAtPosition(mgr, *GetPhysicsComponent(mgr), physics->GetState().GetTranslation(),
                                         rstl::optional_object< CVector3f >(), rstl::optional_object< CVector3f >())
            .valid()) {
      const CStateManagerObject& objects = mgr.GetObjectManager();
      const CGameObjectComponent* const terrain = objects.GetComponentById(mTerrainAlignment->GetTerrainComponentId());
      if (terrain != nullptr && terrain->EntityGOC() != nullptr) {
        const CGameObjectComponent* const component = objects.GetComponentById(
            terrain->EntityGOC()->GetFirstComponentByInterfaceType(objects, skPhysicsInterface));
        if (component != nullptr && component->GetInterfaceType() == skPhysicsInterface) {
          if (const CPhysicsObject* const platform =
                  static_cast< const IPhysicsGOC* >(component)->GetPhysicsObject(mgr)) {
            mPlatformId = platform->GetId();
            mRidesPlatform = true;
          }
        }
      }
    }
  }
}

void CCreatureMovementGOC::OnGrappleStateChanged(CStateManager& mgr, const NCreature::EGrappledState state) {
  switch (int(state)) {
  case 0:
  case 1:
  case 3:
    xc0_ = 0;
    break;
  case 2:
    xc0_ = Properties< SLdrCreatureMovement >().mAlignmentMode;
    break;
  }
}

void CCreatureMovementGOC::OnGrappleReleased(CStateManager& mgr, const TUniqueId& id) {
  xc0_ = Properties< SLdrCreatureMovement >().mAlignmentMode;
}

const CPathFindGOC* CCreatureMovementGOC::GetPathFindGOC(const CStateManager& mgr) const {
  return CPathFindGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPathFindId));
}

void CCreatureMovementGOC::HandleLanding(CStateManager& mgr, const CAnimUserNotify& notify) {
  SetGravityEnabled(mgr, true);
  const_cast< CDynamicActorCollisionGOC* >(GetPhysicsComponent(mgr))
      ->SetMovementType(mgr, CDynamicActorCollisionGOC::kMT_Unknown0);
  if (Properties< SLdrCreatureMovement >().x2e_) {
    if (const CPathFindGOC* const pathFind = GetPathFindGOC(mgr)) {
      pathFind->GetSearch()->SetInAir(false);
    }
  }
}

void CCreatureMovementGOC::HandleTakeoff(CStateManager& mgr, const CAnimUserNotify& notify) {
  bool inAir = false;
  if (const CPathFindGOC* const pathFind = GetPathFindGOC(mgr)) {
    if (Properties< SLdrCreatureMovement >().x2e_) {
      pathFind->GetSearch()->SetInAir(true);
    }
    inAir = pathFind->GetSearch()->IsInAir();
  }
  if (mMovementContext == NActorMovement::kC_Unknown2 || (inAir && mMovementContext == NActorMovement::kC_Unknown0)) {
    SetGravityEnabled(mgr, false);
    const_cast< CDynamicActorCollisionGOC* >(GetPhysicsComponent(mgr))
        ->SetMovementType(mgr, CDynamicActorCollisionGOC::kMT_Unknown2);
  }
}

void CCreatureMovementGOC::HandleFlipMovementDirection(CStateManager& mgr, const CAnimUserNotify& notify) {
  FlipMovementDirection(mgr);
}

void CCreatureMovementGOC::HandleStop(CStateManager& mgr, const CAnimUserNotify& notify) {
  Stop(mgr);
}

void CCreatureMovementGOC::HandleGravity(CStateManager& mgr, const CAnimUserNotify& notify) {
  if (notify.GetType() == 0x4e55) {
    const bool enable = notify.GetValue() == 2;
    SetGravityEnabled(mgr, enable);
    if (enable) {
      return;
    }
  } else if (notify.GetType() == 0x4e79 && notify.GetValue() != 2) {
    SetGravityEnabled(mgr, true);
    return;
  } else {
    SetGravityEnabled(mgr, false);
  }
  const_cast< CDynamicActorCollisionGOC* >(GetPhysicsComponent(mgr))
      ->SetMovementType(mgr, CDynamicActorCollisionGOC::kMT_Unknown1);
}

void CCreatureMovementGOC::HandleRidePlatform(CStateManager& mgr, const CAnimUserNotify& notify) {
  mShouldRidePlatform = notify.GetValue() == 1;
}

void CCreatureMovementGOC::HandleSetMovementContextToRequested(CStateManager& mgr, const CAnimUserNotify& notify) {
  if (mRequestedMovementContext != -1) {
    SetMovementContext(mgr, NActorMovement::EContext(mRequestedMovementContext));
  }
}

COMPONENT_CONSTRUCT(CCreatureMovementGOC)
COMPONENT_SIZE(CCreatureMovementGOC)
