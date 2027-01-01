#include "MetroidPrime/CDecalContextSceneNodeMPTProxy.hpp"

#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "MetroidPrime/CDecalContextSceneNodeMPT.hpp"

typedef CTemplatedContextNodeBuilder< CDecalContextSceneNodeMPT, CDecalContextSceneNodeCreateData,
                                      CCollisionDecalContextSceneNodeData >
    CDecalContextSceneNodeMPTBuilder;

static const uint skNumHandles = 32;

SCollisionDecalDesc::SCollisionDecalDesc(const CTransform4f& xf, const CVector3f& size, const CRelAngle& rotation,
                                         const CFixedLengthRay& ray, int storeId, const CObjectId& area,
                                         const CObjectId& material1, const CObjectId& material2, bool xa8)
: mTransform(xf)
, mSize(size)
, mRotation(rotation)
, mRay(ray)
, mStoreId(storeId)
, mArea(area)
, mMaterial1(material1)
, mMaterial2(material2)
, xa8_(xa8) {}

CCollisionDecalTransferInfo::CCollisionDecalTransferInfo(rstl::ncrc_ptr< CDecalMaterialOverride >&& override1,
                                                         rstl::ncrc_ptr< CDecalMaterialOverride >&& override2,
                                                         uint flags)
: mFlags(flags), mOverride1(rstl::move(override1)), mOverride2(rstl::move(override2)) {}

void CCollisionDecalTransferData::TransferTo(CCollisionDecalTransferData& other) {
  mItems.swap(other.mItems);
  mItems.clear();
}

CCollisionDecalContextSceneNodeData::CCollisionDecalContextSceneNodeData() : mRenderTime(0.f) {}

CCollisionDecalContextSceneNodeData::~CCollisionDecalContextSceneNodeData() {}

CDecalContextSceneNodeMPTProxy*
CDecalContextSceneNodeMPTProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active, ushort list,
                                      const CDecalContextSceneNodeCreateData& createData) {
  const rstl::ncrc_ptr< CCollisionDecalContextSceneNodeData > data(
      rstl::make_ncrc_ptr< CCollisionDecalContextSceneNodeData >());
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new CDecalContextSceneNodeMPTBuilder(createData, data));
  return new CDecalContextSceneNodeMPTProxy(scene, builder, data, active, list);
}

CDecalContextSceneNodeMPTProxy::CDecalContextSceneNodeMPTProxy(
    const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
    const rstl::ncrc_ptr< CCollisionDecalContextSceneNodeData >& data, bool active, ushort list)
: CContextSceneNodeProxy(scene, builder, data, active, list)
, x68_(skNumHandles)
, mDecals(skNumHandles)
, mRenderTime(0.f) {}

CDecalContextSceneNodeMPTProxy::~CDecalContextSceneNodeMPTProxy() {}

uint CDecalContextSceneNodeMPTProxy::AddCollisionDecal(const SCollisionDecalDesc& desc) {
  const uint decal = mDecals.Alloc();
  SendMsg(CDecalContextSceneNodeMPT::BuildAddCollisionDecalMsg(decal, desc));
  return decal;
}

void CDecalContextSceneNodeMPTProxy::RemoveCollisionDecal(uint decal) {
  mDecals.Free(decal);
  mTransferData.Remove(decal);
  SendMsg(CDecalContextSceneNodeMPT::BuildDeleteCollisionDecalMsg(decal));
}

void CDecalContextSceneNodeMPTProxy::SetCollisionDecalData(uint decal, const CCollisionDecalTransferInfo& info) {
  if (decal != uint(-1)) {
    mTransferData.Add(decal, info);
  }
}

void CDecalContextSceneNodeMPTProxy::PushTransferData() {
  CContextSceneNodeProxy::PushTransferData();
  if (IsActive()) {
    CCollisionDecalContextSceneNodeData& data = static_cast< CCollisionDecalContextSceneNodeData& >(*mData);
    mRenderTime = data.mRenderTime;
    mTransferData.TransferTo(data.mTransferData);
  }
}
