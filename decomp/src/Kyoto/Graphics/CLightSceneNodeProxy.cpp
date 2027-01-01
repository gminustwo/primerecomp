#include "Kyoto/Graphics/CLightSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CSceneProxy.hpp"

CLightSceneNodeData::CLightSceneNodeData()
: mChanged(true)
, mActive(false)
, mListId(0)
, mLight(CLight::CreateInvalidLight())
, mTransform(CTransform4f::skIdentity)
, xd8_(false)
, mGroupId(0) {}

CLightSceneNodeData::CLightSceneNodeData(const CLight& light, bool active)
: mChanged(true)
, mActive(active)
, mListId(0)
, mLight(light)
, mTransform(CTransform4f::skIdentity)
, xd8_(false)
, mGroupId(0) {}

CLightSceneNodeProxy::~CLightSceneNodeProxy() {}

CLightSceneNodeProxy* CLightSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                  const CLightSceneNodeCreateData& createData, const CLight& light,
                                                  const CTransform4f& xf, bool active) {
  rstl::ncrc_ptr< CLightSceneNodeData > data = rstl::make_ncrc_ptr< CLightSceneNodeData >();
  rstl::auto_ptr< ISceneNodeBuilder > builder(new CLightSceneNodeBuilder(createData, data));
  return new CLightSceneNodeProxy(scene, builder, data, xf, CLightSceneNodeData(light, active));
}

void CLightSceneNodeProxy::SetLightColors(const SLightColors& colors) {
  mOwn.mChanged = true;
  mOwn.mLight.SetColors(colors);
}

void CLightSceneNodeProxy::SetTranslation(const CVector3f& translation) {
  if (translation == mOwn.mTransform.GetTranslation()) {
    return;
  }
  mOwn.mChanged = true;
  mOwn.mTransform.SetTranslation(translation);
  UpdateLightFromTransform(mOwn.mTransform);
}

void CLightSceneNodeProxy::UpdateLightFromTransform(const CTransform4f& xf) {
  mOwn.mChanged = true;
  switch (mOwn.mLight.GetType()) {
  case kLT_Point:
  case kLT_Spot:
    mOwn.mLight.SetPosition(xf.GetTranslation());
    // on purpose, even for points
  case kLT_Directional:
    mOwn.mLight.SetDirection(xf.GetColumn(2).AsNormalizedOrZero());
    break;
  default:
    break;
  }
}

void CLightSceneNodeProxy::SetTransform(const CTransform4f& xf) {
  if (xf == mOwn.mTransform) {
    return;
  }
  mOwn.mChanged = true;
  mOwn.mTransform = xf;
  UpdateLightFromTransform(xf);
}

CLightSceneNodeProxy::CLightSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                           const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                           const rstl::ncrc_ptr< CLightSceneNodeData >& data, const CTransform4f& xf,
                                           const CLightSceneNodeData& initial)
: CSceneNodeProxy(scene, builder, initial.mActive), mData(data), mOwn(initial) {
  mOwn.mTransform = xf;
  mOwn.mGroupId = GetSceneGroupId();
  UpdateLightFromTransform(xf);
}

void CLightSceneNodeProxy::PushTransferData() {
  const bool active = IsSceneActive() && IsActive();
  if (mOwn.mActive != active) {
    mOwn.mActive = active;
    mOwn.mChanged = true;
  }
  if (mOwn.mChanged) {
    *mData = mOwn;
    mOwn.mChanged = false;
  }
}
