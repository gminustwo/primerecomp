#include "MetroidPrime/CDisplayManager.hpp"

#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "libm.h"
#include "rstl/new.hpp"

// The names of these are guesses.
static const NScriptMsg::EScriptAction kDeactivateGameObject = {'ICTV'};
static const CTransform4f kDefaultCameraToWorld = CTransform4f::LookAt(
    CVector3f(-0.f, 0.f, -12.f), CVector3f::skZeroVector, CVector3f::skUpVector, 1.9073486e-06f);
static const SProjectionState kDefaultProjectionState =
    SProjectionState::BuildPerspective(CAbsAngle::FromDegrees(45.f), 16.f / 9.f, 1.f, 1000.f);

static const float kEpsilon = 0.00001f;

CVector3f NDisplayManager::convert_camera_relative_point_to_unclipped_normalized_space(
    const CVector3f& point, const CMatrix4f& projection) {
  if (point.GetX() == 0.f && point.GetY() == 0.f && point.GetZ() == 0.f) {
    return point;
  }
  const CVector4f projected = projection * CVector4f(-point.GetX(), point.GetY(), -point.GetZ(), 1.f);
  if (__builtin_fabsf(projected.GetW()) < kEpsilon) {
    return CVector3f(-1.f, -1.f, 1.f);
  }
  const float scale = 1.f / projected.GetW();
  return CVector3f(projected.GetX() * scale, projected.GetY() * scale, projected.GetZ() * scale);
}

CDisplayManager::CDisplayManager(CStateManager& mgr, const rstl::ncrc_ptr< CSceneProxy >& scene)
: mCameraManager(NEW CCameraManager())
, mCameraNode(CCameraSceneNodeProxy::Build(scene, "DefaultGameCamera", kDefaultCameraToWorld,
                                           kDefaultProjectionState,
                                           CCameraSceneNodeData::skCullAndDrawFlags, true))
, mCameraFilter(NEW CGameCameraFilter())
, mCameraLetterbox(NEW CGameCameraLetterbox())
, mExclusiveEntityIds(15, kInvalidUniqueId) {
  mCameraManager->CreateCameras(mgr);
}

CDisplayManager::~CDisplayManager() {}

void CDisplayManager::Reset(CStateManager& mgr) {
  mCameraManager->SetupForInitialFrame(mgr);
  UpdateCameraNodes(mgr);
}

void CDisplayManager::BeginFrame(CStateManager& mgr) { mCameraManager->UpdateCinematicCameraRequest(mgr); }

void CDisplayManager::ProcessInput(CStateManager& mgr, const CFinalInput& input) {
  mCameraManager->ProcessInput(mgr, input);
}

void CDisplayManager::Update(CStateManager& mgr, float dt) {
  mCameraManager->Update(mgr, dt);
  mCameraFilter->Update(mgr, dt);
  mCameraLetterbox->Update(mgr, dt);
  UpdateCameraNodes(mgr);
  CParticleGen::SetCameraTransformById(
      NEffectUtils::get_current_camera_for_particle_system_evaluators(mgr)->GetPlacement().mTransform,
      mgr.GetType());
}

const CCameraManager* CDisplayManager::GetCameraManager() const { return mCameraManager.get(); }

CCameraManager* CDisplayManager::CameraManager() const { return mCameraManager.get(); }

const CTransform4f& CDisplayManager::GetCurrentCameraTransform(const CStateManager& mgr) const {
  return mCameraManager->GetCurrentCamera(mgr)->GetPlacement().mTransform;
}

CTransform4f CDisplayManager::GetCurrentCameraTransformWithShake(const CStateManager& mgr) const {
  return GetCurrentCameraTransform(mgr) * CreateCameraShakeLocalTransform();
}

CTransform4f CDisplayManager::CreateCameraShakeLocalTransform() const {
  const CVector2f rotation = mCameraManager->GetShakeCurrentAccumulatorRotation();
  CVector3f forward = CVector3f::skForwardVector;
  forward = CQuaternion::AxisAngle(CUnitVector3f(CVector3f::skRightVector),
                                   CRelAngle::FromDegrees(rotation.GetY()))
                .Transform(forward);
  forward =
      CQuaternion::AxisAngle(CUnitVector3f(CVector3f::skUpVector), CRelAngle::FromDegrees(rotation.GetX()))
          .Transform(forward);
  const CVector3f left = CVector3f::Cross(CVector3f::skUpVector, forward).AsNormalizedOrZero();
  const CVector3f up = CVector3f::Cross(forward, left).AsNormalizedOrZero();
  return CTransform4f::FromColumns(left, up, forward,
                                   mCameraManager->GetShakeCurrentAccumulatorTranslation());
}

