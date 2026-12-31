#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CCameraSceneNodeProxy.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/CGameCameraFilter.hpp"
#include "MetroidPrime/Cameras/CGameCameraLetterbox.hpp"
#include "MetroidPrime/NRenderGOC.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CFinalInput;
class CMatrix4f;
class CSceneProxy;
class CStateManager;
class CUICameraGOC;

// What a state manager's scenes are seen with: its cameras, their node, and what lies over the picture.
class CDisplayManager {
public:
  // Of these there is only one at a time in each scene. There are three; their names aren't known.
  enum EExclusiveEntity { kEE_0, kEE_1, kEE_2, kEE_Count };

  CDisplayManager(CStateManager& mgr, const rstl::ncrc_ptr< CSceneProxy >& scene);
  virtual ~CDisplayManager();
  virtual void UpdateCameraNodes(CStateManager& mgr);

  void Reset(CStateManager& mgr);
  void BeginFrame(CStateManager& mgr);
  void ProcessInput(CStateManager& mgr, const CFinalInput& input);
  void Update(CStateManager& mgr, float dt);

  const CCameraManager* GetCameraManager() const;
  CCameraManager* CameraManager() const;
  CGameCameraFilter* CameraFilter();
  CGameCameraLetterbox* CameraLetterBox();

  // The current camera's own, without the shaking.
  const CTransform4f& GetCurrentCameraTransform(const CStateManager& mgr) const;
  CTransform4f GetCurrentCameraTransformWithShake(const CStateManager& mgr) const;
  const CTransform4f& GetCurrentNonCinematicCameraTransform(const CStateManager& mgr) const;
  bool DoesCameraConsumeInput(const CStateManager& mgr, const CFinalInput& input) const;
  bool IsSkippingCinematic() const;

  // What the scene is drawn with, with the shaking.
  CCameraSceneNodeProxy* GetCurrentCamera(const CStateManager& mgr) const;
  const CTransform4f& GetCurrentCameraToWorldTransform(const CStateManager& mgr) const;
  const SProjectionState& GetProjectionState() const;
  float GetAspectRatio() const;
  CMatrix4f BuildProjectionMatrix(const CStateManager& mgr) const;

  // On the screen x and y go from -1 to 1, and z from 0 to 1.
  CVector3f ConvertToNormalizedSpace(const CStateManager& mgr, const CVector3f& pos) const;
  CVector3f ConvertFromWorldToCameraSpace(const CStateManager& mgr, const CVector3f& pos) const;
  CVector3f ConvertFromNormalizedToCameraSpace(const CStateManager& mgr, const CVector3f& pos) const;
  CVector3f ConvertFromCameraToWorldSpace(const CStateManager& mgr, const CVector3f& pos) const;
  CVector3f ConvertToWorldSpace(const CStateManager& mgr, const CVector3f& pos) const;
  bool IsNormalizedScreenSpacePositionValid(const CVector3f& pos) const;
  bool IsWorldPositionOnScreen(const CStateManager& mgr, const CVector3f& pos) const;

  // Turns the one off that was there.
  void ActivatedExclusiveEntity(CStateManager& mgr, EExclusiveEntity entity,
                                NRenderGOC::ERenderTargetScene scene, TUniqueId id);
  void DeactivatedExclusiveEntity(EExclusiveEntity entity, NRenderGOC::ERenderTargetScene scene,
                                  TUniqueId id);
  TUniqueId GetCurrentExclusiveEntityId(EExclusiveEntity entity,
                                        NRenderGOC::ERenderTargetScene scene) const;

  const CGameCamera* GetCameraForVisibility(const CStateManager& mgr) const;
  const CFrustumPlanes* GetCameraFrustumForVisibility(const CStateManager& mgr) const;
  float GetAspectRatioForVisibility(const CStateManager& mgr) const;

private:
  CTransform4f CreateCameraShakeLocalTransform() const;

  // The name is a guess.
  static inline int ExclusiveEntityIndex(EExclusiveEntity entity, NRenderGOC::ERenderTargetScene scene) {
    return scene * kEE_Count + entity;
  }

  rstl::single_ptr< CCameraManager > mCameraManager;

protected:
  rstl::single_ptr< CCameraSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mCameraNode;

private:
  CFrustumPlanes mFrustum;
  rstl::single_ptr< CGameCameraFilter > mCameraFilter;
  rstl::single_ptr< CGameCameraLetterbox > mCameraLetterbox;
  rstl::reserved_vector< TUniqueId, 15 > mExclusiveEntityIds;
};
CHECK_SIZEOF(CDisplayManager, 0x138);

// The one with a second node, for a flat user interface.
class CUIDisplayManager : public CDisplayManager {
public:
  CUIDisplayManager(CStateManager& mgr, const rstl::ncrc_ptr< CSceneProxy >& perspective,
                    const rstl::ncrc_ptr< CSceneProxy >& orthographic);
  ~CUIDisplayManager() override;
  void UpdateCameraNodes(CStateManager& mgr) override;

  // Only the first one counts.
  void RegisterUICamera(CUICameraGOC& camera);
  void DeregisterUICamera();

private:
  rstl::single_ptr< CCameraSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mOrthographicNode;
  bool mHasUICamera;
  bool mFollowsCamera; // nothing sets it; the name is a guess
};
CHECK_SIZEOF(CUIDisplayManager, 0x148);

namespace NDisplayManager {
CVector3f convert_camera_relative_point_to_unclipped_normalized_space(const CVector3f& point,
                                                                      const CMatrix4f& projection);
} // namespace NDisplayManager
