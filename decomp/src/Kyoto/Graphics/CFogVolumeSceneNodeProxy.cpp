#include "Kyoto/Graphics/CFogVolumeSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CFogVolumeSceneNode.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "rstl/auto_ptr.hpp"

CFogVolumeSceneNodeCreateData::CFogVolumeSceneNodeCreateData(
    const CRenderSceneNodeCreateData& base, IObjectStore* store, const CObjectId& model, const CObjectId& area,
    const CColor4f& color, float colorIntensity, const CMayaSpline& density, const CObjectId& texture,
    const CVector3f& textureScale, const CVector3f& textureVelocity, float fresnelStart, float fresnelEnd,
    TVolumeFlags flags)
: mBase(base)
, mStore(store)
, mModel(model)
, mArea(area)
, mColor(color)
, mColorIntensity(colorIntensity)
, mDensity(density)
, mTexture(texture)
, mTextureScale(textureScale)
, mTextureVelocity(textureVelocity)
, mFresnelStart(fresnelStart)
, mFresnelEnd(fresnelEnd)
, mFlags(flags) {}

CFogVolumeSceneNodeData::CFogVolumeSceneNodeData() : mFogColor(1.f, 1.f, 1.f, 1.f), mFogColorIntensity(1.f) {}

SFogDensitySplineBlendParams::SFogDensitySplineBlendParams(const CMayaSpline& from, const CMayaSpline& to, float blend)
: mFrom(from), mTo(to), mBlend(blend) {}

CFogVolumeSceneNodeProxy* CFogVolumeSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                          const CFogVolumeSceneNodeCreateData& createData,
                                                          const CTransform4f& xf, bool active) {
  typedef CTemplatedRenderSceneNodeBuilder< CFogVolumeSceneNode, CFogVolumeSceneNodeCreateData,
                                            CFogVolumeSceneNodeData >
      TBuilder;
  const rstl::ncrc_ptr< CFogVolumeSceneNodeData > data(new CFogVolumeSceneNodeData());
  data->mFogColor = createData.mColor;
  data->mFogColorIntensity = createData.mColorIntensity;
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  return new CFogVolumeSceneNodeProxy(scene, builder, data, xf, active);
}

CFogVolumeSceneNodeProxy::~CFogVolumeSceneNodeProxy() {}

void CFogVolumeSceneNodeProxy::SetFogColor(const CColor4f& color) { mFogColor = color; }

void CFogVolumeSceneNodeProxy::SetFogColorIntensity(float intensity) { mFogColorIntensity = intensity; }

void CFogVolumeSceneNodeProxy::DoDensitySplineBlend(const SFogDensitySplineBlendParams& params) {
  SendMsg(CFogVolumeSceneNode::BuildBlendDensitySplineMsg(params));
}

CFogVolumeSceneNodeProxy::CFogVolumeSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                   const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                                   const rstl::ncrc_ptr< CFogVolumeSceneNodeData >& data,
                                                   const CTransform4f& xf, bool active)
: CRenderSceneNodeProxy(scene, builder, data, xf, active)
, mFogColor(data->mFogColor)
, mFogColorIntensity(data->mFogColorIntensity) {}

void CFogVolumeSceneNodeProxy::PushTransferData() {
  CRenderSceneNodeProxy::PushTransferData();
  CFogVolumeSceneNodeData* const data = static_cast< CFogVolumeSceneNodeData* >(GetSharedData());
  data->mFogColor = mFogColor;
  data->mFogColorIntensity = mFogColorIntensity;
}
