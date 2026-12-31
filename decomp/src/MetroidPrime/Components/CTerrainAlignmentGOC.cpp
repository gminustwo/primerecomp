#include "MetroidPrime/Components/CTerrainAlignmentGOC.hpp"

#include "Collision/CAndCollisionFilter.hpp"
#include "Collision/COrientationCollisionFilter.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Math/CCoords.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEulerAngles.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithReal32Data.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/NCollisionFilterUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTerrainAlignment.hpp"
#include "rstl/ncrc_ptr.hpp"

static inline const SLdrTerrainAlignment& PropertiesOf(const CTerrainAlignmentGOC& component) {
  return static_cast< const SLdrTerrainAlignment& >(component.GetProperties());
}

static inline rstl::rc_ptr< ICollisionFilter > FilterOf(const SLdrTerrainAlignment& properties) {
  const ELdrTerrainAlignmentSurfaceType surface = properties.mTerrainAlignmentSurfaceType;
  const rstl::rc_ptr< ICollisionFilter > filter =
      NCollisionFilterUtils::build_collision_filter(properties.x8_, properties.x1e_);
  if (int(surface) == 1) {
    return filter;
  }
  // Floors alone.
  const rstl::rc_ptr< ICollisionFilter > orientation = rstl::make_rc_ptr< COrientationCollisionFilter >(1);
  return rstl::make_rc_ptr< CAndCollisionFilter >(orientation, filter);
}

COMPONENT_CASTS_SOURCE(CTerrainAlignmentGOC, 0x2d0f036c)

COMPONENT_TYPE_SOURCE(CTerrainAlignmentGOC, 0x2d0f036c)

COMPONENT_INTERFACE_SOURCE(CTerrainAlignmentGOC, 0x2d0f036c)

CTerrainAlignmentGOC::CTerrainAlignmentGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mPhysicsId(kInvalidUniqueId)
, mAnimationControllerId(kInvalidUniqueId)
, mFilter(FilterOf(PropertiesOf(*this)))
, mRotation(CQuaternion::sNoRotation)
, x88_(PropertiesOf(*this).x54_) {}

CTerrainAlignmentGOC::~CTerrainAlignmentGOC() {}

bool CTerrainAlignmentGOC::CacheRequiredComponents() {
  const CEntityGOC& entity = *GetEntityGOC();
  mPhysicsId = entity.GetFirstComponentByComponentType(EGOComponentType(0x21c57d2b));
  const bool physics = mPhysicsId != kInvalidUniqueId;
  mAnimationControllerId = entity.GetFirstComponentByComponentType(EGOComponentType(0xbca078f7));
  return physics && mAnimationControllerId != kInvalidUniqueId;
}

inline void CTerrainAlignmentGOC::MakeOrDropAlignment(bool active) {
  if (!active) {
    mAlignment.reset();
  } else if (mAlignment.get() == nullptr) {
    CreateTerrainAlignment();
  }
}

void CTerrainAlignmentGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (!CacheRequiredComponents()) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  MakeOrDropAlignment(PropertiesOf(*this).x54_);
  ConnectEntityFunctors(mgr);
}

inline void CTerrainAlignmentGOC::ConnectPostUpdate(CStateManager& mgr) {
  mPostUpdateSlot = GetPhysicsComponent(mgr)->AddPostUpdateCallback(
      TFunctorR< void, CStateManager&, CDynamicActorCollisionGOC&, const float >(
          this, &CTerrainAlignmentGOC::PostPhysicsUpdate));
}

