#include "MetroidPrime/Components/CVolumetricFogRegionGOC.hpp"

#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/Graphics/CVolumetricFogSceneNodeProxy.hpp"
#include "Kyoto/Graphics/ISceneNodeBuilder.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CVolumetricFogManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Components/SceneNodeHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVolumetricFogRegion.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skPlacementLink = {0x5b9c8f5b};
static const NScriptMsg::EScriptLink skFollowedLink = {0x4fc2a03a};
static const ELdrVolumetricFogRegionMode skSubtract = ELdrVolumetricFogRegionMode(1);
static const ELdrVolumetricFogRegionMode skLowPriority = ELdrVolumetricFogRegionMode(2);
static const ELdrVolumetricFogFluidVisibility skAlways = ELdrVolumetricFogFluidVisibility(0);
static const ELdrVolumetricFogFluidVisibility skInsideFluid = ELdrVolumetricFogFluidVisibility(1);
static const ELdrVolumetricFogFluidVisibility skOutsideFluid = ELdrVolumetricFogFluidVisibility(2);
static const float skMinSize = 0.001f;

COMPONENT_CASTS_SOURCE(CVolumetricFogRegionGOC, 0xaffe9cf9)

COMPONENT_TYPE_SOURCE(CVolumetricFogRegionGOC, 0xaffe9cf9)

COMPONENT_INTERFACE_SOURCE(CVolumetricFogRegionGOC, 0xaffe9cf9)

void CVolumetricFogRegionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

CVolumetricFogRegionGOC::CVolumetricFogRegionGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CVolumetricFogRegionGOC::Think)
, mUpdateRenderStateSlot(*this, &CVolumetricFogRegionGOC::UpdateRenderState)
, mRegion(skNoRegion)
, mDistance(Properties< SLdrVolumetricFogRegion >().x1c_)
, mVisibility(Properties< SLdrVolumetricFogRegion >().x20_)
, mInsideFluid(false)
, mStateChanged(false)
, mPlacementObjectId(kInvalidUniqueId)
, mFollowedEntityTransformChangedSlot(*this, &CVolumetricFogRegionGOC::FollowedEntityTransformChanged)
, mFollowedEntityMoved(false) {}

CVolumetricFogRegionGOC::~CVolumetricFogRegionGOC() {}

void CVolumetricFogRegionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mUpdateRenderStateSlot.Disconnect();
  mInsideFluidStateChanged.reset(nullptr);
  RemoveRegion(mgr);
  mThinkSlot.Disconnect();
  mFollowedEntityTransformChangedSlot.Disconnect();
}

void CVolumetricFogRegionGOC::Think(CStateManager& mgr, float dt) {
  if (mFollowedEntityMoved) {
    mFollowedEntityMoved = false;
    RebuildRegion(mgr);
  }
  if (mFollowedEntityTransformChangedSlot.GetSignal() == nullptr) {
    mThinkSlot.SetActive(false);
  }
}

void CVolumetricFogRegionGOC::UpdateRenderState(const CStateManager& mgr) {
  if (mRegion == skNoRegion) {
    return;
  }
  const CVolumetricFogManager* manager = mgr.GameData()->GetVolumetricFogManager();
  if (manager == nullptr) {
    return;
  }
  const bool active = ShouldRegionBeActive(EntityGOC()->GetArea()->GetSceneProxy());
  mStateChanged |= mState.mActive != active;
  if (mStateChanged) {
    mState.mActive = active;
    manager->UpdateRegionRenderState(mRegion, mState);
    mStateChanged = false;
  }
}

void CVolumetricFogRegionGOC::FollowedEntityTransformChanged(const CEntityGOC& entity) {
  mFollowedOffset = entity.Placement().mTranslation - entity.GetAreaTransform().GetTranslation();
  mFollowedEntityMoved = true;
}

void CVolumetricFogRegionGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mPlacementObjectId = FindLinkedObject(mgr.GetObjectManager(), skPlacementLink);
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  SetupFollowedEntityHandle(mgr);
  RebuildPositionalData(mgr);
  mInsideFluid = mgr.DisplayManager()->GetCameraManager()->IsInsideFluid();
}

