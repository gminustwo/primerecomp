#include "MetroidPrime/NGameWaterUtilities.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CWaterRenderVolumeGOC.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWaterMaterialData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWaterRenderVolume.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWaterWaveParams.hpp"

namespace NGameWaterUtilities {

// Calls it with each volume until it says that it is enough. The name is a guess.
template < typename TFunction >
[[gnu::always_inline]] static inline void ForEachWaterRenderVolume(const CStateManager& mgr, TFunction function) {
  const TGameObjectSmallLists& lists =
      mgr.GetObjectManager().GetGameObjectSmallList(NGameObjectList::kSL_WaterRenderVolumes);
  for (const rstl::ncrc_ptr< IGameObjectSmallList >& list : lists) {
    if (list.get() == nullptr) {
      continue;
    }
    for (const CWaterRenderVolumeGOC* volume =
             static_cast< const TWaterRenderVolumeList& >(*list).GetObjects().first();
         volume != nullptr; volume = volume->mLinkWaterRenderVolume.mNext) {
      if (function(*volume)) {
        return;
      }
    }
  }
}

SWaterialMaterialCreateData get_material_create_data(const SLdrWaterMaterialData& material,
                                                     const SLdrWaterWaveParams& wave0,
                                                     const SLdrWaterWaveParams& wave1) {
  SWaterialMaterialCreateData data;
  const float angle0 = wave0.x0_ * 0.017453292f;
  const float angle1 = wave1.x0_ * 0.017453292f;
  const float cos0 = CMath::FastCosR(angle0);
  const CVector2f direction0(cos0, CMath::FastSinR(angle0));
  const float cos1 = CMath::FastCosR(angle1);
  const CVector2f direction1(cos1, CMath::FastSinR(angle1));
  data.mWaves[0] = SWaterSceneNodeWaveParams(direction0, wave0.x4_, wave0.x8_, wave0.xc_, wave0.x10_);
  data.mWaves[1] = SWaterSceneNodeWaveParams(direction1, wave1.x4_, wave1.x8_, wave1.xc_, wave1.x10_);
  data.mColor = material.x0_;
  data.x60_ = material.xf0_;
  data.mRoughness = material.xf4_;
  data.mNormalMap.mTexture = material.mWaterNormalMap.x0_;
  data.mNormalMap.mVelocity =
      CVector2f(__builtin_bit_cast(float, material.mWaterNormalMap.mWaterDirection.x0_), // read as integers
                __builtin_bit_cast(float, material.mWaterNormalMap.mWaterDirection.x4_));
  data.mNormalMap.x18_ = material.mWaterNormalMap.x18_;
  data.mNormalMap.mScale = material.mWaterNormalMap.x1c_;
  data.mFogColor = material.mWaterFog.x0_;
  data.mFogDistance = material.mWaterFog.x10_;
  data.x7c_ = material.xf8_;
  data.x80_ = material.xfc_;
  data.x84_ = material.x100_;
  data.mProjectedLightmap = material.mWaterProjectedLightmapData.x0_;
  const SLdrWaterRainDropRippleData& ripples = material.mWaterRainDropRippleData;
  data.mRainDropRippleNoise = ripples.x0_;
  data.mRainDrops.x8_ = ripples.x10_;
  data.mRainDrops.xc_ = ripples.x14_;
  data.mRainDrops.x10_ = CVector2f(ripples.x18_, ripples.x1c_);
  data.mRainDrops.x18_ = ripples.x20_;
  data.mRainDrops.x1c_ = ripples.x24_;
  data.mRainDrops.x20_ = CVector2f(ripples.x28_, ripples.x2c_);
  data.mRainDrops.x28_ = CVector2f(ripples.x30_, ripples.x34_);
  const SLdrWaterFlow& flow = material.mWaterFlow;
  data.mFlowMap = flow.x0_;
  data.xe8_ = CVector2f(flow.x38_, flow.x3c_);
  data.xf0_ = flow.x40_;
  data.xf4_ = flow.x44_;
  data.mFlowStrength = flow.x48_;
  data.mFlowForce = flow.x4c_;
  data.mFlowStepsPerSecond = flow.x50_;
  data.mFlowUpdateDistances = CVector3f(flow.x54_, flow.x5c_, flow.x58_);
  return data;
}

const CWaterRenderVolumeGOC* get_intersecting_water_volume(const CStateManager& mgr, const CAABox& bounds) {
  const CWaterRenderVolumeGOC* found = nullptr;
  ForEachWaterRenderVolume(mgr, [&](const CWaterRenderVolumeGOC& volume) {
    if (bounds.DoBoundsOverlap(volume.GetVolumeBounds())) {
      found = &volume;
      return true;
    }
    return false;
  });
  return found;
}

const CWaterRenderVolumeGOC* get_intersecting_water_curtain(const CStateManager& mgr, const CAABox& bounds) {
  const CWaterRenderVolumeGOC* found = nullptr;
  ForEachWaterRenderVolume(mgr, [&](const CWaterRenderVolumeGOC& volume) {
    const rstl::optional_object< CAABox > curtain = volume.GetCurtainBounds();
    if (curtain.valid() && curtain->DoBoundsOverlapXY(bounds)) {
      found = &volume;
      return true;
    }
    return false;
  });
  return found;
}

bool get_water_info_eval_proxy(const void* mgr, const CVector3f& position, CVector3f& surface, CColor4f16& color) {
  if (mgr == nullptr) {
    return false;
  }
  const CWaterRenderVolumeGOC* nearest = nullptr;
  float distance = 3.4028235e38f;
  float height = 0.f;
  ForEachWaterRenderVolume(*static_cast< const CStateManager* >(mgr), [&](const CWaterRenderVolumeGOC& volume) {
    if (!volume.IsReallyActive()) {
      return false;
    }
    const rstl::optional_object< CAABox > bounds = volume.GetSurfaceBounds();
    if (!bounds.valid() || position.GetX() < bounds->GetMinPoint().GetX() ||
        position.GetX() > bounds->GetMaxPoint().GetX()) {
      return false;
    }
    const float y = bounds->GetMaxPoint().GetY();
    const float toSurface = __builtin_fabsf(y - position.GetY());
    if (toSurface < distance) {
      distance = toSurface;
      height = y;
      nearest = &volume;
    }
    return false;
  });
  if (nearest == nullptr) {
    return false;
  }
  surface = CVector3f(position.GetX(), height, position.GetZ());
  color = CColor4f16::FromColor4f(nearest->Properties< SLdrWaterRenderVolume >().mWaterMaterialData.x0_);
  return true;
}

} // namespace NGameWaterUtilities
