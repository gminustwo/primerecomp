#include "Kyoto/Graphics/NGoboMap.hpp"

#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CLight.hpp"
#include "Kyoto/Graphics/CLightSceneNode.hpp"
#include "Kyoto/Graphics/NShadowMap.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Math/CAABox2i.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/vector_grow.hpp"

static inline CTransform4f BuildViewportTransform() {
  return CTransform4f(0.5f, 0.0f, 0.0f, 0.5f, 0.0f, -0.5f, 0.0f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f);
}

static inline CMatrix4f BuildPointLightMatrix(const CTransform4f& cameraToWorld, const CLight& light) {
  const CTransform4f worldToLight =
      CTransform4f::LookAt(light.GetPosition(), light.GetPosition() + light.GetDirection(), CVector3f::skUpVector,
                           0.001f)
          .GetQuickInverse();
  return CMatrix4f(worldToLight * (cameraToWorld * CGraphicsMath::GetGfxToRetroSpaceTransform()));
}

CTransform4f NGoboMap::build_gobo_map_viewport_transform() { return BuildViewportTransform(); }

CMatrix4f NGoboMap::build_view_to_gobo_map_spot_light_matrix(const CTransform4f& cameraToWorld,
                                                             const CLightSceneNode& node) {
  const CLight& light = node.GetLight();
  const CTransform4f worldToLight = node.GetTransform().GetInverse();
  const float outer = light.GetAngleAttn().mOuter.AsRadians();
  const CAbsAngle fovY = CAbsAngle::FromRadians(outer + outer);
  const float radius = light.GetInfluenceRadius();
  const CMatrix4f projection = CGraphicsMath::BuildProjectionMatrix(
      SProjectionState::BuildPerspective(fovY, 1.0f, 1.0f, radius <= 1.01f ? 1.01f : radius));
  const CTransform4f viewToLight = worldToLight * (cameraToWorld * CGraphicsMath::GetGfxToRetroSpaceTransform());
  return CMatrix4f(node.GetGoboTransform() * BuildViewportTransform()) * projection * viewToLight;
}

CMatrix4f NGoboMap::build_view_to_gobo_map_point_light_matrix(const CTransform4f& cameraToWorld,
                                                              const CLightSceneNode& node) {
  return BuildPointLightMatrix(cameraToWorld, node.GetLight());
}

CMatrix4f NGoboMap::build_view_to_gobo_map_directional_light_matrix(const CTransform4f& cameraToWorld,
                                                                    const CLightSceneNode& node) {
  const CTransform4f worldToLight =
      CTransform4f::LookAt(CVector3f::skZeroVector, node.GetLight().GetDirection(), CVector3f::skUpVector, 0.001f)
          .GetQuickInverse();
  const CTransform4f viewToLight = worldToLight * (cameraToWorld * CGraphicsMath::GetGfxToRetroSpaceTransform());
  return CMatrix4f(node.GetGoboTransform() * BuildViewportTransform() * viewToLight);
}

rstl::auto_ptr< CShadowMaterialData >
NGoboMap::build_spot_light_gobo_map_material_data(const CAABox2i& viewport, const CCameraSceneNode& camera,
                                                  const CLightSceneNode& node) {
  CShadowMaterialData_SpotLight_GoboMap* const shadow = NEW CShadowMaterialData_SpotLight_GoboMap(EMaterialDataId(0x5c));
  shadow->ScissorState() = NShadowMap::build_scissor_test(
      viewport, camera.GetProjectionState(), camera.GetCameraToWorld(), node.GetLight().GetInfluenceBounds());
  SShadowMaterialData_SpotLight_GoboMap& data = shadow->Data();
  data.mViewToGoboMap = build_view_to_gobo_map_spot_light_matrix(camera.GetCameraToWorld(), node);
  data.mTexture = node.GetGoboTexture();
  data.mRadialTransform = node.GetGoboRadialTransform();
  return rstl::auto_ptr< CShadowMaterialData >(shadow);
}