void CVolumetricFogRegionGOC::SetupFollowedEntityHandle(CStateManager& mgr) {
  mThinkSlot.SetActive(false);
  mFollowedEntityTransformChangedSlot.Disconnect();
  if (!HasLinkedObject(mgr.GetObjectManager(), skFollowedLink)) {
    return;
  }
  CGameObjectComponent* component =
      mgr.ObjectManager().ComponentById(FindOneLinkedObject(mgr.GetObjectManager(), skFollowedLink));
  if (component == nullptr || component->EntityGOC() == nullptr) {
    return;
  }
  mThinkSlot.SetActive(IsReallyActive());
  component->EntityGOC()->TransformSignal().Connect(mFollowedEntityTransformChangedSlot);
  mFollowedOffset = CVector3f::skZeroVector;
}

void CVolumetricFogRegionGOC::RebuildPositionalData(const CStateManager& mgr) {
  static const CAABox skUnitBox(CVector3f::skOneVector * -0.5f, CVector3f::skOneVector * 0.5f);
  CTransform4f xf = ScaledTransformOf(*GetEntityGOC());
  const CGameObjectComponent* placement = mgr.GetObjectManager().GetComponentById(mPlacementObjectId);
  if (placement != nullptr && placement->GetEntityGOC() != nullptr && placement->GetEntityGOC()->IsReallyActive()) {
    xf = ScaledTransformOf(*placement->GetEntityGOC());
  }
  if (mFollowedEntityTransformChangedSlot.GetSignal() != nullptr) {
    xf.SetTranslation(mFollowedOffset + xf.GetTranslation());
  }
  mState.mTransform = CTransform4f::Translate(-skUnitBox.GetMinPoint()) * xf.GetInverse();
  mState.mBounds = skUnitBox.GetTransformedAABox(xf);

  // From the middle: all of it up to the falloff, then less and less.
  const CVector3f extent = (mState.mBounds.GetMaxPoint() - mState.mBounds.GetMinPoint()) * 0.5f;
  const float x = CMath::NeonMax(extent.GetX(), skMinSize);
  const float y = CMath::NeonMax(extent.GetY(), skMinSize);
  const float z = CMath::NeonMax(extent.GetZ(), skMinSize);
  const float falloff = CMath::FastMax(skMinSize, Properties< SLdrVolumetricFogRegion >().x2c_);
  const float falloffX = CMath::FastMin(falloff, x);
  const float falloffY = CMath::FastMin(falloff, y);
  const float falloffZ = CMath::FastMin(falloff, z);
  const float inverseX = FastReciprocalF(x);
  const float inverseY = FastReciprocalF(y);
  const float inverseZ = FastReciprocalF(z);
  const float scaleX = FastReciprocalF(falloffX * inverseX);
  const float scaleY = FastReciprocalF(falloffY * inverseY);
  const float scaleZ = FastReciprocalF(falloffZ * inverseZ);
  mState.mScale = CVector3f(-scaleX, -scaleY, -scaleZ);
  mState.x3c_ = CVector3f(CMath::NeonMax((x - falloffX) * inverseX, skMinSize) * scaleX + 1.f,
                          CMath::NeonMax((y - falloffY) * inverseY, skMinSize) * scaleY + 1.f,
                          CMath::NeonMax((z - falloffZ) * inverseZ, skMinSize) * scaleZ + 1.f);
}

void CVolumetricFogRegionGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  AddRegion(mgr);
}

void CVolumetricFogRegionGOC::AddRegion(CStateManager& mgr) {
  RemoveRegion(mgr);
  const SLdrVolumetricFogRegion& properties = Properties< SLdrVolumetricFogRegion >();
  const rstl::ncrc_ptr< CSceneProxy >& scene = EntityGOC()->GetArea()->GetSceneProxy();
  const float priority = properties.mVolumetricFogRegionMode == skLowPriority ? 0.f : 1.f;
  const float sign = GetRegionSign();
  SVolumetricFogCreateState createState;
  createState.mPriority = priority;
  createState.mGroupId = scene.get() != nullptr ? scene->GetGroupId() : 0;
  mState.x60_ = sign * CVolumetricFogSceneNodeProxy::CalculateDensityForParams(mDistance, mVisibility);
  if (properties.x24_ >= 0.f) {
    mState.mColor = CColor4f::ScaleRGB(properties.x8_, sign * properties.x24_);
  }
  if (properties.x28_ >= 0.f) {
    mState.x78_ = sign * properties.x28_;
  }
  mState.mActive = ShouldRegionBeActive(scene);
  mRegion = mgr.GameData()->VolumetricFogManager().AddRegion(mgr, createState, mState);
}

void CVolumetricFogRegionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  UpdateRenderState(mgr);
  mUpdateRenderStateSlot.SetActive(IsReallyActive());
  mThinkSlot.SetActive(mFollowedEntityTransformChangedSlot.GetSignal() != nullptr && IsReallyActive());
}

void CVolumetricFogRegionGOC::RemoveRegion(CStateManager& mgr) {
  if (mRegion != skNoRegion) {
    mgr.GameData()->VolumetricFogManager().RemoveRegion(mRegion);
    mRegion = skNoRegion;
  }
}

void CVolumetricFogRegionGOC::SetTransitionState(const SVolumetricFogRegionTransitionState& state) {
  const float sign = GetRegionSign();
  if (state.mDensity.valid() && state.x8_.valid()) {
    mDistance = *state.mDensity;
    mVisibility = *state.x8_;
    mState.x60_ = sign * CVolumetricFogSceneNodeProxy::CalculateDensityForParams(*state.mDensity, *state.x8_);
  }
  if (state.mColor.valid()) {
    mState.mColor = CColor4f::ScaleRGB(*state.mColor, sign);
  }
  if (state.x24_.valid()) {
    mState.x78_ = sign * *state.x24_;
  }
  mStateChanged = true;
}

float CVolumetricFogRegionGOC::GetRegionSign() const {
  return Properties< SLdrVolumetricFogRegion >().mVolumetricFogRegionMode == skSubtract ? -1.f : 1.f;
}

SVolumetricFogRegionTransitionState CVolumetricFogRegionGOC::GetTransitionState() const {
  SVolumetricFogRegionTransitionState state;
  state.mDensity = mDistance;
  state.x8_ = mVisibility;
  if (mState.mColor.valid()) {
    const CColor4f& color = *mState.mColor;
    state.mColor = CColor4f(__builtin_fabsf(color.GetRed()), __builtin_fabsf(color.GetGreen()),
                            __builtin_fabsf(color.GetBlue()), __builtin_fabsf(color.GetAlpha()));
  }
  if (mState.x78_.valid()) {
    state.x24_ = __builtin_fabsf(*mState.x78_);
  }
  return state;
}

void CVolumetricFogRegionGOC::RebuildRegion(CStateManager& mgr) {
  mStateChanged = true;
  RebuildPositionalData(mgr);
  RemoveRegion(mgr);
  AddRegion(mgr);
}

bool CVolumetricFogRegionGOC::ShouldRegionBeActive(const rstl::ncrc_ptr< CSceneProxy >& scene) {
  return IsReallyActive() && scene.get() != nullptr && scene->IsActive() && GetMeetsFluidVisibility();
}

void CVolumetricFogRegionGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->RenderState().Connect(mUpdateRenderStateSlot);
  mUpdateRenderStateSlot.SetActive(IsReallyActive());
  if (Properties< SLdrVolumetricFogRegion >().mVolumetricFogFluidVisibility != skAlways) {
    mInsideFluidStateChanged = mgr.DisplayManager()->CameraManager()->ConnectInsideFluidStateChangedCallback(
        {this, &CVolumetricFogRegionGOC::InsideFluidStateChanged});
  }
}

void CVolumetricFogRegionGOC::InsideFluidStateChanged(CStateManager& mgr, bool inside) {
  mInsideFluid = inside;
  UpdateRenderState(mgr);
}

bool CVolumetricFogRegionGOC::GetMeetsFluidVisibility() const {
  switch (Properties< SLdrVolumetricFogRegion >().mVolumetricFogFluidVisibility) {
  case skInsideFluid:
    return mInsideFluid;
  case skOutsideFluid:
    return !mInsideFluid;
  default:
    return true;
  }
}

COMPONENT_CONSTRUCT(CVolumetricFogRegionGOC)
COMPONENT_SIZE(CVolumetricFogRegionGOC)