void CTerrainAlignmentGOC::ConnectEntityFunctors(CStateManager& mgr) {
  const CEntityGOC& entity = *GetEntityGOC();
  ConnectPostUpdate(mgr);
  GetAnimationControllerGOC(mgr)->ConnectUpdateProceduralAnimation(
      {this, &CTerrainAlignmentGOC::UpdateProceduralAnimation},
      CAnimationControllerGOC::EUpdateProceduralAnimationPriority(1));
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, entity, 0x8f6c4769)) {
    controller->ConnectConnectFSM({this, &CTerrainAlignmentGOC::ConnectFSM}, CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, entity, 0x7db10f4c)) {
    reset->ConnectReset({this, &CTerrainAlignmentGOC::Reset});
  }
  if (CCreatureMovementGOC* const movement = FindComponent< CCreatureMovementGOC >(mgr, entity, 0xa60a6693)) {
    movement->ConnectMovementContextChanged({this, &CTerrainAlignmentGOC::MovementContextChanged});
  }
}

void CTerrainAlignmentGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  Update(mgr, 0.f);
}

void CTerrainAlignmentGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CTerrainAlignmentGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

void CTerrainAlignmentGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsActive()) {
    MakeOrDropAlignment(true);
    ConnectPostUpdate(mgr);
  } else {
    MakeOrDropAlignment(false);
    mPostUpdateSlot.reset();
  }
}

void CTerrainAlignmentGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) { mPostUpdateSlot.reset(); }

void CTerrainAlignmentGOC::SetIsTerrainAlignmentActive(bool active) { MakeOrDropAlignment(active); }

void CTerrainAlignmentGOC::PostPhysicsUpdate(CStateManager& mgr, CDynamicActorCollisionGOC& collision,
                                             const float dt) {
  if (IsActive()) {
    Update(mgr, dt);
  }
}

void CTerrainAlignmentGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mAlignment.reset();
  MakeOrDropAlignment(PropertiesOf(*this).x54_);
  x88_ = PropertiesOf(*this).x54_;
  GetAnimationControllerGOC(mgr)->AnimationController().GetChar().ResetCharToLocal();
  mRotation = CQuaternion::sNoRotation;
  x78_.clear();
  Update(mgr, 0.f);
}

void CTerrainAlignmentGOC::Update(CStateManager& mgr, float dt) {
  if (!x88_ || mAlignment.get() == nullptr) {
    return;
  }
  const CPhysicsObject* const object = GetPhysicsComponent(mgr)->GetPhysicsObject(mgr);
  if (object == nullptr) {
    return;
  }
  mAlignment->UpdateWithVelocityPrediction(mgr, *GetPhysicsComponent(mgr), object->GetState().GetTranslation(), dt,
                                           x78_);
  const SLdrTerrainAlignment& properties = PropertiesOf(*this);
  if (properties.x58_ && int(properties.mTerrainAlignmentRotationTarget) == 1) {
    const CQuaternion turn = mAlignment->GetDeltaRotationToPlane(GetTerrainAlignedTransform(mgr), dt);
    SetCharacterTerrainAlignmentRotation(mgr, CQuaternion::Multiply(mRotation, turn).BuildNormalized());
  }
}

CDynamicActorCollisionGOC* CTerrainAlignmentGOC::GetPhysicsComponent(const CStateManager& mgr) const {
  return CDynamicActorCollisionGOC::CastToPtr(mgr.GetObjectManager().GetComponentById(mPhysicsId));
}

