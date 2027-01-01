#include "Kyoto/Graphics/CVolumetricFogSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/NVolumetricFog.hpp"
#include "libm.h"
#include "rstl/auto_ptr.hpp"

CVolumetricFogSceneNodeProxy* CVolumetricFogSceneNodeProxy::spInstance;

SVolumetricFogDynamicData::SVolumetricFogDynamicData()
: mDistance(0.f)
, x4_(0.f)
, x8_(0.f)
, xc_(0.f)
, mDensity(0.f)
, mFadeScale(0.f)
, mFadeOffset(1.f)
, mTime(0.f)
, x20_(0.f)
, x24_(0.f)
, x28_(65535.f)
, mWind(0.f, 0.f, 0.f)
, mColor(1.f, 1.f, 1.f, 1.f)
, mLightColor(1.f, 1.f, 1.f, 1.f)
, mIgnoreProbes(false)
, mAttenuation() {}

SVolumetricFogCreateState::SVolumetricFogCreateState() : mPriority(1.f), mGroupId(0) {}

SVolumetricFogRegionState::SVolumetricFogRegionState()
: mTransform(CTransform4f::skIdentity)
, mScale(1.f, 1.f, 1.f)
, x3c_(0.f, 0.f, 0.f)
, mBounds(CAABox::skInvertedBox)
, x60_(1.f)
, mActive(false) {}

CVolumetricFogSceneNodeCreateData::CVolumetricFogSceneNodeCreateData(const char* name)
: CRenderSceneNodeCreateData(name) {}

float NVolumetricFog::distance_from_rasterized_spline_index(uint index, float distance) {
  const float part = float(index) * (1.f / float(SVolumetricFogDynamicData::kNumAttenuations - 1));
  return part * part * distance;
}

void NVolumetricFog::init_dyn_data(SVolumetricFogDynamicData& data, float f1, float f2, float f3, float f4, float f5,
                                   const CVector3f& wind, const CColor4f& color, const CColor4f& lightColor, float f6,
                                   bool ignoreProbes, float distance, float visibility, const CMayaSpline& attenuation,
                                   bool fade, float fadeStart, float fadeEnd) {
  data.x4_ = f1;
  data.x8_ = f2;
  data.xc_ = f3;
  data.x20_ = f4;
  data.x24_ = f5;
  data.mWind = wind;
  data.mColor = color;
  data.mLightColor = lightColor;
  data.x28_ = f6;
  data.mIgnoreProbes = ignoreProbes;
  data.mDensity = CVolumetricFogSceneNodeProxy::CalculateDensityForParams(distance, visibility);
  data.mDistance = distance;
  for (uint i = 0; i < SVolumetricFogDynamicData::kNumAttenuations; ++i) {
    data.mAttenuation[i] = attenuation.EvaluateAt(distance_from_rasterized_spline_index(i, distance), nullptr);
  }
  if (fade) {
    const float length = fadeEnd - fadeStart;
    const float scale = FastReciprocalF(__builtin_fabsf(length) < 0.00001f ? 0.001f : length);
    data.mFadeScale = -scale;
    data.mFadeOffset = fadeStart * scale + 1.f;
  } else {
    data.mFadeScale = 0.f;
    data.mFadeOffset = 1.f;
  }
}

// So that only that much is seen through all of the fog.
float CVolumetricFogSceneNodeProxy::CalculateDensityForParams(float distance, float visibility) {
  return -logf(visibility) * FastReciprocalF(distance);
}

CVolumetricFogSceneNodeProxy* CVolumetricFogSceneNodeProxy::Build(
    const rstl::ncrc_ptr< CSceneProxy >& scene, const CVolumetricFogSceneNodeCreateData& createData,
    const SVolumetricFogDynamicData& dynamicData, bool active) {
  typedef CTemplatedRenderSceneNodeBuilder< CVolumetricFogSceneNode, CVolumetricFogSceneNodeCreateData,
                                            CVolumetricFogSceneNodeData >
      TBuilder;

  const rstl::ncrc_ptr< CVolumetricFogSceneNodeData > data = rstl::make_ncrc_ptr< CVolumetricFogSceneNodeData >();
  data->mDynamicData = dynamicData;
  rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  return new CVolumetricFogSceneNodeProxy(scene, builder, createData, data, active);
}

CVolumetricFogSceneNodeProxy::~CVolumetricFogSceneNodeProxy() {
  if (spInstance == this) {
    spInstance = nullptr;
  }
}

uint CVolumetricFogSceneNodeProxy::AddRegion(const SVolumetricFogCreateState& createState,
                                             const SVolumetricFogRegionState& state) {
  const uint handle = mHandles->Alloc();
  SendMsg(CVolumetricFogSceneNode::BuildAddRegionMsg(handle, createState, state));
  return handle;
}

void CVolumetricFogSceneNodeProxy::AddRegionForHandle(uint handle, const SVolumetricFogCreateState& createState,
                                                      const SVolumetricFogRegionState& state) {
  SendMsg(CVolumetricFogSceneNode::BuildAddRegionMsg(handle, createState, state));
}

void CVolumetricFogSceneNodeProxy::RemoveRegion(uint handle) {
  mHandles->Free(handle);
  SendMsg(CVolumetricFogSceneNode::BuildRemoveRegionMsg(handle));
}

void CVolumetricFogSceneNodeProxy::ChangeRegion(uint handle, const SVolumetricFogRegionState& state) {
  SendMsg(CVolumetricFogSceneNode::BuildChangeRegionStateMsg(handle, state));
}

CVolumetricFogSceneNodeProxy::CVolumetricFogSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                           const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                                           const CVolumetricFogSceneNodeCreateData&,
                                                           const rstl::ncrc_ptr< CVolumetricFogSceneNodeData >& data,
                                                           bool active)
: CRenderSceneNodeProxy(scene, builder, data, CTransform4f::skIdentity, active)
, mDynamicData(data->mDynamicData)
, mHandles(NEW CHandleIndexer(32)) {
  if (spInstance == nullptr) {
    spInstance = this;
  }
}

void CVolumetricFogSceneNodeProxy::PushTransferData() {
  CRenderSceneNodeProxy::PushTransferData();
  if (IsActive()) {
    static_cast< CVolumetricFogSceneNodeData* >(GetSharedData())->mDynamicData = mDynamicData;
  }
}
