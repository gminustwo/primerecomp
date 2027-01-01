#include "MetroidPrime/Typedefs/RenderMethod/CRenderAnimatedModel.hpp"

#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/CCoordsNoScale.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/IPhysicsGOC.hpp"
#include "MetroidPrime/NGameMaterialDataOverride.hpp"

static const rstl::string sNoName;

CRenderAnimatedModel::CRenderAnimatedModel(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: CRenderMethodAnim(properties), x224_(0), x228_(0), x22c_(-1.f), x230_(0) {
  mUseMovement = GetData().xcc_;
  mParticleEvents = GetData().xd3_;
  mAudioEvents = GetData().xd2_;
  mRestartAnimUv = GetData().mRenderAnimatedModelFlags.x0_;
}

CRenderAnimatedModel::~CRenderAnimatedModel() {}

TYPEDEF_CLASS_SOURCE(RenderAnimatedModel, 0xada6b7db)
TYPEDEF_CLASS_BUILDS(RenderAnimatedModel, RenderMethod)

void CRenderAnimatedModel::Create(CStateManager& mgr, CGameObjectComponent& component,
                                  const SLdrModelLightingData& lighting, const rstl::ncrc_ptr< CSceneProxy >& scene) {
  CRenderMethodBase::Create(mgr, component, lighting, scene);
  if (mCharacter) {
    CRenderMethodAnim::Shutdown(mgr, component);
  }
  mCharacter = rstl::ncrc_ptr< CChar >();
  mgr.ObjectManager().DeleteComponentRequest(component.GetUniqueId());
}

void CRenderAnimatedModel::UpdateRenderState(const CStateManager& mgr) {}

float CRenderAnimatedModel::GetScriptDataDepthBias() const {
  return __builtin_bit_cast(float, GetData().mDepthBiasOverride.x0_);
}

const TSLdrVector< SLdrMaterialDataOverride >& CRenderAnimatedModel::GetMaterialDataOverride() const {
  return GetData().x30_;
}

CRenderAnimatedModel* CRenderAnimatedModel::AsRenderAnimatedModel() { return this; }

const CRenderAnimatedModel* CRenderAnimatedModel::GetAsRenderAnimatedModel() const { return this; }

void CRenderAnimatedModel::AnimationThink(CStateManager& mgr, float dt) {}

void CRenderAnimatedModel::InitializeAnimationStates() {
  CChar* character = mCharacter.get();
  if (character == nullptr) {
    return;
  }
  mStates.clear();
  for (int i = 0; i < GetData().x70_.size(); ++i) {
    const int state = character->GetStateId(GetData().x70_[i].x0_);
    mStates.push_back(state);
    if (state != -1) {
      character->Pose()->SetStateBit(state, GetData().x70_[i].x18_);
    }
  }
}

float CRenderAnimatedModel::GetScriptedPlaybackRate() const { return GetData().xc4_; }

const rstl::string& CRenderAnimatedModel::GetScriptedParamDatabaseName(int database) const {
  return database < GetData().x98_.size() ? GetData().x98_[database] : sNoName;
}

bool CRenderAnimatedModel::SelectModel(const CRenderAnimatedModelSelectOptions& options) {
  ClearAnimUvCommands();
  return false;
}

void CRenderAnimatedModel::MakeRenderMaterialOverrideData(SRenderMaterialOverrideData& data) const {
  NGameMaterialDataOverride::make_render_material_override_data(*mComponent, &data, GetData().x30_);
}

// Moves the object as its animation wants it: through its physics, or directly when it has none.
void CRenderAnimatedModel::AnimMovement(CStateManager& mgr) {
  const CCoordsNoScale* movement = static_cast< const CChar* >(mCharacter.get())->GetAdvanceMovement();
  if (movement == nullptr) {
    return;
  }
  CEntityGOC* entity = mComponent->EntityGOC();
  CPhysicsObject* physics = nullptr;
  if (CGameObjectComponent* component = mgr.ObjectManager().ComponentById(mPhysics)) {
    if (component->IsReallyActive()) {
      physics = static_cast< IPhysicsGOC* >(component)->PhysicsObject(mgr);
    }
  }
  if (GetData().xcd_) {
    const CQuaternion& rotation = movement->GetRotation();
    if (physics != nullptr) {
      const CAxisAngle turn = CAxisAngle::FromQuaternion(rotation);
      const float perSecond = 1.f / mgr.PhysicsWorld()->GetScaledTimeStep();
      const CVector3f impulse(turn.GetX() * perSecond, turn.GetY() * perSecond, turn.GetZ() * perSecond);
      physics->State().AddMomentumlessAngularImpulse(CAxisAngle(physics->GetState().GetRotation().Transform(impulse)));
    } else if (!(rotation == CQuaternion::sNoRotation)) {
      const CQuaternion turned =
          CQuaternion::Multiply(CQuaternion::FromMatrix(entity->Placement().mTransform), rotation).BuildNormalized();
      entity->SetTransform(CTransform4f(turned.BuildTransform(), entity->Placement().mTranslation));
    }
  }
  if (!mUseMovement) {
    return;
  }
  CVector3f delta;
  if (GetData().xce_) {
    const CVector3f& scale = entity->Placement().mScale;
    const CVector3f& moved = movement->GetTranslation();
    const CVector3f local(scale.GetX() * moved.GetX(), scale.GetY() * moved.GetY(), scale.GetZ() * moved.GetZ());
    delta = entity->Placement().mTransform.Rotate(local);
    if (physics == nullptr) {
      if (!close_enough(delta, CVector3f::skZeroVector, 0.0001f)) {
        entity->SetTranslation(entity->Placement().mTranslation + delta);
      }
      return;
    }
  } else {
    delta = entity->Placement().mTransform.Rotate(movement->GetTranslation());
    if (physics == nullptr) {
      entity->SetTranslation(delta + entity->Placement().mTranslation);
      return;
    }
  }
  const CVector3f momentum = delta * physics->GetState().GetMass();
  const float perSecond = 1.f / mgr.PhysicsWorld()->GetScaledTimeStep();
  physics->State().AddMomentumlessImpulse(
      CVector3f(momentum.GetX() * perSecond, momentum.GetY() * perSecond, momentum.GetZ() * perSecond));
}

CRenderAnimatedModelSelectOptions::CRenderAnimatedModelSelectOptions(const rstl::string& name)
: mName(name), x18_(0), x20_{} {}
