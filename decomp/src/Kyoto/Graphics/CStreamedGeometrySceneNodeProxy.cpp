#include "Kyoto/Graphics/CStreamedGeometrySceneNodeProxy.hpp"

#include "Kyoto/Graphics/CStreamedGeometrySceneNode.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "rstl/reserve_by_doubling.hpp"

namespace {
// A request with more vertices than this has bounds of its own, so that only their corners are transformed.
const uint skMaxTransformedVertices = 12;

inline CAABox NoBounds() { return CAABox(CVector3f(1e12f, 1e12f, 1e12f), CVector3f(-1e12f, -1e12f, -1e12f)); }
} // namespace

CStreamedGeometrySceneNodeCreateData::CStreamedGeometrySceneNodeCreateData(const CRenderSceneNodeCreateData& data)
: CRenderSceneNodeCreateData(data) {}

SStreamedGeometryVertex::SStreamedGeometryVertex(const CVector3f& position, const CVector2f& uv, const CColor4f& color)
: mPosition(position), mUV(uv), mColor(color) {}

SStreamedGeometryDrawRequest::SStreamedGeometryDrawRequest(EPrimitive primitive, uint count, ECullMode cull,
                                                           const SBlendModeState& blend, const SDepthModeState& depth,
                                                           const CTransform4f& xf,
                                                           const rstl::optional_object< CToken >& texture)
: mVertexCount(count)
, mFirstVertex(0)
, mTextureModColor(1.f, 1.f, 1.f, 1.f)
, mLineWidth(1.f)
, mCullMode(uchar(cull))
, mPrimitive(primitive)
, mTransform(xf)
, mTextureWrapMode(ETextureWrap(1))
, mTextureFilterMode(ETextureFilter(1))
, mBlendMode(blend)
, mDepthMode(depth)
, mRequestedBy(0)
, mViewProjectionType(kVPT_Scene)
, mTexture(texture) {}

CStreamedGeometrySceneNodeData::CStreamedGeometrySceneNodeData() : mSorted(true), mBounds(NoBounds()) {}

CStreamedGeometrySceneNodeProxy::~CStreamedGeometrySceneNodeProxy() {}

CStreamedGeometrySceneNodeProxy*
CStreamedGeometrySceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene, const char* name,
                                       const CTransform4f& xf, bool active, const EDepthSort& sort) {
  typedef CTemplatedRenderSceneNodeBuilder_NoScene< CStreamedGeometrySceneNode, CStreamedGeometrySceneNodeCreateData,
                                                    CStreamedGeometrySceneNodeData >
      TBuilder;
  const rstl::ncrc_ptr< CStreamedGeometrySceneNodeData > data = rstl::make_ncrc_ptr< CStreamedGeometrySceneNodeData >();
  const CRenderSceneNodeCreateData createData(name);
  const rstl::auto_ptr< ISceneNodeBuilder > builder(
      new TBuilder(CStreamedGeometrySceneNodeCreateData(createData), data));
  return new CStreamedGeometrySceneNodeProxy(scene, builder, data, xf, active, sort);
}

void CStreamedGeometrySceneNodeProxy::BeginDrawRequest(const EPrimitive primitive, const uint count,
                                                       const ECullMode cull, const SBlendModeState& blend,
                                                       const SDepthModeState& depth, const CTransform4f& xf,
                                                       const rstl::optional_object< CToken >& texture) {
  mInRequest = true;
  rstl::reserve_by_doubling(mDrawRequests, ulong(long(mDrawRequests.size()) + 1), 1);
  mDrawRequests.emplace_back(primitive, count, cull, blend, depth, xf, texture);
  SStreamedGeometryDrawRequest& request = mDrawRequests.back();
  mVertices.reserve(uint(mVertices.size()) + count);
  request.mFirstVertex = mVertices.size();
}

void CStreamedGeometrySceneNodeProxy::EndDrawRequest() {
  const SStreamedGeometryDrawRequest& request = mDrawRequests.back();
  if (request.mVertexCount > skMaxTransformedVertices) {
    const CAABox bounds = mRequestBounds.GetTransformedAABox(request.mTransform);
    mBounds.AccumulateBounds(bounds.GetMinPoint());
    mBounds.AccumulateBounds(bounds.GetMaxPoint());
    mRequestBounds = NoBounds();
  }
  mInRequest = false;
}

void CStreamedGeometrySceneNodeProxy::AddVertex(const CVector3f& position, const CVector2f& uv,
                                                const CColor4f& color) {
  const SStreamedGeometryDrawRequest& request = mDrawRequests.back();
  if (request.mVertexCount <= skMaxTransformedVertices) {
    mBounds.AccumulateBounds(request.mTransform * position);
  } else {
    mRequestBounds.AccumulateBounds(position);
  }
  mVertices.emplace_back(position, uv, color);
}

void CStreamedGeometrySceneNodeProxy::SetViewProjectionType(SStreamedGeometryDrawRequest::EViewProjectionType type) {
  mDrawRequests.back().mViewProjectionType = type;
}

void CStreamedGeometrySceneNodeProxy::SetTextureModColor(const CColor4f& color) {
  mDrawRequests.back().mTextureModColor = color;
}

void CStreamedGeometrySceneNodeProxy::SetTextureWrapMode(ETextureWrap wrap) {
  mDrawRequests.back().mTextureWrapMode = wrap;
}

void CStreamedGeometrySceneNodeProxy::SetTextureFilterMode(ETextureFilter filter) {
  mDrawRequests.back().mTextureFilterMode = filter;
}

void CStreamedGeometrySceneNodeProxy::SetLineWidth(float width) { mDrawRequests.back().mLineWidth = width; }

CStreamedGeometrySceneNodeProxy::CStreamedGeometrySceneNodeProxy(
    const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
    const rstl::ncrc_ptr< CStreamedGeometrySceneNodeData >& data, const CTransform4f& xf, bool active,
    const EDepthSort& sort)
: CRenderSceneNodeProxy(scene, builder, data, xf, active)
, mSorted(sort == kDS_Sort1)
, mInRequest(false)
, mBounds(NoBounds())
, mRequestBounds(NoBounds()) {}

void CStreamedGeometrySceneNodeProxy::PushTransferData() {
  CRenderSceneNodeProxy::PushTransferData();
  CStreamedGeometrySceneNodeData& data = static_cast< CStreamedGeometrySceneNodeData& >(*GetSharedData());
  if (data.mActive) {
    data.mVertices.swap(mVertices);
    data.mDrawRequests.swap(mDrawRequests);
    data.mBounds = mBounds;
    data.mSorted = mSorted;
  }
  mVertices.clear();
  mDrawRequests.clear();
  mBounds = NoBounds();
}