const CTransform4f& CDisplayManager::GetCurrentNonCinematicCameraTransform(const CStateManager& mgr) const {
  return mCameraManager->GetCurrentNonCinematicCamera(mgr)->GetPlacement().mTransform;
}

static CMatrix4f build_projection_matrix(const SProjectionState& state) {
  switch (state.mType) {
  case SProjectionState::kT_Perspective: {
    const float scale = 1.f / tanf(state.mFovY.AsRadians() * 0.5f);
    const float depth = 1.f / (state.mNear - state.mFar);
    return CMatrix4f(scale / state.mAspect, 0.f, 0.f, 0.f,                            //
                     0.f, scale, 0.f, 0.f,                                            //
                     0.f, 0.f, state.mFar * depth, state.mNear * state.mFar * depth,  //
                     0.f, 0.f, -1.f, 0.f);
  }
  case SProjectionState::kT_PerspectivePlanes: {
    const float width = 1.f / (state.mRight - state.mLeft);
    const float height = 1.f / (state.mTop - state.mBottom);
    const float depth = 1.f / (state.mNear - state.mFar);
    const float near2 = state.mNear + state.mNear;
    return CMatrix4f(width * near2, 0.f, width * -(state.mRight + state.mLeft), 0.f,   //
                     0.f, near2 * height, (state.mTop + state.mBottom) * height, 0.f,  //
                     0.f, 0.f, state.mFar * depth, state.mNear * state.mFar * depth,   //
                     0.f, 0.f, -1.f, 0.f);
  }
  case SProjectionState::kT_Orthographic: {
    const float width = 1.f / (state.mRight - state.mLeft);
    const float height = 1.f / (state.mTop - state.mBottom);
    const float depth = 1.f / (state.mNear - state.mFar);
    return CMatrix4f(width + width, 0.f, 0.f, (state.mRight + state.mLeft) * width,    //
                     0.f, height + height, 0.f, height * -(state.mTop + state.mBottom),  //
                     0.f, 0.f, depth, state.mNear * depth,                               //
                     0.f, 0.f, 0.f, 1.f);
  }
  default:
    return CMatrix4f::skIdentity;
  }
}

CMatrix4f CDisplayManager::BuildProjectionMatrix(const CStateManager&) const {
  return build_projection_matrix(GetProjectionState());
}

CCameraSceneNodeProxy* CDisplayManager::GetCurrentCamera(const CStateManager&) const {
  return mCameraNode.get();
}

const CTransform4f& CDisplayManager::GetCurrentCameraToWorldTransform(const CStateManager&) const {
  return mCameraNode->GetCameraToWorld();
}

const SProjectionState& CDisplayManager::GetProjectionState() const {
  return mCameraNode->GetProjectionState();
}

float CDisplayManager::GetAspectRatio() const { return mCameraNode->GetProjectionState().mAspect; }

bool CDisplayManager::DoesCameraConsumeInput(const CStateManager& mgr, const CFinalInput&) const {
  return mCameraManager->GetCurrentCamera(mgr)->GetFlags().x0_;
}

bool CDisplayManager::IsSkippingCinematic() const { return mCameraManager->IsSkippingCinematic(); }

void CDisplayManager::UpdateCameraNodes(CStateManager& mgr) {
  const CTransform4f shake = CreateCameraShakeLocalTransform();
  const CRelAngle additiveFov = mCameraManager->GetAdditiveFOV();
  const CGameCamera* const camera = mCameraManager->GetCurrentCamera(mgr);
  const CAbsAngle fov =
      CAbsAngle::FromRadians(additiveFov.AsRadians() + camera->GetVerticalFOV().AsRadians());
  const float near = camera->GetClipNear();
  const float far = camera->GetClipFar();
  const SProjectionState state =
      SProjectionState::BuildPerspective(fov, mCameraNode->GetProjectionState().mAspect, near, far);
  const CTransform4f xf = camera->GetPlacement().mTransform * shake;
  mCameraNode->SetCameraToWorld(xf);
  mCameraNode->SetProjectionState(state);
  mCameraNode->SetFlags(CCameraSceneNodeData::skCullAndDrawFlags);
  mFrustum = CGraphicsMath::RebuildFrustumFromState(xf, state);
}

