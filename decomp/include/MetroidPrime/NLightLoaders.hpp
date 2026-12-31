#pragma once

#include "Kyoto/Graphics/CLight.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/LightSceneNodeCreateData.hpp"
#include "rstl/optional_object.hpp"

class CEntityGOC;
class CGameObjectComponent;
class CStateManager;
class CVector3f;
struct SLdrDirectionalShadowMapData;
struct SLdrLightAngleAttenuation;
struct SLdrLightColors;
struct SLdrLightDistanceAttenuation;
struct SLdrLightFlags;
struct SLdrLightGobo;
struct SLdrModelLightingData;
struct SLdrPointShadowMapData;
struct SLdrSpotShadowMapData;

namespace NLightLoaders {
CLight build_light(const CGameObjectComponent& component, int type, const CVector3f& scale,
                   const SLdrLightColors& colors, float intensity, const SLdrLightDistanceAttenuation& distance,
                   const SLdrLightAngleAttenuation& angle);
bool is_runtime_light(int type);
CModelLightingData build_model_lighting_data(const SLdrModelLightingData& data);
const SLdrModelLightingData* GetLightingDataForEntity(const CStateManager& mgr, const CEntityGOC& entity);
void build_gobo_map_data(rstl::optional_object< SLightGoboCreateData >& to, const SLdrLightGobo& from);
void build_point_shadow_map_data(rstl::optional_object< SPointShadowMapData >& to, const CLight& light,
                                 const SLdrLightFlags& flags, const SLdrPointShadowMapData& from);
void build_spot_shadow_map_data(rstl::optional_object< SSpotShadowMapData >& to, const CLight& light,
                                const SLdrLightFlags& flags, const SLdrSpotShadowMapData& from);
void build_directional_shadow_map_data(rstl::optional_object< SDirectionalShadowMapData >& to, const CLight& light,
                                       const SLdrLightFlags& flags, const SLdrDirectionalShadowMapData& from);
SLightIntensity build_light_intensity(float intensity);
SLightDistanceAttenuation build_light_distance_attenuation(const CVector3f& scale,
                                                           ELightDistanceAttn type, float start, float end);
SLightAngleAttenuation build_light_angle_attenuation(float inner, float outer);
} // namespace NLightLoaders

namespace NBakedLighting {
SAtlasLookup GetBakedLightingAtlasInfo(const CGameObjectComponent& component);
} // namespace NBakedLighting