CAnimationControllerGOC* CTerrainAlignmentGOC::GetAnimationControllerGOC(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

CTransform4f CTerrainAlignmentGOC::GetTerrainAlignedTransform(const CStateManager& mgr) const {
  if (const CPhysicsObject* const object = GetPhysicsComponent(mgr)->GetPhysicsObject(mgr)) {
    switch (int(PropertiesOf(*this).mTerrainAlignmentRotationTarget)) {
    case 0:
      return object->GetState().GetRotation().BuildTransform4f();
    case 1:
      return object->GetState().GetRotation().BuildTransform4f() * mRotation.BuildTransform4f();
    }
  }
  return CTransform4f::skIdentity;
}

void CTerrainAlignmentGOC::SetCharacterTerrainAlignmentRotation(CStateManager& mgr, const CQuaternion rotation) {
  CEulerAngles angles = CEulerAngles::FromQuaternion(rotation, CEulerAngles::kN_No);
  angles.SetYaw(CRelAngle::FromRadians(0.f));
  mRotation = CEulerAngles::ToQuaternion(angles);
  if (const CPhysicsObject* const object = GetPhysicsComponent(mgr)->GetPhysicsObject(mgr)) {
    CTransform4f xf = mRotation.BuildTransform4f();
    xf.AddTranslation(object->GetTransform().GetColumn(1) * mAlignment->GetFC());
    GetAnimationControllerGOC(mgr)->AnimationController().GetChar().SetCharToLocal(CCoords::Convert(xf));
  }
}

void CTerrainAlignmentGOC::CreateTerrainAlignment() {
  mAlignment.reset(NEW CTerrainAlignment(mFilter));
  SetAlignmentMode(CTerrainAlignment::kAM_Unknown1);
  mAlignment->SetEC(AsReal(PropertiesOf(*this).x38_));
  mAlignment->SetE8(PropertiesOf(*this).x34_);
  mAlignment->SetF4(PropertiesOf(*this).x55_);
  mAlignment->Set110(PropertiesOf(*this).x56_);
  mAlignment->Set111(PropertiesOf(*this).x57_);
  // The character turns, not the object.
  mAlignment->Set10F(!PropertiesOf(*this).x58_ || int(PropertiesOf(*this).mTerrainAlignmentRotationTarget) == 1);
}

inline void CTerrainAlignmentGOC::SetSpeeds(CTerrainAlignment::EAlignmentMode mode) {
  if (mode == CTerrainAlignment::kAM_Unknown1) {
    mAlignment->SetF8(PropertiesOf(*this).x44_);
    mAlignment->SetE4(PropertiesOf(*this).x48_);
  } else {
    mAlignment->SetF8(PropertiesOf(*this).x4c_);
    mAlignment->SetE4(PropertiesOf(*this).x50_);
  }
}

void CTerrainAlignmentGOC::SetAlignmentMode(CTerrainAlignment::EAlignmentMode mode) {
  if (mAlignment.get() != nullptr) {
    mAlignment->SetAlignmentMode(mode);
    SetSpeeds(mode);
  }
}

bool CTerrainAlignmentGOC::LastTouchedGroundMaterialHasBehavior(NCollisionMaterial::ECollisionBehavior behavior) const {
  return mAlignment.get() != nullptr && (mAlignment->GetMaterial().GetBehaviors() & behavior) != 0;
}

void CTerrainAlignmentGOC::ResetSearchUpOffset() {
  if (mAlignment.get() != nullptr) {
    mAlignment->SetEC(AsReal(PropertiesOf(*this).x38_));
  }
}

void CTerrainAlignmentGOC::ResetGroundRotationSpeed() {
  if (mAlignment.get() != nullptr) {
    mAlignment->SetE4(PropertiesOf(*this).x48_);
  }
}

void CTerrainAlignmentGOC::SnapToPlane(CStateManager& mgr) {
  if (mAlignment.get() == nullptr) {
    return;
  }
  switch (int(PropertiesOf(*this).mTerrainAlignmentRotationTarget)) {
  case 0: {
    const rstl::optional_object< CPlane > plane = mAlignment->GetPlane();
    if (plane.valid()) {
      CTerrainAlignment::SnapActorToPlane(mgr, *GetPhysicsComponent(mgr), plane->GetNormal());
    }
    break;
  }
  case 1:
    SetCharacterTerrainAlignmentRotation(
        mgr, mAlignment->GetSnapRotationToPlane(GetTerrainAlignedTransform(mgr)).BuildNormalized());
    break;
  }
}

const CProceduralAnimationInfo CTerrainAlignmentGOC::UpdateProceduralAnimation(CStateManager& mgr, const float dt) {
  // It puts the character there itself.
  if (IsActive() && PropertiesOf(*this).x58_ && int(PropertiesOf(*this).mTerrainAlignmentRotationTarget) == 1) {
    return CProceduralAnimationInfo(CVector3f::skZeroVector, CProceduralAnimationInfo::kM_Clear, 0.f, 0.f);
  }
  return CProceduralAnimationInfo();
}

void CTerrainAlignmentGOC::MovementContextChanged(CStateManager& mgr, CCreatureMovementGOC& movement,
                                                  NActorMovement::EContext context) {
  CTerrainAlignment::EAlignmentMode mode = CTerrainAlignment::kAM_Unknown1;
  switch (context) {
  case NActorMovement::kC_Unknown1:
    if (movement.IsGravityEnabled(mgr)) {
      mode = CTerrainAlignment::kAM_Unknown2;
    }
    break;
  case NActorMovement::kC_Unknown5:
    if (mAlignment.get() != nullptr && mAlignment->GetAlignmentMode() == CTerrainAlignment::kAM_Unknown3) {
      return;
    }
    break;
  default:
    break;
  }
  SetAlignmentMode(mode);
}

void CTerrainAlignmentGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("TerrainEnableNeighborInfluences"),
       SFSMFunctionConnection::TCallback(this, &CTerrainAlignmentGOC::TerrainEnableNeighborInfluences)},
      {FSM_NAME("TerrainDisableNeighborInfluences"),
       SFSMFunctionConnection::TCallback(this, &CTerrainAlignmentGOC::TerrainDisableNeighborInfluences)},
      {FSM_NAME("TerrainSetSearchOffsetUp"),
       SFSMFunctionConnection::TCallback(this, &CTerrainAlignmentGOC::TerrainSetSearchOffsetUp)},
      {FSM_NAME("TerrainResetSearchOffsetUp"),
       SFSMFunctionConnection::TCallback(this, &CTerrainAlignmentGOC::TerrainResetSearchOffsetUp)},
      {FSM_NAME("TerrainSetGroundRotationSpeed"),
       SFSMFunctionConnection::TCallback(this, &CTerrainAlignmentGOC::TerrainSetGroundRotationSpeed)},
      {FSM_NAME("TerrainResetGroundRotationSpeed"),
       SFSMFunctionConnection::TCallback(this, &CTerrainAlignmentGOC::TerrainResetGroundRotationSpeed)},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
}