CVector3f CDisplayManager::ConvertToNormalizedSpace(const CStateManager& mgr, const CVector3f& pos) const {
  const CVector3f local = ConvertFromWorldToCameraSpace(mgr, pos);
  if (local.GetX() != 0.f || local.GetY() != 0.f || local.GetZ() != 0.f) {
    const CVector4f projected = build_projection_matrix(GetProjectionState()) *
                                CVector4f(-local.GetX(), local.GetY(), -local.GetZ(), 1.f);
    if (!(__builtin_fabsf(projected.GetW()) < kEpsilon)) {
      const float scale = 1.f / projected.GetW();
      const float x = projected.GetX() * scale;
      const float y = projected.GetY() * scale;
      const float z = projected.GetZ() * scale;
      if (!(x < -1.f || x > 1.f || y < -1.f || y > 1.f || z < -1.f || z >= 1.f)) {
        return CVector3f(x, y, z);
      }
    }
  }
  return CVector3f(-1.f, -1.f, 1.f);
}

CVector3f CDisplayManager::ConvertFromWorldToCameraSpace(const CStateManager&, const CVector3f& pos) const {
  const CTransform4f& xf = mCameraNode->GetCameraToWorld();
  return xf.TransposeRotate(pos - xf.GetColumn(3));
}

CVector3f CDisplayManager::ConvertFromNormalizedToCameraSpace(const CStateManager&,
                                                              const CVector3f& pos) const {
  const CVector3f local =
      build_projection_matrix(GetProjectionState()).Inverted().MultiplyOneOverW(pos);
  return CVector3f(-local.GetX(), local.GetY(), -local.GetZ());
}

CVector3f CDisplayManager::ConvertFromCameraToWorldSpace(const CStateManager&, const CVector3f& pos) const {
  return mCameraNode->GetCameraToWorld() * pos;
}

CVector3f CDisplayManager::ConvertToWorldSpace(const CStateManager& mgr, const CVector3f& pos) const {
  return ConvertFromCameraToWorldSpace(mgr, ConvertFromNormalizedToCameraSpace(mgr, pos));
}

bool CDisplayManager::IsNormalizedScreenSpacePositionValid(const CVector3f& pos) const {
  return pos.GetZ() >= 0.f && pos.GetZ() < 1.f;
}

bool CDisplayManager::IsWorldPositionOnScreen(const CStateManager& mgr, const CVector3f& pos) const {
  return IsNormalizedScreenSpacePositionValid(ConvertToNormalizedSpace(mgr, pos));
}

CGameCameraFilter* CDisplayManager::CameraFilter() { return mCameraFilter.get(); }

CGameCameraLetterbox* CDisplayManager::CameraLetterBox() { return mCameraLetterbox.get(); }

void CDisplayManager::ActivatedExclusiveEntity(CStateManager& mgr, EExclusiveEntity entity,
                                               NRenderGOC::ERenderTargetScene scene, TUniqueId id) {
  TUniqueId& current = mExclusiveEntityIds[ExclusiveEntityIndex(entity, scene)];
  if (current != id) {
    CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id);
    if (component != nullptr) {
      component->QueueScriptMsg(CScriptMsg::Create(kDeactivateGameObject, id, current,
                                                   rstl::rc_ptr< const SLdrActionPayload >(),
                                                   NScriptMsg::skNoEvent));
    }
    current = id;
  }
}

void CDisplayManager::DeactivatedExclusiveEntity(EExclusiveEntity entity,
                                                 NRenderGOC::ERenderTargetScene scene, TUniqueId id) {
  TUniqueId& current = mExclusiveEntityIds[ExclusiveEntityIndex(entity, scene)];
  if (current == id) {
    current = kInvalidUniqueId;
  }
}

TUniqueId CDisplayManager::GetCurrentExclusiveEntityId(EExclusiveEntity entity,
                                                       NRenderGOC::ERenderTargetScene scene) const {
  return mExclusiveEntityIds[ExclusiveEntityIndex(entity, scene)];
}

const CGameCamera* CDisplayManager::GetCameraForVisibility(const CStateManager& mgr) const {
  return mCameraManager->GetCurrentCamera(mgr);
}

const CFrustumPlanes* CDisplayManager::GetCameraFrustumForVisibility(const CStateManager&) const {
  return &mFrustum;
}

float CDisplayManager::GetAspectRatioForVisibility(const CStateManager&) const { return GetAspectRatio(); }
