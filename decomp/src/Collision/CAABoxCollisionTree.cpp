#include "Collision/CAABoxCollisionTree.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/NAssetTypesList.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "Simd.hpp"
#include "rstl/reserve_by_doubling.hpp"

CAABoxCollisionTree::CTreeNode::CTreeNode(CInputStream& in)
: mBox(in), mFirst(in.ReadInt32()), mEnd(in.ReadInt32()), mType(ETreeNodeType(in.ReadUint8())) {
  in.ReadUint8();
  in.ReadUint8();
  in.ReadUint8();
}

CAABoxCollisionTree::CTreeNode::CTreeNode(ETreeNodeType type, int first, int end, const CAABox& box)
: mBox(box), mFirst(first), mEnd(end), mType(type) {}

uint CAABoxCollisionTree::CurrentVersion() {
  return NAssetTypesList::query_asset_type_info_by_type(ResType())->mVersion;
}

uint CAABoxCollisionTree::ResType() { return 'CLSN'; }

CAABoxCollisionTree::CAABoxCollisionTree(CInputStream& in, long length) {
  const size_t end = in.GetReadPosition() + length;
  while (in.GetReadPosition() < end) {
    const CChunkDescriptor chunk(in);
    const size_t start = in.GetReadPosition();
    switch (__builtin_bswap32(chunk.GetType().GetValue())) {
    case 'VERT':
      mVertices.push_back(in, rstl::false_type());
      break;
    case 'TRIS':
      mTriangles.push_back(in, rstl::false_type());
      break;
    case 'TREE':
      mNodes.push_back(in, rstl::false_type());
      break;
    case 'MTRL':
      mMaterials.push_back(in, rstl::false_type());
      break;
    }
    // Backward by what is left: the sign is the game's.
    in.SkipAhead(in.GetReadPosition() - start - chunk.GetSize());
  }
}

CAABoxCollisionTree::CAABoxCollisionTree(rstl::vector< CVector3f >& vertices,
                                         rstl::vector< CIndexedTriangle >& triangles,
                                         rstl::vector< CTreeNode >& nodes,
                                         rstl::vector< CCollisionMaterial >& materials) {
  mVertices.swap(vertices);
  mTriangles.swap(triangles);
  mNodes.swap(nodes);
  mMaterials.swap(materials);
}

CAABoxCollisionTree::~CAABoxCollisionTree() {}

void CAABoxCollisionTree::UpdateStaticPhysics(rstl::vector< CVector3f >& vertices,
                                              rstl::vector< CIndexedTriangle >& triangles,
                                              rstl::vector< CTreeNode >& nodes,
                                              rstl::vector< CCollisionMaterial >& materials) {
  mVertices = rstl::move(vertices);
  mTriangles = rstl::move(triangles);
  mNodes = rstl::move(nodes);
  mMaterials = rstl::move(materials);
}

CCollisionTriangle CAABoxCollisionTree::GetTriangle(int index) const {
  const CIndexedTriangle& triangle = mTriangles[index];
  return CCollisionTriangle(mVertices[triangle.GetVertexA()], mVertices[triangle.GetVertexB()],
                            mVertices[triangle.GetVertexC()], mMaterials[triangle.GetMaterialIndex()]);
}

// CTransform4f's product, except that it multiplies with fmulx: 0 times infinity is 2. The names are guesses.
struct SPointTransform {
  inline explicit SPointTransform(const CTransform4f& xf) {
    const float32x4_t row0 = vld1q_f32(xf.GetRowPtr(0));
    const float32x4_t row1 = vld1q_f32(xf.GetRowPtr(1));
    const float32x4_t row2 = vld1q_f32(xf.GetRowPtr(2));
    const float32x4_t row3 = vdupq_n_f32(0.f);
    const float32x4_t low02 = vzip1q_f32(row0, row2);
    const float32x4_t low13 = vzip1q_f32(row1, row3);
    const float32x4_t high02 = vzip2q_f32(row0, row2);
    const float32x4_t high13 = vzip2q_f32(row1, row3);
    mColumns[0] = vzip1q_f32(low02, low13);
    mColumns[1] = vzip2q_f32(low02, low13);
    mColumns[2] = vzip1q_f32(high02, high13);
    mColumns[3] = vzip2q_f32(high02, high13);
  }
  inline CVector3f operator*(const CVector3f& v) const {
    float32x4_t sum = vmulxq_lane_f32(mColumns[0], vdup_n_f32(v.GetX()), 0);
    sum = vfmaq_n_f32(sum, mColumns[1], v.GetY());
    sum = vfmaq_n_f32(sum, mColumns[2], v.GetZ());
    sum = vaddq_f32(mColumns[3], sum);
    return CVector3f(vgetq_lane_f32(sum, 0), vgetq_lane_f32(sum, 1), vgetq_lane_f32(sum, 2));
  }

  float32x4_t mColumns[4];
};

CCollisionTriangle CAABoxCollisionTree::GetTriangle(int index, const CTransform4f& xf) const {
  const CIndexedTriangle& triangle = mTriangles[index];
  const SPointTransform transform(xf);
  return CCollisionTriangle(transform * mVertices[triangle.GetVertexA()], transform * mVertices[triangle.GetVertexB()],
                            transform * mVertices[triangle.GetVertexC()], mMaterials[triangle.GetMaterialIndex()]);
}

static bool FindContainingLeaves(const CVector3f& point, const CAABoxCollisionTree& tree, int index,
                                 rstl::vector< int >& leaves) {
  const CAABoxCollisionTree::CTreeNode& node = tree.GetNode(index);
  bool found = false;
  if (node.GetType() == CAABoxCollisionTree::kTNT_Branch) {
    if (node.GetBox().PointInside(point)) {
      for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
        found |= FindContainingLeaves(point, tree, i, leaves);
      }
    }
  } else if (node.GetType() == CAABoxCollisionTree::kTNT_Leaf) {
    if (node.GetBox().PointInside(point)) {
      rstl::reserve_by_doubling(leaves, ulong(long(leaves.size()) + 1), 1);
      leaves.push_back(index);
      found = true;
    }
  }
  return found;
}

bool CAABoxCollisionTree::FindContainingLeaves(const CVector3f& point, rstl::vector< int >& leaves) const {
  return ::FindContainingLeaves(point, *this, 0, leaves);
}

int CAABoxCollisionTree::GetVertexCount() const { return mVertices.size(); }

const CVector3f& CAABoxCollisionTree::GetVertex(int index) const { return mVertices[index]; }

int CAABoxCollisionTree::GetTriangleCount() const { return mTriangles.size(); }

const CIndexedTriangle& CAABoxCollisionTree::GetIndexedTriangle(int index) const { return mTriangles[index]; }

const rstl::vector< CCollisionMaterial >& CAABoxCollisionTree::GetMaterialVector() const { return mMaterials; }

const CFactoryFnReturn FAABoxCollisionTreeFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                                    IObjectStore* store) {
  CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  CAABoxCollisionTree* const object = NEW CAABoxCollisionTree(in, form.GetSize());
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CAABoxCollisionTree >(object));
}

extern const SFactoryDefinition FAABoxCollisionTreeFactoryDef;
const SFactoryDefinition FAABoxCollisionTreeFactoryDef = {&FAABoxCollisionTreeFactory, 0, 'CLSN'};
