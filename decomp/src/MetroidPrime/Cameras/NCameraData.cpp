#include "MetroidPrime/Cameras/NCameraData.hpp"

#include "MetroidPrime/CDamageInfo.hpp"
#include "MetroidPrime/CDamageResult.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/NGameArea.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/SGOComponentInfo.hpp"
#include "MetroidPrime/Components/CPathControlGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "libm.h"

namespace NCameraData {

static const CAbsAngle kDefaultFov = CAbsAngle::FromDegrees(60.f);
static const CTransform4f kDefaultTransform(-1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, -0.f, 0.f, -1.f, 10.f);

TCameraPaths get_initialized_camera_paths(CStateManager& mgr, const CGameObjectComponent& component,
                                          const NScriptMsg::EScriptLink* links) {
  TCameraPaths paths(kCPT_Count, kInvalidUniqueId);
  for (int i = 0; i < kCPT_Count; ++i) {
    if (links[i] != NScriptMsg::skNoLink) {
      const TUniqueId id = component.FindLinkedComponent(mgr.ObjectManager(), links[i],
                                                         EComponentInterfaceType(0xf0240d23));
      CPathControlGOC* path =
          CPathControlGOC::CastToPtr(mgr.ObjectManager().ComponentById(id));
      if (path != nullptr) {
        path->ConstructSplineData(mgr);
        paths[i] = id;
      }
    }
  }
  return paths;
}

void get_initialized_linked_objects(CStateManager& mgr, const CGameObjectComponent& component,
                                    const NScriptMsg::EScriptLink* links,
                                    TLinkedObjects& objects) {
  objects = TLinkedObjects(1, kInvalidUniqueId);
  if (links[0] != NScriptMsg::skNoLink) {
    objects[0] = component.FindLinkedComponent(mgr.ObjectManager(), links[0],
                                               EComponentInterfaceType(0x0be7fc29));
  }
}

CAbsAngle convert_horizontalFOV_to_verticalFOV(const CAbsAngle& fov, float aspect) {
  return CAbsAngle::FromRadians(2.f * float(atan(tanf(fov.AsRadians() * 0.5f) / aspect)));
}

CAbsAngle convert_verticalFOV_to_horizontalFOV(const CAbsAngle& fov, float aspect) {
  return CAbsAngle::FromRadians(2.f * float(atan(tanf(fov.AsRadians() * 0.5f) * aspect)));
}

float get_verticalscreensize_at_distance(const CAbsAngle& verticalFov, float distance) {
  return 2.f * (tanf(verticalFov.AsRadians() * 0.5f) * distance);
}

float get_horizontalscreensize_at_distance(const CStateManager& mgr, const CAbsAngle& verticalFov,
                                           float distance) {
  return mgr.DisplayManager()->GetAspectRatio() *
         get_verticalscreensize_at_distance(verticalFov, distance);
}

void determine_combat_screen_shake(CStateManager& mgr, const CDamageInfo& info, const CDamageResult& result) {
  if (result.mResult == CDamageResult::kR_NoEffect) {
    return;
  }
  if (info.GetDamageSource() == CDamageInfo::kDS_Unknown3) {
    CVector3f position = CVector3f::skZeroVector;
    CGameObjectComponent* const target = mgr.ObjectManager().ComponentById(result.mTargetId);
    if (target == nullptr) {
      return;
    }
    const CEntityGOC* const entity = target->EntityGOC();
    if (entity == nullptr || !entity->HasAnyFlag(0x100)) {
      return;
    }
    position = NEntityUtils::CalculateAimTargetPosition(mgr, *entity, -1, 0.f);
    mgr.DisplayManager()->CameraManager()->AddScreenShake(
        mgr, position, kSSD_AwayFromPosition, result.mResult == CDamageResult::kR_Killed ? 0.3f : 0.2f, 0.2f);
  } else {
    CGameObjectComponent* const target = mgr.ObjectManager().ComponentById(result.mTargetId);
    if (target == nullptr) {
      return;
    }
    const CEntityGOC* const entity = target->EntityGOC();
    if (entity == nullptr || !entity->IsPlayer()) {
      return;
    }
    CVector3f position = CVector3f::skZeroVector;
    CGameObjectComponent* const originator = mgr.ObjectManager().ComponentById(info.GetOriginatorId());
    if (originator != nullptr && originator->EntityGOC() != nullptr) {
      position = NEntityUtils::CalculateAimTargetPosition(mgr, *originator->EntityGOC(), -1, 0.f);
    }
    mgr.DisplayManager()->CameraManager()->AddScreenShake(mgr, position, kSSD_TowardPosition, 0.25f, 0.2f);
  }
}

CGameCamera* construct_default_camera(CStateManager& mgr) {
  const CGameCamera::TBehaviors behaviors;
  const SCameraState state(kInvalidUniqueId, kDefaultTransform, kDefaultFov, 1.f, 1000.f);
  rstl::vector< SConnection, SScriptAllocator > connections;
  SScriptLinkList links;
  const TUniqueId id = mgr.ObjectManager().AllocateUniqueId();
  SGOComponentInfo info(id, kInvalidEditorId, NGameArea::GetGlobalAreaAssetId(mgr.GetType()),
                        SGOComponentInfo::kAOC_Yes, rstl::move(connections), rstl::move(links),
                        rstl::auto_ptr< const SGOComponentProperties >());
  CGameCamera* const camera =
      NEW CGameCamera(info, state, SLdrCameraFlags(), kInvalidUniqueId, behaviors,
                      NCameraInterpolation::SInterpolationData::CreateStandardInterpolation(),
                      NCameraInterpolation::SInterpolationData::CreateStandardInterpolation(),
                      NPlayerState::kPI_First);
  mgr.ObjectManager().AddGlobalEntity(mgr, *camera);
  return camera;
}

} // namespace NCameraData
