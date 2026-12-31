#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/Components/CUICameraGOC.hpp"

// The names of these are guesses.
static const CTransform4f kDefaultCameraToWorld = CTransform4f::LookAt(
    CVector3f(-0.f, 0.f, 8.64442f), CVector3f::skZeroVector, CVector3f::skUpVector, 1.9073486e-06f);
static const SProjectionState kDefaultProjectionState =
    SProjectionState::BuildOrthographic(8.f, -8.f, -4.5f, 4.5f, 0.64442f, 31.64442f);

CUIDisplayManager::CUIDisplayManager(CStateManager& mgr, const rstl::ncrc_ptr< CSceneProxy >& perspective,
                                     const rstl::ncrc_ptr< CSceneProxy >& orthographic)
: CDisplayManager(mgr, perspective)
, mOrthographicNode(CCameraSceneNodeProxy::Build(orthographic, "UIOrthoCamera", kDefaultCameraToWorld,
                                                 kDefaultProjectionState,
                                                 CCameraSceneNodeData::skCullAndDrawFlags, true))
, mHasUICamera(false)
, mFollowsCamera(false) {}

CUIDisplayManager::~CUIDisplayManager() {}

void CUIDisplayManager::RegisterUICamera(CUICameraGOC& camera) {
  if (!mHasUICamera) {
    const CTransform4f xf = camera.EntityGOC()->Placement().mTransform;
    mOrthographicNode->SetCameraToWorld(xf);
    mOrthographicNode->SetProjectionState(camera.GetProjectionState());
    mHasUICamera = true;
  }
}

void CUIDisplayManager::DeregisterUICamera() { mHasUICamera = false; }

void CUIDisplayManager::UpdateCameraNodes(CStateManager& mgr) {
  CDisplayManager::UpdateCameraNodes(mgr);
  if (mFollowsCamera && mOrthographicNode.get() != nullptr) {
    mOrthographicNode->SetCameraToWorld(mCameraNode->GetCameraToWorld());
  }
}
