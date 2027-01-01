#include "Kyoto/Graphics/CRenderOctree.hpp"

#include "Kyoto/CFourCC.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

const uint CRenderOctree::SHeader::skMagic = 0x544f5241;
const uint CRenderOctree::SHeader::skVersion = 1;

static const int skChildCounts[8] = {0, 2, 2, 4, 2, 4, 4, 8};

static inline uint CountWords(uint bits) { return (bits + 31) >> 5; }

int CRenderOctree::CNode::GetNumChildren() const { return skChildCounts[mSplits]; }

bool CRenderOctree::CNode::GetNodeHasMeshes(const CRenderOctree& tree) const {
  const uint* meshes = tree.GetMeshes(mMeshes);
  for (uint i = 0; i < tree.mHeader.mWords; ++i) {
    if (meshes[i] != 0) {
      return true;
    }
  }
  return false;
}

CRenderOctree::SHeader::SHeader(uint x0, uint meshCount, uint x8, const CAABox& bounds)
: x0_(x0), mMeshCount(meshCount), x8_(x8), mBounds(bounds), mWords(CountWords(meshCount)) {}

CRenderOctree::SHeader::SHeader(CInputStream& in) {
  CFourCC magic(in);
  in.ReadInt32(); // the version
  x0_ = in.ReadInt32();
  mMeshCount = in.ReadInt32();
  x8_ = in.ReadInt32();
  mBounds = CAABox(in);
  mWords = CountWords(mMeshCount);
}

void CRenderOctree::SHeader::PutTo(COutputStream& out) const {
  out.WriteInt32(x0_);
  out.WriteInt32(mMeshCount);
  out.WriteInt32(x8_);
  mBounds.PutTo(out);
}

inline void CRenderOctree::CNode::AddMeshes(rstl::vector< uint >& visible, rstl::vector< uint >& inside,
                                            const CRenderOctree& tree, bool isInside) const {
  const uint* meshes = tree.GetMeshes(mMeshes);
  for (uint i = 0; i < tree.mHeader.mWords; ++i) {
    visible[i] |= meshes[i];
  }
  if (isInside) {
    for (uint i = 0; i < tree.mHeader.mWords; ++i) {
      inside[i] |= meshes[i];
    }
  }
}

void CRenderOctree::CNode::CheckFrustumPlanesRecursive(rstl::vector< uint >& visible, rstl::vector< uint >& inside,
                                                       const CRenderOctree& tree, const CAABox& box,
                                                       const CFrustumPlanes& planes,
                                                       const SFrustumTestIndices& indices) const {
  const CFrustumPlanes::EBoxCheck check = BoxFrustumPlanesCheck(indices, planes, box);
  if (check == CFrustumPlanes::kBC_Outside) {
    return;
  }
  const bool isInside = check == CFrustumPlanes::kBC_Inside;
  if (isInside || mSplits == 0) {
    AddMeshes(visible, inside, tree, isInside);
    return;
  }
  const int count = GetNumChildren();
  for (int i = 0; i < count; ++i) {
    const uint child = mChildren[i];
    tree.GetNode(child).CheckFrustumPlanesRecursive(visible, inside, tree, tree.mNodeBounds[child], planes, indices);
  }
}

CFrustumPlanes::EBoxCheck CRenderOctree::CNode::BoxFrustumPlanesCheck(const SFrustumTestIndices& indices,
                                                                      const CFrustumPlanes& planes,
                                                                      const CAABox& box) const {
  const float* values = reinterpret_cast< const float* >(&box);
  const uint count = planes.GetPlanes().size();
  const uint mask = planes.GetPlaneMask().GetBits();
  CFrustumPlanes::EBoxCheck result = CFrustumPlanes::kBC_Inside;
  for (uint i = 0; i < count; ++i) {
    if (((mask >> i) & 1) == 0) {
      continue;
    }
    const CPlane& plane = planes.GetPlanes()[i];
    const uchar* corners = indices.mCorners[i];
    const CVector3f& normal = plane.GetNormal();
    const CVector3f near(values[corners[0]], values[corners[1]], values[corners[2]]);
    if (CVector3f::Dot(near, normal) >= plane.GetConstant()) {
      return CFrustumPlanes::kBC_Outside;
    }
    if (result == CFrustumPlanes::kBC_Inside) {
      const CVector3f far(values[corners[3]], values[corners[4]], values[corners[5]]);
      if (CVector3f::Dot(normal, far) >= plane.GetConstant()) {
        result = CFrustumPlanes::kBC_Crossing;
      }
    }
  }
  return result;
}

