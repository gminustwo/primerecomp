#include "MetroidPrime/CPortalFrustumManagerMP1.hpp"

#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/GameObjectSmallListsMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/ScriptObjects/CScriptDockMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptDoorMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"

using namespace NPortalFrustum;

namespace {

// What a room needs to be drawn; false when it isn't there yet.
inline bool GetRoom(const CGameArea* area, CAreaGameLogicMP1*& logic, CSceneProxy*& scene) {
  if (area == nullptr) {
    return false;
  }
  logic = rstl::ncrc_ptr< CAreaGameLogicMP1 >(area->GameLogicMP1()).get();
  if (logic == nullptr) {
    return false;
  }
  scene = area->GetSceneProxy().get();
  return scene != nullptr;
}

const TPortalState skHidden(1 << kPS_Hidden);

} // namespace

CPortalFrustumManagerMP1::CPortalFrustumManagerMP1() : CPortalFrustumManager(32) {}

void CPortalFrustumManagerMP1::UpdateAreaPortals(CStateManager& mgr, EPortalType type) {
  const CDisplayManager& display = *mgr.DisplayManager();
  const CGameCamera& camera = *display.GetCameraManager()->GetCurrentCamera(mgr);
  const CTransform4f& xf = camera.GetPlacement().mTransform;
  const SProjectionState& projection = display.GetProjectionState();
  const CFrustumPlanes frustum = CFrustumPlanes::BuildPerspectiveFromFOV(
      xf, camera.GetVerticalFOV(), display.GetAspectRatio(), camera.GetClipNear(), camera.GetClipFar(),
      CFrustumPlanes::TPlaneMask(0xff));
  const CFrustumPlanes hidden = CFrustumPlanes::BuildPerspectiveFromFOV(
      xf, camera.GetVerticalFOV(), display.GetAspectRatio(), camera.GetClipNear(), camera.GetClipNear() + 0.01f,
      CFrustumPlanes::TPlaneMask(0xff));
  Initialize(frustum, hidden);
  switch (type) {
  case kPT_Zero: {
    TQuadDescriptions portals;
    GenerateDockPortalsFromQuad(mgr, GameLogicMP1(mgr), *mgr.AreaManager(), frustum, xf, portals);
    AssemblePortalFrustums(xf, projection, portals);
    break;
  }
  case kPT_One: {
    TBoundsDescriptions portals;
    GenerateDoorPortalsFromBounds(mgr, GameLogicMP1(mgr), *mgr.AreaManager(), frustum, xf, portals);
    AssemblePortalFrustums(xf, projection, portals);
    break;
  }
  }
}

void CPortalFrustumManagerMP1::GenerateDockPortalsFromQuad(CStateManager& mgr, CStateManagerGameLogicMP1& logic,
                                                           CGameAreaManager& areas, const CFrustumPlanes& frustum,
                                                           const CTransform4f& camera, TQuadDescriptions& portals) {
  portals.clear();
  const TQuad wholeView = GetDefaultCameraPortalQuad();
  const CGameArea* const current = areas.CurrentArea().get();
  CAreaGameLogicMP1* currentLogic;
  CSceneProxy* currentScene;
  if (!GetRoom(current, currentLogic, currentScene)) {
    return;
  }
  const CVector3f position = camera.GetTranslation();
  const uchar currentGroup = currentScene->GetGroupId();
  const TAreaId currentId = current->GetId();
  currentLogic->SetShouldRender(mgr, true);
  if (currentGroup != 0) {
    portals.push_back(SQuadDescription(currentGroup, TPortalState(), &wholeView));
  }

  for (TMP1ObjectIterator< TPlatformAndDoorMP1List > it(logic.GameObjectSmallList(kGOL_PlatformAndDoor));
       IMP1EntityBaseGOC* const object = it.Next();) {
    const CScriptDoorMP1* const door = TCastToConstPtr< CScriptDoorMP1 >(*object->GetEntityMP1());
    if (door == nullptr || door->GetAreaId() != currentId) {
      continue;
    }
    const CScriptDockMP1* const dock = TCastToConstPtr< CScriptDockMP1 >(logic.GetObjectById(door->GetDockId()));
    if (dock == nullptr) {
      continue;
    }
    CAreaGameLogicMP1* roomLogic;
    CSceneProxy* scene;
    if (!GetRoom(mgr.AreaManager()->LoadedAreaByAssetId(dock->GetConnectedAreaAssetId()).get(), roomLogic, scene)) {
      continue;
    }
    const NGameAreaMP1::EOcclusionState occlusion = roomLogic->GetOcclusionState();
    if (occlusion == NGameAreaMP1::kOS_Visible) {
      const TPortalState state = GetPortalState(position, frustum, dock->GetDockPlane(), door->GetRenderBoundsCached());
      if (IsPortalVisible(state)) {
        const TQuad* const quad = ShouldUsePortalFrustum(state) ? &dock->GetDockPlanePoints() : &wholeView;
        portals.push_back(SQuadDescription(scene->GetGroupId(), state, quad));
      } else {
        portals.push_back(SQuadDescription(scene->GetGroupId(), skHidden, &wholeView));
      }
    }
    roomLogic->SetShouldRender(mgr, occlusion == NGameAreaMP1::kOS_Visible);
  }
}

