#include "Kyoto/Graphics/CSceneRenderQuery.hpp"

#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "rstl/reserve_by_doubling.hpp"

CSceneRenderQuery::CSceneRenderQuery() : mMeshDrawFilter(CMeshDrawFilter::MakePassAll()) {}

CSceneRenderQuery::CSceneRenderQuery(const CFrustumPlanes& frustum)
: mFrustum(frustum), mMeshDrawFilter(CMeshDrawFilter::MakePassAll()) {}

void CSceneRenderQuery::SetFrustum(const CFrustumPlanes& frustum) { mFrustum = frustum; }

void CSceneRenderQuery::SetFrustums(rstl::memory_array< const uchar > groups,
                                    rstl::memory_array< const CFrustumPlanes > frustums) {
  mGroups = groups;
  mFrustums = frustums;
}

void CSceneRenderQuery::SetDrawFilter(const CDrawFilter& filter) { mDrawFilter = filter; }

void CSceneRenderQuery::SetMeshDrawFilter(const CMeshDrawFilter& filter) { mMeshDrawFilter = filter; }

bool CSceneRenderQuery::BoxCheck(const CAABox& box, uint group) const {
  return GetGroupFrustum(group).BoxInFrustumPlanes(box);
}

const CFrustumPlanes& CSceneRenderQuery::GetFrustum(uint group) const { return GetGroupFrustum(group); }

bool CSceneRenderQuery::SphereCheck(const CSphere& sphere, uint group) const {
  return GetGroupFrustum(group).SphereInFrustumPlanes(sphere);
}

bool CSceneRenderQuery::DrawFilterCheck(TDrawFlags flags) const {
  return !mDrawFilter.valid() || mDrawFilter->Passes(flags);
}

bool CSceneRenderQuery::MeshDrawFilterCheck(TMeshFlags flags) const { return mMeshDrawFilter.Passes(flags); }

const CMeshDrawFilter& CSceneRenderQuery::GetMeshDrawFilter() const { return mMeshDrawFilter; }

CMeshDrawFilter& CSceneRenderQuery::MeshDrawFilter() { return mMeshDrawFilter; }

bool CSceneRenderQuery::IsVisible(const CAABox& box, uint group) const {
  return GetGroupFrustum(group).BoxInFrustumPlanes(box);
}

bool CSceneRenderQuery::IsVisible(const CSphere& sphere, uint group) const {
  return GetGroupFrustum(group).SphereInFrustumPlanes(sphere);
}

void CSceneRenderQuery::CheckVisibleRange(const CAABox* boxes, uchar* bits, uint count,
                                          const CFrustumPlanes& frustum) const {
  const uint bytes = count / 8;
  for (uint i = 0; i < bytes; ++i, boxes += 8) {
    uint visible = frustum.BoxInFrustumPlanes(boxes[0]) ? 1 : 0;
    visible |= frustum.BoxInFrustumPlanes(boxes[1]) ? 2 : 0;
    visible |= frustum.BoxInFrustumPlanes(boxes[2]) ? 4 : 0;
    visible |= frustum.BoxInFrustumPlanes(boxes[3]) ? 8 : 0;
    visible |= frustum.BoxInFrustumPlanes(boxes[4]) ? 0x10 : 0;
    visible |= frustum.BoxInFrustumPlanes(boxes[5]) ? 0x20 : 0;
    visible |= frustum.BoxInFrustumPlanes(boxes[6]) ? 0x40 : 0;
    visible |= frustum.BoxInFrustumPlanes(boxes[7]) ? 0x80 : 0;
    bits[i] = uchar(visible);
  }
  const uint done = bytes * 8;
  if (done < count) {
    uint visible = 0;
    for (uint i = 0; i < count - done; ++i, ++boxes) {
      visible |= frustum.BoxInFrustumPlanes(*boxes) ? 1u << i : 0;
    }
    bits[bytes] = uchar(visible);
  }
}

CSceneRenderQueryResult::CSceneRenderQueryResult() {}

CSceneRenderQueryResult::~CSceneRenderQueryResult() {}

void CSceneRenderQueryResult::Add(CRenderSceneNode* node) {
  rstl::reserve_by_doubling(mNodes, ulong(long(mNodes.size()) + 1), 1);
  mNodes.push_back(node);
}

void CSceneRenderQueryResult::ReserveBack(ulong count) { mNodes.reserve(ulong(long(mNodes.size())) + count); }

void CSceneRenderQueryResult::AccumulateBounds(CAABox& bounds) {
  for (CRenderSceneNode* node : mNodes) {
    const CAABox& box = node->GetBounds();
    bounds.AccumulateBounds(box.GetMinPoint());
    bounds.AccumulateBounds(box.GetMaxPoint());
  }
}

void CSceneRenderQueryResult::AccumulateBounds(const CTransform4f& xf, CAABox& bounds) {
  for (CRenderSceneNode* node : mNodes) {
    const CAABox box = node->GetBounds().GetTransformedAABox(xf);
    bounds.AccumulateBounds(box.GetMinPoint());
    bounds.AccumulateBounds(box.GetMaxPoint());
  }
}
