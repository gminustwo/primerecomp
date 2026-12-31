#include "Collision/COBBoxCollisionTree.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/NAssetTypesList.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"

COBBoxCollisionTree::CTreeNode::CTreeNode(CInputStream& in)
: mBox(in), mFirst(in.ReadInt32()), mEnd(in.ReadInt32()), mType(ETreeNodeType(in.ReadUint8())) {
  in.ReadUint8();
  in.ReadUint8();
  in.ReadUint8();
}

COBBoxCollisionTree::CTreeNode::CTreeNode(const COBBox& box, int first, int end, ETreeNodeType type)
: mBox(box), mFirst(first), mEnd(end), mType(type) {}

uint COBBoxCollisionTree::CurrentVersion() {
  return NAssetTypesList::query_asset_type_info_by_type(ResType())->mVersion;
}

uint COBBoxCollisionTree::ResType() { return 'DCLN'; }

static inline CAABox MakeInvertedBox() {
  return CAABox(CVector3f(1e12f, 1e12f, 1e12f), CVector3f(-1e12f, -1e12f, -1e12f));
}

COBBoxCollisionTree::COBBoxCollisionTree() : mBounds(MakeInvertedBox()) {}

COBBoxCollisionTree::COBBoxCollisionTree(CInputStream& in, long length) : mBounds(MakeInvertedBox()) {
  const size_t end = in.GetReadPosition() + length;
  while (in.GetReadPosition() < end) {
    const CChunkDescriptor chunk(in);
    const size_t start = in.GetReadPosition();
    switch (__builtin_bswap32(chunk.GetType().GetValue())) {
    case 'INFO':
      mBounds = CAABox(in);
      break;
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

COBBoxCollisionTree::COBBoxCollisionTree(rstl::vector< CVector3f >& vertices,
                                         rstl::vector< CIndexedTriangle >& triangles,
                                         rstl::vector< CTreeNode >& nodes,
                                         rstl::vector< CCollisionMaterial >& materials)
: mBounds(MakeInvertedBox())
, mVertices(rstl::move(vertices))
, mTriangles(rstl::move(triangles))
, mNodes(rstl::move(nodes))
, mMaterials(rstl::move(materials)) {
  const CAABox box = mNodes[0].GetBox().CalculateAABox();
  mBounds.AccumulateBounds(box.GetMinPoint());
  mBounds.AccumulateBounds(box.GetMaxPoint());
}

CCollisionTriangle COBBoxCollisionTree::GetTriangle(int index) const {
  const CIndexedTriangle& triangle = mTriangles[index];
  return CCollisionTriangle(mVertices[triangle.GetVertexA()], mVertices[triangle.GetVertexB()],
                            mVertices[triangle.GetVertexC()], mMaterials[triangle.GetMaterialIndex()]);
}

CCollisionTriangle COBBoxCollisionTree::GetTriangle(int index, const CTransform4f& xf) const {
  const CIndexedTriangle& triangle = mTriangles[index];
  return CCollisionTriangle(xf * mVertices[triangle.GetVertexA()], xf * mVertices[triangle.GetVertexB()],
                            xf * mVertices[triangle.GetVertexC()], mMaterials[triangle.GetMaterialIndex()]);
}

// Grows half a box, whose place is given, until the point is in it.
static inline void AccumulateExtents(CVector3f& extents, const CTransform4f& xf, const CVector3f& point) {
  const CVector3f local = point - xf.GetColumn(3);
  extents = CVector3f::ByElementMax(
      CVector3f(__builtin_fabsf(CVector3f::Dot(local, xf.GetColumn(0))), __builtin_fabsf(CVector3f::Dot(local, xf.GetColumn(1))),
                __builtin_fabsf(CVector3f::Dot(local, xf.GetColumn(2)))),
      extents);
}

// Grows half a box until everything below the node is in it.
static void AccumulateNodeExtents(const COBBoxCollisionTree& tree, const CTransform4f& xf,
                                  const COBBoxCollisionTree::CTreeNode& node, CVector3f& extents) {
  if (node.GetType() == COBBoxCollisionTree::kTNT_Leaf) {
    for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
      const CCollisionTriangle triangle = tree.GetTriangle(i);
      AccumulateExtents(extents, xf, triangle.GetPointA());
      AccumulateExtents(extents, xf, triangle.GetPointB());
      AccumulateExtents(extents, xf, triangle.GetPointC());
    }
  }
  if (node.GetType() == COBBoxCollisionTree::kTNT_Branch) {
    for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
      AccumulateNodeExtents(tree, xf, tree.GetNode(i), extents);
    }
  }
}

rstl::rc_ptr< COBBoxCollisionTree > COBBoxCollisionTree::BuildTransformedTree(const CTransform4f& xf,
                                                                             EOptimize optimize) const {
  rstl::rc_ptr< COBBoxCollisionTree > result(NEW COBBoxCollisionTree());
  COBBoxCollisionTree& tree = *result;
  tree.mTriangles = mTriangles;
  if (CMath::IsTransformMirrored(xf)) {
    for (rstl::vector< CIndexedTriangle >::iterator it = tree.mTriangles.begin(); it != tree.mTriangles.end(); ++it) {
      (*it).FlipTriangleWindingOrder();
    }
  }
  tree.mMaterials = mMaterials;
  tree.mVertices.reserve(ulong(long(mVertices.size())));
  CAABox bounds = MakeInvertedBox();
  for (rstl::vector< CVector3f >::const_iterator it = mVertices.begin(); it != mVertices.end(); ++it) {
    const CVector3f vertex = xf * *it;
    bounds.AccumulateBounds(vertex);
    tree.mVertices.push_back(vertex);
  }
  tree.mBounds = bounds;
  if (optimize == kO_Unknown1) {
    const CTransform4f rotation = xf.AsOrthonormalized();
    tree.mNodes = mNodes;
    for (rstl::vector< CTreeNode >::iterator it = tree.mNodes.begin(); it != tree.mNodes.end(); ++it) {
      const COBBox& box = (*it).GetBox();
      const CTransform4f boxXf = rotation * box.GetTransform();
      CVector3f extents = CVector3f::skZeroVector;
      for (uint i = 0; i < 8; ++i) {
        const CVector3f corners[2] = {-box.GetSize(), box.GetSize()};
        const CVector3f corner(corners[i & 1].GetX(), corners[i >> 1 & 1].GetY(), corners[i >> 2].GetZ());
        AccumulateExtents(extents, boxXf, xf * (box.GetTransform() * corner));
      }
      (*it).SetBox(COBBox(boxXf, extents));
    }
  } else if (optimize == kO_Unknown2) {
    tree.mNodes = mNodes;
    for (rstl::vector< CTreeNode >::iterator it = tree.mNodes.begin(); it != tree.mNodes.end(); ++it) {
      const CTransform4f& boxXf = (*it).GetBox().GetTransform();
      CVector3f extents = CVector3f::skZeroVector;
      AccumulateNodeExtents(tree, boxXf, *it, extents);
      (*it).SetBox(COBBox(boxXf, extents));
    }
  } else {
    tree.mNodes.reserve(1);
    tree.mNodes.push_back(CTreeNode(COBBox::FromAABox(bounds, CTransform4f::skIdentity), 0, mTriangles.size(), kTNT_Leaf));
  }
  return result;
}

CCollisionMaterial COBBoxCollisionTree::GetSurfaceMaterialUnion() const {
  CCollisionMaterial material = CCollisionMaterial::EmptyCollisionMaterial();
  for (rstl::vector< CCollisionMaterial >::const_iterator it = mMaterials.begin(); it != mMaterials.end(); ++it) {
    material.UnionWith(*it);
  }
  return material;
}

CCollisionMaterial COBBoxCollisionTree::GetSurfaceMaterialIntersection() const {
  CCollisionMaterial material = CCollisionMaterial::FullCollisionMaterial();
  for (rstl::vector< CCollisionMaterial >::const_iterator it = mMaterials.begin(); it != mMaterials.end(); ++it) {
    material.IntersectWith(*it);
  }
  return material;
}

COBBoxCollisionTree::~COBBoxCollisionTree() {}

int COBBoxCollisionTree::GetVertexCount() const { return mVertices.size(); }

const CVector3f& COBBoxCollisionTree::GetVertex(int index) const { return mVertices[index]; }

int COBBoxCollisionTree::GetTriangleCount() const { return mTriangles.size(); }

const CIndexedTriangle& COBBoxCollisionTree::GetIndexedTriangle(int index) const { return mTriangles[index]; }

const rstl::vector< CCollisionMaterial >& COBBoxCollisionTree::GetMaterialVector() const { return mMaterials; }

const CFactoryFnReturn FOBBoxCollisionTreeFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                                    IObjectStore* store) {
  CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  COBBoxCollisionTree* const object = NEW COBBoxCollisionTree(in, form.GetSize());
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< COBBoxCollisionTree >(object));
}

extern const SFactoryDefinition FOBBoxCollisionTreeFactoryDef;
const SFactoryDefinition FOBBoxCollisionTreeFactoryDef = {&FOBBoxCollisionTreeFactory, 0, 'DCLN'};
