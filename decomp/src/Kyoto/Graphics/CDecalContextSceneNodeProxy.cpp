#include "Kyoto/Graphics/CDecalContextSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CDecalContextSceneNode.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "Kyoto/Graphics/NDecal.hpp"
#include "Kyoto/Graphics/SDecalDesc.hpp"
#include "rstl/algorithm.hpp"

typedef CTemplatedContextNodeBuilder< CDecalContextSceneNode, CDecalContextSceneNodeCreateData,
                                      CDecalContextSceneNodeData >
    CDecalContextSceneNodeBuilder;

namespace {
template < typename T >
inline void add_change(T& changes, const typename T::value_type& change) {
  const ulong count = ulong(long(changes.size()) + 1);
  if (count > ulong(long(changes.capacity()))) {
    ulong capacity = ulong(long(changes.capacity() != 0 ? changes.capacity() * 2 : 1));
    while (capacity < count) {
      capacity *= 2;
    }
    changes.reserve(capacity);
  }
  changes.push_back(change);
}

template < typename T >
inline void remove_changes(T& changes, uint decal) {
  for (typename T::iterator it = changes.begin(); it != changes.end();) {
    if (it->first == decal) {
      it = changes.erase(it);
    } else {
      ++it;
    }
  }
}
} // namespace

CDecalTransformInfo::CDecalTransformInfo(const CTransform4f& xf, const CVector3f& halfSize)
: mTransform(xf), mHalfSize(halfSize) {}

CDecalTransferData::CDecalTransferData() {}

void CDecalTransferData::Reserve(ulong count) {
  mActivations.reserve(count);
  mColors.reserve(count);
  mTransforms.reserve(count);
}

void CDecalTransferData::TransferTo(CDecalTransferData& other) {
  mActivations.swap(other.mActivations);
  mColors.swap(other.mColors);
  mTransforms.swap(other.mTransforms);
  mActivations.clear();
  mColors.clear();
  mTransforms.clear();
}

CDecalContextSceneNodeData::CDecalContextSceneNodeData() {}

CDecalContextSceneNodeData::~CDecalContextSceneNodeData() {}

CDecalContextSceneNodeProxy*
CDecalContextSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active, ushort list,
                                   const CDecalContextSceneNodeCreateData& createData) {
  const rstl::ncrc_ptr< CDecalContextSceneNodeData > data(rstl::make_ncrc_ptr< CDecalContextSceneNodeData >());
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new CDecalContextSceneNodeBuilder(createData, data));
  return new CDecalContextSceneNodeProxy(scene, builder, data, active, list);
}

CDecalContextSceneNodeProxy::CDecalContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                         const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                                         const rstl::ncrc_ptr< CDecalContextSceneNodeData >& data,
                                                         bool active, ushort list)
: CContextSceneNodeProxy(scene, builder, data, active, list)
, mDecals(NDecal::get_max_expected_decal_count())
, mDecalCount(0) {
  mTransferData.Reserve(NDecal::get_max_expected_decal_count());
}

CDecalContextSceneNodeProxy::~CDecalContextSceneNodeProxy() {}

uint CDecalContextSceneNodeProxy::AddDecal(const SDecalDesc& decal) {
  if (decal.mMaterialId == CObjectId::Invalid()) {
    return uint(-1);
  }
  const uint index = mDecals.Alloc();
  const uint handle = NDecal::build_decal_handle(index, decal.x0_ ? NDecal::kT_Geometry : NDecal::kT_Deferred);
  if (handle != uint(-1)) {
    SendMsg(CDecalContextSceneNode::BuildAddDecalMsg(handle, decal));
    ++mDecalCount;
  } else {
    mDecals.Free(index);
  }
  return handle;
}

void CDecalContextSceneNodeProxy::RemoveDecal(uint decal) {
  mDecals.Free(NDecal::handle_to_index(decal));
  remove_changes(mTransferData.mActivations, decal);
  remove_changes(mTransferData.mColors, decal);
  remove_changes(mTransferData.mTransforms, decal);
  SendMsg(CDecalContextSceneNode::BuildDeleteDecalMsg(decal));
  --mDecalCount;
}

void CDecalContextSceneNodeProxy::SetDecalActivation(uint decal, bool active) {
  if (decal != uint(-1)) {
    add_change(mTransferData.mActivations, rstl::pair< uint, bool >(decal, active));
  }
}

void CDecalContextSceneNodeProxy::SetDecalAlbedo(uint decal, const CColor4f& color) {
  if (decal != uint(-1)) {
    add_change(mTransferData.mColors, rstl::pair< uint, CColor4f >(decal, color));
  }
}

void CDecalContextSceneNodeProxy::SetDecalTransform(uint decal, const CTransform4f& xf, const CVector3f& halfSize) {
  if (decal != uint(-1)) {
    add_change(mTransferData.mTransforms,
               rstl::pair< uint, CDecalTransformInfo >(decal, CDecalTransformInfo(xf, halfSize)));
  }
}

void CDecalContextSceneNodeProxy::PushTransferData() {
  CContextSceneNodeProxy::PushTransferData();
  if (IsActive()) {
    CDecalContextSceneNodeData& data = static_cast< CDecalContextSceneNodeData& >(*mData);
    data.mTransferData.Reserve(NDecal::get_max_expected_decal_count());
    mTransferData.TransferTo(data.mTransferData);
  }
}
