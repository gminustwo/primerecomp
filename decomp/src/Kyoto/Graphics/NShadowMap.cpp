#include "Kyoto/Graphics/NShadowMap.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsTextureSampler.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Materials/CShadowMaterialData.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"

namespace NRenderDebugDefaults {
extern const uint skShadowMap_Pow2ResolutionReductionInHandheld;
}

namespace NShadowMap {

static const uint skTextureSizes[kTR_2048 + 1] = {128, 256, 512, 1024, 2048};

uint get_texture_size(ETextureResolution resolution) {
  const uint size = skTextureSizes[resolution];
  const uint reduced = size >> NRenderDebugDefaults::skShadowMap_Pow2ResolutionReductionInHandheld;
  return CGraphicsServerDevice::GetHardwareMode() == kGHM_Handheld ? reduced != 0 ? reduced : 1
                                                                   : size;
}

ETextureResolution find_texture_resolution(uint size) {
  for (int i = 0; i < kTR_2048; ++i) {
    if (get_texture_size(ETextureResolution(i + 1)) > size) {
      return ETextureResolution(i);
    }
  }
  return kTR_2048;
}

ETextureResolution calc_texture_resolution(float distance, float radius, const CAbsAngle& angle,
                                           ETextureResolution min, ETextureResolution max) {
  const float size = 2.0f * radius * CMath::FastSinR(angle.AsRadians()) / distance;
  ETextureResolution resolution = find_texture_resolution(uint(size));
  if (resolution >= max) {
    resolution = max;
  }
  return resolution > min ? resolution : min;
}

uint get_texture_mip_level(ETextureResolution resolution) { return kTR_2048 - resolution; }

float get_cascade_padding() { return 2.5f; }

uint get_cascade_count(ECascadeCount count) {
  static const uint skCounts[kCC_4 + 1] = {1, 2, 3, 4};
  return skCounts[count];
}

void resolve_spot_shadow_map_data(SSpotShadowMapData&) {}

void resolve_point_shadow_map_data(SPointShadowMapData&) {}

void resolve_directional_shadow_map_data(SDirectionalShadowMapData&) {}

CVector4f
build_point_light_shadow_proj_params(const SShadowMaterialData_PointLight_ShadowMap& data) {
  const float near = data.mProjection.mNear;
  const float far = data.mProjection.mFar;
  const float range = far - near;
  return CVector4f(near, range, 0.5f * (near + far) / range + 0.5f, near * far / range);
}

template < typename T >
static inline SScissorTestState
BuildScissorTest(const CAABox2i& viewport, const SProjectionState& projection,
                 const CTransform4f& camera, const T& object) {
  const CMatrix4f matrix = CGraphicsMath::BuildProjectionMatrix(projection);
  const CTransform4f view =
      CGraphicsMath::GetRetroToGfxSpaceTransform() * camera.GetQuickInverse();
  const CAABox2i box = CGraphicsMath::ProjectToViewportSpace(viewport, matrix, view, object);
  return box.GetWidth() > 0 && box.GetHeight() > 0 ? SScissorTestState::Enabled(box)
                                                   : SScissorTestState::Disabled();
}

SScissorTestState build_scissor_test(const CAABox2i& viewport, const SProjectionState& projection,
                                     const CTransform4f& camera, const CSphere& sphere) {
  return BuildScissorTest(viewport, projection, camera, sphere);
}

SScissorTestState build_scissor_test(const CAABox2i& viewport, const SProjectionState& projection,
                                     const CTransform4f& camera, const CAABox& box) {
  return BuildScissorTest(viewport, projection, camera, box);
}

SScissorTestState build_scissor_test(const CAABox2i& viewport, const SProjectionState& projection,
                                     const CTransform4f& camera, const CFrustumPlanes& frustum) {
  return BuildScissorTest(viewport, projection, camera, frustum);
}

ulong build_texture_handle(const CGraphicsTextureToken& texture,
                           const CGraphicsTextureSampler& sampler) {
  return CGraphicsServerDevice::GetBindlessTextureHandle(texture, sampler);
}

void insert_barrier_for_shadow_map_generation(CGraphicsDeviceContext& context) {
  context.InsertBarrier(EBarrierType(0));
}

const SBuildTextureSamplerParams skSamplerParams(
    ETextureFilter(1), ETextureMipFilter(1), ETextureWrap(4), ETextureWrap(4), ETextureWrap(0),
    ECompareFunction(4), SBuildTextureSamplerParams::skDefaultMinLOD,
    SBuildTextureSamplerParams::skDefaultMaxLOD, SBuildTextureSamplerParams::skDefaultLODBias,
    ETextureBorder(2), SBuildTextureSamplerParams::skDefaultAnisoRatio);

} // namespace NShadowMap