void CPortalFrustumManagerMP1::GenerateDoorPortalsFromBounds(CStateManager& mgr, CStateManagerGameLogicMP1& logic,
                                                             CGameAreaManager& areas, const CFrustumPlanes& frustum,
                                                             const CTransform4f& camera,
                                                             TBoundsDescriptions& portals) {
  portals.clear();
  const CAABox wholeView = GetDefaultCameraPortalBounds();
  const CGameArea* const current = areas.CurrentArea().get();
  CAreaGameLogicMP1* currentLogic;
  CSceneProxy* currentScene;
  if (!GetRoom(current, currentLogic, currentScene)) {
    return;
  }
  const CVector3f position = camera.GetTranslation();
  const uchar currentGroup = currentScene->GetGroupId();
  const TAreaId currentId = current->GetId();
  currentLogic->SetShouldRender(mgr, true);
  if (currentGroup != 0) {
    portals.push_back(SBoundsDescription(currentGroup, TPortalState(), wholeView));
  }

  for (TMP1ObjectIterator< TPlatformAndDoorMP1List > it(logic.GameObjectSmallList(kGOL_PlatformAndDoor));
       IMP1EntityBaseGOC* const object = it.Next();) {
    const CScriptDoorMP1* const door = TCastToConstPtr< CScriptDoorMP1 >(*object->GetEntityMP1());
    if (door == nullptr || door->GetAreaId() != currentId) {
      continue;
    }
    const CScriptDockMP1* const dock = TCastToConstPtr< CScriptDockMP1 >(logic.GetObjectById(door->GetDockId()));
    if (dock == nullptr) {
      continue;
    }
    CAreaGameLogicMP1* roomLogic;
    CSceneProxy* scene;
    if (!GetRoom(mgr.AreaManager()->LoadedAreaByAssetId(dock->GetConnectedAreaAssetId()).get(), roomLogic, scene)) {
      continue;
    }
    const NGameAreaMP1::EOcclusionState occlusion = roomLogic->GetOcclusionState();
    if (occlusion == NGameAreaMP1::kOS_Visible) {
      // The dock's plane, moved to the middle of the door.
      const CAABox& bounds = door->GetRenderBoundsCached();
      const CVector3f center = bounds.GetCenterPoint();
      const CUnitVector3f normal = dock->GetDockPlane().GetNormal();
      const TPortalState state =
          GetPortalState(position, frustum, CPlane(normal, CVector3f::Dot(center, normal)), bounds);
      const uchar group = scene->GetGroupId();
      if (IsPortalVisible(state)) {
        portals.push_back(SBoundsDescription(group, state, ShouldUsePortalFrustum(state) ? bounds : wholeView));
      } else {
        portals.push_back(SBoundsDescription(group, skHidden, wholeView));
      }
    }
    roomLogic->SetShouldRender(mgr, occlusion == NGameAreaMP1::kOS_Visible);
  }
}