rstl::auto_ptr< CShadowMaterialData >
NGoboMap::build_point_light_gobo_map_material_data(const CAABox2i& viewport, const CCameraSceneNode& camera,
                                                   const CLightSceneNode& node) {
  CShadowMaterialData_PointLight_GoboMap* const shadow =
      NEW CShadowMaterialData_PointLight_GoboMap(EMaterialDataId(0x5c));
  shadow->ScissorState() = NShadowMap::build_scissor_test(
      viewport, camera.GetProjectionState(), camera.GetCameraToWorld(), node.GetLight().GetInfluenceSphere());
  SShadowMaterialData_PointLight_GoboMap& data = shadow->Data();
  data.mViewToGoboMap = BuildPointLightMatrix(camera.GetCameraToWorld(), node.GetLight());
  data.mTexture = node.GetGoboTexture();
  return rstl::auto_ptr< CShadowMaterialData >(shadow);
}

rstl::auto_ptr< CShadowMaterialData >
NGoboMap::build_directional_light_gobo_map_material_data(const CCameraSceneNode& camera, const CLightSceneNode& node) {
  CShadowMaterialData_DirectionalLight_GoboMap* const shadow =
      NEW CShadowMaterialData_DirectionalLight_GoboMap(EMaterialDataId(0x5c));
  SShadowMaterialData_DirectionalLight_GoboMap& data = shadow->Data();
  data.mViewToGoboMap = build_view_to_gobo_map_directional_light_matrix(camera.GetCameraToWorld(), node);
  data.mTexture = node.GetGoboTexture();
  return rstl::auto_ptr< CShadowMaterialData >(shadow);
}

void NGoboMap::accumulate_spot_light_gobo_maps(const CAABox2i& viewport, const CCameraSceneNode& camera,
                                               CLightGatherBin& lights, TLightNodes& nodes, TShadowData& shadows) {
  TLightNodes failed;
  for (const CLightSceneNode* light : lights.mGoboLights.GetSpotLights()) {
    rstl::auto_ptr< CShadowMaterialData > shadow = build_spot_light_gobo_map_material_data(viewport, camera, *light);
    if (shadow.get() == nullptr) {
      rstl::make_room(failed);
      failed.push_back(light);
    } else {
      nodes.push_back(light);
      shadows.push_back(rstl::move(shadow));
    }
  }
  for (const CLightSceneNode* light : failed) {
    lights.mGoboLights.RemoveSpotLight(*light);
    lights.mLights.InsertSpotLight(*light);
  }
}

void NGoboMap::accumulate_point_light_gobo_maps(const CAABox2i& viewport, const CCameraSceneNode& camera,
                                                CLightGatherBin& lights, TLightNodes& nodes, TShadowData& shadows) {
  TLightNodes failed;
  for (const CLightSceneNode* light : lights.mGoboLights.GetPointLights()) {
    rstl::auto_ptr< CShadowMaterialData > shadow = build_point_light_gobo_map_material_data(viewport, camera, *light);
    if (shadow.get() == nullptr) {
      rstl::make_room(failed);
      failed.push_back(light);
    } else {
      nodes.push_back(light);
      shadows.push_back(rstl::move(shadow));
    }
  }
  for (const CLightSceneNode* light : failed) {
    lights.mGoboLights.RemovePointLight(*light);
    lights.mLights.InsertPointLight(*light);
  }
}

void NGoboMap::accumulate_directional_light_gobo_maps(const CCameraSceneNode& camera, CLightGatherBin& lights,
                                                      TLightNodes& nodes, TShadowData& shadows) {
  TLightNodes failed;
  for (const CLightSceneNode* light : lights.mGoboLights.GetDirectionalLights()) {
    rstl::auto_ptr< CShadowMaterialData > shadow = build_directional_light_gobo_map_material_data(camera, *light);
    if (shadow.get() == nullptr) {
      rstl::make_room(failed);
      failed.push_back(light);
    } else {
      nodes.push_back(light);
      shadows.push_back(rstl::move(shadow));
    }
  }
  for (const CLightSceneNode* light : failed) {
    lights.mGoboLights.RemoveDirectionalLight(*light);
    lights.mLights.InsertDirectionalLight(*light);
  }
}

void NGoboMap::accumulate_gobo_map_lights(const CAABox2i& viewport, const CCameraSceneNode& camera,
                                          CLightGatherBin& lights, TLightNodes& nodes, TShadowData& shadows) {
  accumulate_spot_light_gobo_maps(viewport, camera, lights, nodes, shadows);
  accumulate_point_light_gobo_maps(viewport, camera, lights, nodes, shadows);
  accumulate_directional_light_gobo_maps(camera, lights, nodes, shadows);
}
