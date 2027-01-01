#include "Kyoto/Graphics/NModelLod.hpp"

#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Math/CAABox2i.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "rstl/ncrc_ptr.hpp"

extern "C" double asin(double);
extern "C" float tanf(float);

namespace NRenderTargets {
rstl::ncrc_ptr< CGraphicsFrameBufferToken > get_content_frame_buffer();
}

namespace NModelLod {
static const uint skPixelThresholds[] = {450, 300, 150};

uint GetPixelThreshold(uint level) { return skPixelThresholds[level]; }

CPickParams::CPickParams(const CTransform4f& camera, const SProjectionState& projection, uint viewportHeight)
: mCamera(camera), mBias(0), mMinLevel(0), mDistanceScale(1.f) {
  BuildProjectivePixelThresholds(projection, viewportHeight);
  if (CGraphicsServerDevice::GetHardwareMode() == NHardwareContext::kM_Handheld) {
    mMinLevel = NRenderDebugDefaults::skLevelOfDetailMinForHandheld;
  }
}

CPickParams::~CPickParams() {}

void CPickParams::BuildProjectivePixelThresholds(const SProjectionState& projection, uint viewportHeight) {
  if (projection.mType == SProjectionState::kT_Orthographic) {
    return;
  }
  const float inverseNear = FastReciprocalF(__builtin_fmaxf(projection.mNear, 0.001f));
  const float halfHeight = (projection.mTop - projection.mBottom) * 0.5f;
  const float inverseViewportHeight = FastReciprocalF(__builtin_fmaxf(float(viewportHeight), 0.001f));
  for (const uint pixels : skPixelThresholds) {
    // Half of the angle that so many pixels take up.
    const float angle = float(asin(halfHeight * (float(pixels) * inverseViewportHeight) * inverseNear));
    const float distance = FastReciprocalF(tanf(angle));
    mDistances.push_back(distance * distance);
  }
}

CPickParams BuildParamsFromCameraAndContext(const CCameraSceneNode& camera) {
  const CGraphicsFrameBufferToken* const frameBuffer = NRenderTargets::get_content_frame_buffer().get();
  return CPickParams(camera.GetCameraToWorld(), camera.GetProjectionState(),
                     frameBuffer != nullptr ? frameBuffer->GetViewport().GetHeight() : 0);
}

CPickParams BuildParamsFromCameraAndViewport(const CCameraSceneNode& camera, const CAABox2i& viewport) {
  return CPickParams(camera.GetCameraToWorld(), camera.GetProjectionState(), viewport.GetHeight());
}

CPickParams BuildParamsFromProjectionAndViewport(const CTransform4f& camera, const SProjectionState& projection,
                                                 const CAABox2i& viewport) {
  return CPickParams(camera, projection, viewport.GetHeight());
}
} // namespace NModelLod
