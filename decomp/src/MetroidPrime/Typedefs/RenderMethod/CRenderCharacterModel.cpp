#include "MetroidPrime/Typedefs/RenderMethod/CRenderCharacterModel.hpp"

#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "Kyoto/Animation/CCharConstruct.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/CCharRender.hpp"
#include "Kyoto/Animation/CCharRenderProxyBuilder.hpp"
#include "Kyoto/Animation/CCharValues.hpp"
#include "Kyoto/Animation/CCoordsNoScale.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/Graphics/NRenderSceneNodeProxyUtil.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/IPhysicsGOC.hpp"
#include "MetroidPrime/NLightLoaders.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMaterialDataOverride.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/NRenderMethodAnimUtils.hpp"

static const rstl::string sNoName;
extern const TSLdrVector< SLdrMaterialDataOverride > sNullOverride;
const TSLdrVector< SLdrMaterialDataOverride > sNullOverride;

CRenderCharacterModel::CRenderCharacterModel(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: CRenderMethodAnim(properties), mMoves(false) {
  mRestartAnimUv = GetData().mRenderAnimatedModelFlags.x0_;
}

CRenderCharacterModel::~CRenderCharacterModel() {}

TYPEDEF_CLASS_SOURCE(RenderCharacterModel, 0xf8771358)
TYPEDEF_CLASS_BUILDS(RenderCharacterModel, RenderMethod)

void CRenderCharacterModel::Create(CStateManager& mgr, CGameObjectComponent& component,
                                   const SLdrModelLightingData& lighting, const rstl::ncrc_ptr< CSceneProxy >& scene) {
  CRenderMethodBase::Create(mgr, component, lighting, scene);
  ClearAnimUvCommands();
  if (GetData().x8_ == CObjectId::Invalid()) {
    mCharacter = rstl::ncrc_ptr< CChar >();
    mgr.ObjectManager().DeleteComponentRequest(component.GetUniqueId());
    return;
  }
  CEntityGOC* entity = component.EntityGOC();
  const TLockedToken< CCharInfo > info(
      gpResourceStore->GetObj(CObjectTag('CHPR', GetData().x8_, entity->GetAreaAssetId(), nullptr)));
  CCharConstruct construct(info, component.GetEntityUniqueId().GetRaw());
  const int subChar = info->GetSubCharIdxById(GetData().x18_);
  construct.mSubChar = subChar < 0 ? 0 : subChar;
  construct.mStateManagerType = mgr.GetType();
  construct.mObjectInfo = entity->CreateGameObjectPtr();
  construct.mStoreId = gpResourceStore->GetStoreId();
  construct.mScene = mScene;
  construct.mActive = mActive && component.IsReallyActive();
  const CModelLightingData lights = NLightLoaders::build_model_lighting_data(lighting);
  const NModelSceneNode::TFlags flags = NRenderMethodAnimUtils::build_create_data_flags(
      GetData().mRenderAnimatedModelFlags, GetData().mRenderAnimatedModelSort, false);
  construct.mBuilder = rstl::make_ncrc_ptr< CCharRenderProxyBuilder >(
      lights, NBakedLighting::GetBakedLightingAtlasInfo(component), flags, "");
  mCharacter = construct.NewRC(rstl::optional_object< CObjectId >());
  mMoves = mCharacter->GetInfo()->HasMovement() ? GetData().x81_ : false;
  if (info->HasAnimations() && !GetData().x28_.empty()) {
    const rstl::optional_object< int > anim =
        mCharacter->GetInfo()->GetAnimIdByNameHash(CStringHashedCase(GetData().x28_).GetHash());
    if (anim.valid()) {
      mCharacter->PlayAnimation(CAnimPlaybackParms(uint(*anim), GetData().x80_));
    }
  }
  if (mCharacter->HasNotifyEvents()) {
    mCharacter->ConnectEventSignal(&CRenderMethodAnim::OnUserEvent, this);
    if (SSharedNotifyData* shared = mCharacter->UseSharedNotifyData()) {
      shared->mStateManager = &mgr;
    }
  }
  if (mCharacter->HasScriptEvents()) {
    mCharacter->ConnectScriptSignal(&CRenderMethodAnim::OnScriptEvent, this);
    if (SSharedNotifyData* shared = mCharacter->UseSharedNotifyData()) {
      shared->mStateManager = &mgr;
    }
  }
  InitEffects(mgr, component);
  SetPrimaryNode(mCharacter->SelectedModelProxy());
  const int model = mCharacter->Render()->GetSelectedModelIdx();
  if (model >= 0 && NRenderSceneNodeProxyUtil::skinned_model_has_data_source(
                        NRenderSceneNodeProxyUtil::kDataSourceAnimUv, *gpResourceStore,
                        mCharacter->GetInfo()->GetModelId(model), component.EntityGOC()->GetAreaAssetId())) {
    BuildAnimUvCommands();
  }
  if (CSkinnedModelSceneNodeProxy* proxy = SelectedModelProxy()) {
    ApplyColorEffectForModelState(proxy->RenderState());
    NRenderMethodAnimUtils::setup_model_state_flags_from_scripting(
        proxy->RenderState(), GetData().mRenderAnimatedModelFlags, GetData().mRenderAnimatedModelSort);
  }
}

void CRenderCharacterModel::UpdateRenderState(const CStateManager& mgr) {
  const bool render = CRenderMethodBase::ShouldRender();
  if (mCharacter) {
    mCharacter->PreRender(render ? NAnim::kSR_Yes : NAnim::kSR_No);
  }
}

const TSLdrVector< SLdrMaterialDataOverride >& CRenderCharacterModel::GetMaterialDataOverride() const {
  return sNullOverride;
}

CRenderCharacterModel* CRenderCharacterModel::AsRenderCharacterModel() { return this; }

const CRenderCharacterModel* CRenderCharacterModel::GetAsRenderCharacterModel() const { return this; }

void CRenderCharacterModel::AnimationThink(CStateManager& mgr, float dt) {
  if (!mCharacter) {
    return;
  }
  mCharacter->AdvanceAnim(dt, &mComponent->EntityGOC()->GetArea()->Random());
  if (mMoves) {
    AnimMovement(mgr);
  }
}

void CRenderCharacterModel::InitializeAnimationStates() {
  CChar* character = mCharacter.get();
  if (character == nullptr) {
    return;
  }
  mAnimationStates.clear();
  for (int i = 0; i < GetData().x58_.size(); ++i) {
    const int state = character->GetNodeId(GetData().x58_[i].x0_, NAnim::kAS_Any);
    mAnimationStates.push_back(state);
    if (state != -1) {
      character->Pose()->SetStateBit(state, GetData().x58_[i].x18_);
    }
  }
}

const rstl::string& CRenderCharacterModel::GetScriptedParamDatabaseName(int database) const { return sNoName; }

CChar* CRenderCharacterModel::Char() { return mCharacter.get(); }

const CChar* CRenderCharacterModel::GetChar() const { return mCharacter.get(); }

bool CRenderCharacterModel::RestoreDefaultModel() {
  CChar* character = mCharacter.get();
  if (character == nullptr) {
    return false;
  }
  const rstl::optional_object< int > model =
      character->GetInfo()->GetFirstSubChar().FindComplexIntVarByHash(CCharValues::skSkinVarName.GetHash());
  if (!model.valid()) {
    return false;
  }
  character->SelectModelByIdx(*model);
  SetPrimaryNode(character->SelectedModelProxy());
  return true;
}

bool CRenderCharacterModel::SelectModel(const CStateManager& mgr, const rstl::string& name) {
  CChar* character = mCharacter.get();
  if (character == nullptr) {
    return false;
  }
  const rstl::optional_object< int > model = character->GetInfo()->GetModelIdxByName(CStringHashedCase(name));
  if (!model.valid()) {
    return false;
  }
  character->SelectModelByIdx(*model);
  SetPrimaryNode(character->SelectedModelProxy());
  return true;
}

bool CRenderCharacterModel::SelectModelByNameHashCRC(uint name) {
  if (!mCharacter) {
    return false;
  }
  const rstl::optional_object< int > model = mCharacter->GetInfo()->GetModelIdxByNameHashCRC(name);
  return model.valid() && SelectExistingModel(*model);
}

bool CRenderCharacterModel::SelectModelByIndex(int model) { return SelectExistingModel(model); }

inline bool CRenderCharacterModel::SelectExistingModel(int model) {
  CChar* character = mCharacter.get();
  if (character == nullptr) {
    return false;
  }
  const bool selected = character->SelectModelByIdx(model);
  SetPrimaryNode(character->SelectedModelProxy());
  return selected;
}

// Moves the object as its animation wants it: through its physics, or directly when it has none.
void CRenderCharacterModel::AnimMovement(CStateManager& mgr) {
  uchar parts = 0;
  const CCoordsNoScale* movement = mCharacter->GetAdvanceMovement(parts);
  if (movement == nullptr) {
    return;
  }
  if (CGameObjectComponent* component = mgr.ObjectManager().ComponentById(mPhysics)) {
    if (component->IsReallyActive()) {
      if (CPhysicsObject* physics = static_cast< IPhysicsGOC* >(component)->PhysicsObject(mgr)) {
        ApplyAnimMovementToPhysics(mgr, *physics, *movement, parts);
        return;
      }
    }
  }
  CEntityGOC* entity = mComponent->EntityGOC();
  CVector3f position;
  if ((parts & kMP_Translation) == 0) {
    position = entity->Placement().mTransform.GetColumn(3);
  } else {
    const CVector3f& scale = entity->Placement().mScale;
    const CVector3f& moved = movement->GetTranslation();
    const CVector3f local(scale.GetX() * moved.GetX(), scale.GetY() * moved.GetY(), scale.GetZ() * moved.GetZ());
    position = entity->Placement().mTransform * local;
    if (parts == kMP_Translation) {
      entity->SetTranslation(position);
      return;
    }
  }
  const CQuaternion turned =
      CQuaternion::Multiply(CQuaternion::FromMatrix(entity->Placement().mTransform), movement->GetRotation())
          .BuildNormalized();
  entity->SetTransform(turned.BuildTransform4f(position));
}

void CRenderCharacterModel::ApplyAnimMovementToPhysics(const CStateManager& mgr, CPhysicsObject& physics,
                                                       const CCoordsNoScale& movement, uchar parts) {
  const CEntityGOC* entity = mComponent->EntityGOC();
  if ((parts & kMP_Rotation) != 0) {
    const CAxisAngle turn = CAxisAngle::FromQuaternion(movement.GetRotation());
    const float perSecond = 1.f / mgr.PhysicsWorld()->GetScaledTimeStep();
    const CVector3f impulse(turn.GetX() * perSecond, turn.GetY() * perSecond, turn.GetZ() * perSecond);
    physics.State().AddMomentumlessAngularImpulse(CAxisAngle(physics.GetState().GetRotation().Transform(impulse)));
  }
  if ((parts & kMP_Translation) != 0) {
    const CVector3f& scale = entity->Placement().mScale;
    const CVector3f& moved = movement.GetTranslation();
    const CVector3f local(scale.GetX() * moved.GetX(), scale.GetY() * moved.GetY(), scale.GetZ() * moved.GetZ());
    const CVector3f momentum = entity->Placement().mTransform.Rotate(local) * physics.GetState().GetMass();
    const float perSecond = 1.f / mgr.PhysicsWorld()->GetScaledTimeStep();
    physics.State().AddMomentumlessImpulse(
        CVector3f(momentum.GetX() * perSecond, momentum.GetY() * perSecond, momentum.GetZ() * perSecond));
  }
}
