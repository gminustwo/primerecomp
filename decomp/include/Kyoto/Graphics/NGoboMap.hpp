#pragma once

#include "Kyoto/Graphics/CLightGatherBin.hpp"
#include "Kyoto/Materials/CShadowMaterialData.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/vector.hpp"

class CAABox2i;
class CCameraSceneNode;
class CLightSceneNode;
class CMatrix4f;
class CTransform4f;

// Images that lights shine through.
namespace NGoboMap {
typedef rstl::vector< const CLightSceneNode* > TLightNodes;
typedef rstl::vector< rstl::auto_ptr< CShadowMaterialData > > TShadowData;

CTransform4f build_gobo_map_viewport_transform();
CMatrix4f build_view_to_gobo_map_spot_light_matrix(const CTransform4f& cameraToWorld, const CLightSceneNode& light);
CMatrix4f build_view_to_gobo_map_point_light_matrix(const CTransform4f& cameraToWorld, const CLightSceneNode& light);
CMatrix4f build_view_to_gobo_map_directional_light_matrix(const CTransform4f& cameraToWorld,
                                                          const CLightSceneNode& light);

rstl::auto_ptr< CShadowMaterialData > build_spot_light_gobo_map_material_data(const CAABox2i& viewport,
                                                                              const CCameraSceneNode& camera,
                                                                              const CLightSceneNode& light);
rstl::auto_ptr< CShadowMaterialData > build_point_light_gobo_map_material_data(const CAABox2i& viewport,
                                                                               const CCameraSceneNode& camera,
                                                                               const CLightSceneNode& light);
rstl::auto_ptr< CShadowMaterialData > build_directional_light_gobo_map_material_data(const CCameraSceneNode& camera,
                                                                                     const CLightSceneNode& light);

// The lights that get none are put with those that have no image.
void accumulate_spot_light_gobo_maps(const CAABox2i& viewport, const CCameraSceneNode& camera, CLightGatherBin& lights,
                                     TLightNodes& nodes, TShadowData& shadows);
void accumulate_point_light_gobo_maps(const CAABox2i& viewport, const CCameraSceneNode& camera, CLightGatherBin& lights,
                                      TLightNodes& nodes, TShadowData& shadows);
void accumulate_directional_light_gobo_maps(const CCameraSceneNode& camera, CLightGatherBin& lights, TLightNodes& nodes,
                                            TShadowData& shadows);
void accumulate_gobo_map_lights(const CAABox2i& viewport, const CCameraSceneNode& camera, CLightGatherBin& lights,
                                TLightNodes& nodes, TShadowData& shadows);
} // namespace NGoboMap