void CRenderOctree::CNode::CheckFrustumPlanesRecursive(rstl::vector< uint >& visible, rstl::vector< uint >& inside,
                                                       const CRenderOctree& tree, const CAABox& box,
                                                       const CFrustumPlanes& planes,
                                                       const SFrustumTestIndices& indices,
                                                       const CVector3f& padding) const {
  const CFrustumPlanes::EBoxCheck check = BoxFrustumPlanesCheck(indices, planes, box.MakePaddedAABox(padding));
  if (check == CFrustumPlanes::kBC_Outside) {
    return;
  }
  const bool isInside = check == CFrustumPlanes::kBC_Inside;
  if (isInside || mSplits == 0) {
    AddMeshes(visible, inside, tree, isInside);
    return;
  }
  const int count = GetNumChildren();
  for (int i = 0; i < count; ++i) {
    const uint child = mChildren[i];
    tree.GetNode(child).CheckFrustumPlanesRecursive(visible, inside, tree, tree.mNodeBounds[child], planes, indices,
                                                    padding);
  }
}

void CRenderOctree::CNode::CheckBoxRecursive(rstl::vector< uint >& visible, rstl::vector< uint >& inside,
                                             const CRenderOctree& tree, const CAABox& box,
                                             const CAABox& query) const {
  if (!query.DoBoundsOverlap(box)) {
    return;
  }
  const bool isLeaf = mSplits == 0;
  const bool isInside = box.Inside(query);
  if (isLeaf || isInside) {
    AddMeshes(visible, inside, tree, isInside);
    return;
  }
  const int count = GetNumChildren();
  for (int i = 0; i < count; ++i) {
    const uint child = mChildren[i];
    tree.GetNode(child).CheckBoxRecursive(visible, inside, tree, tree.mNodeBounds[child], query);
  }
}

CRenderOctree::CRenderOctree(CInputStream& in)
: mHeader(in), mBits(in), mNodeOffsets(in), mNodes(in), mNodeBounds(in) {}

CRenderOctree::~CRenderOctree() {}

void CRenderOctree::CheckFrustumPlanes(rstl::vector< uint >& visible, rstl::vector< uint >& inside,
                                       const CFrustumPlanes& planes, const CVector3f* padding) const {
  visible.resize(mHeader.mWords);
  inside.resize(mHeader.mWords);

  SFrustumTestIndices indices;
  const uint mask = planes.GetPlaneMask().GetBits();
  for (uint i = 0; i < planes.GetPlanes().size(); ++i) {
    if (((mask >> i) & 1) == 0) {
      continue;
    }
    const CVector3f& normal = planes.GetPlanes()[i].GetNormal();
    uchar* corners = indices.mCorners[i];
    corners[0] = normal.GetX() >= 0.f ? 0 : 3;
    corners[1] = normal.GetY() >= 0.f ? 1 : 4;
    corners[2] = normal.GetZ() >= 0.f ? 2 : 5;
    corners[3] = normal.GetX() >= 0.f ? 3 : 0;
    corners[4] = normal.GetY() >= 0.f ? 4 : 1;
    corners[5] = normal.GetZ() >= 0.f ? 5 : 2;
  }

  const CNode& root = GetNode(0);
  if (padding != nullptr) {
    root.CheckFrustumPlanesRecursive(visible, inside, *this, mHeader.mBounds, planes, indices, *padding);
  } else {
    root.CheckFrustumPlanesRecursive(visible, inside, *this, mHeader.mBounds, planes, indices);
  }
}

void CRenderOctree::CheckBox(rstl::vector< uint >& visible, rstl::vector< uint >& inside, const CAABox& box) const {
  visible.resize(mHeader.mWords);
  GetNode(0).CheckBoxRecursive(visible, inside, *this, mHeader.mBounds, box);
}

bool CRenderOctree::CheckVisBit(const uint* bits, int mesh) { return (bits[mesh >> 5] >> (mesh & 31)) & 1; }