void CTerrainAlignmentGOC::TerrainEnableNeighborInfluences(CStateManager& mgr, const CFSMProperties& properties,
                                                           const float dt) {
  if (mAlignment.get() != nullptr) {
    mAlignment->SetF4(1);
  }
}

void CTerrainAlignmentGOC::TerrainDisableNeighborInfluences(CStateManager& mgr, const CFSMProperties& properties,
                                                            const float dt) {
  if (mAlignment.get() != nullptr) {
    mAlignment->SetF4(0);
  }
}

void CTerrainAlignmentGOC::TerrainSetSearchOffsetUp(CStateManager& mgr, const CFSMProperties& properties,
                                                    const float dt) {
  const SLdrFSMEditorFunctionWithReal32Data* const data = SLdrFSMEditorFunctionWithReal32Data::GetProperties(properties);
  if (data != nullptr && mAlignment.get() != nullptr) {
    mAlignment->SetEC(data->xc_);
  }
}

void CTerrainAlignmentGOC::TerrainResetSearchOffsetUp(CStateManager& mgr, const CFSMProperties& properties,
                                                      const float dt) {
  ResetSearchUpOffset();
}

void CTerrainAlignmentGOC::TerrainSetGroundRotationSpeed(CStateManager& mgr, const CFSMProperties& properties,
                                                         const float dt) {
  const SLdrFSMEditorFunctionWithReal32Data* const data = SLdrFSMEditorFunctionWithReal32Data::GetProperties(properties);
  if (data != nullptr && mAlignment.get() != nullptr) {
    mAlignment->SetE4(data->xc_);
  }
}

void CTerrainAlignmentGOC::TerrainResetGroundRotationSpeed(CStateManager& mgr, const CFSMProperties& properties,
                                                           const float dt) {
  ResetGroundRotationSpeed();
}

COMPONENT_CONSTRUCT(CTerrainAlignmentGOC)
COMPONENT_SIZE(CTerrainAlignmentGOC)
