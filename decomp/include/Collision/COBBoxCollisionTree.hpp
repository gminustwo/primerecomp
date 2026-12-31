#pragma once

#include "Collision/CCollisionMaterial.hpp"
#include "Collision/CCollisionTriangle.hpp"
#include "Collision/CIndexedTriangle.hpp"
#include "Collision/COBBox.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class CTransform4f;

// Triangles for collision, sorted into boxes that are turned to fit them.
class COBBoxCollisionTree {
public:
  enum ETreeNodeType { kTNT_Branch, kTNT_Leaf }; // the values' names are guesses
  // What a transformed one does with the boxes, the names aren't known: 0 makes one box for everything, 1 fits the
  // turned ones to their own corners, 2 to the triangles in them.
  enum EOptimize : uchar { kO_Unknown0, kO_Unknown1, kO_Unknown2 };

  // The names of the inline functions are guesses.
  class CTreeNode {
  public:
    CTreeNode(const COBBox& box, int first, int end, ETreeNodeType type);
    CTreeNode(CInputStream& in);

    inline const COBBox& GetBox() const { return mBox; }
    inline void SetBox(const COBBox& box) { mBox = box; }
    inline int GetFirst() const { return mFirst; }
    inline int GetEnd() const { return mEnd; }
    inline ETreeNodeType GetType() const { return mType; }

  private:
    COBBox mBox;
    int mFirst; // of the nodes under a branch or the triangles of a leaf
    int mEnd;
    ETreeNodeType mType;
  };

  COBBoxCollisionTree();
  COBBoxCollisionTree(CInputStream& in, long length);
  // Takes what is in them.
  COBBoxCollisionTree(rstl::vector< CVector3f >& vertices, rstl::vector< CIndexedTriangle >& triangles,
                      rstl::vector< CTreeNode >& nodes, rstl::vector< CCollisionMaterial >& materials);
  virtual ~COBBoxCollisionTree();
  virtual int GetVertexCount() const;
  virtual const CVector3f& GetVertex(int index) const;
  virtual int GetTriangleCount() const;
  virtual const CIndexedTriangle& GetIndexedTriangle(int index) const;
  virtual const rstl::vector< CCollisionMaterial >& GetMaterialVector() const;

  static uint CurrentVersion();
  static uint ResType();

  CCollisionTriangle GetTriangle(int index) const;
  CCollisionTriangle GetTriangle(int index, const CTransform4f& xf) const;
  rstl::rc_ptr< COBBoxCollisionTree > BuildTransformedTree(const CTransform4f& xf, EOptimize optimize) const;
  CCollisionMaterial GetSurfaceMaterialUnion() const;
  CCollisionMaterial GetSurfaceMaterialIntersection() const;

  inline const CAABox& GetBounds() const { return mBounds; }
  inline const rstl::vector< CTreeNode >& GetNodes() const { return mNodes; }
  inline const CTreeNode& GetNode(int index) const { return mNodes[index]; }
  inline const CCollisionMaterial& GetMaterial(int triangle) const {
    return mMaterials[mTriangles[triangle].GetMaterialIndex()];
  }

private:
  CAABox mBounds;
  rstl::vector< CVector3f > mVertices;
  rstl::vector< CIndexedTriangle > mTriangles;
  rstl::vector< CTreeNode > mNodes;
  rstl::vector< CCollisionMaterial > mMaterials;
};
CHECK_SIZEOF(COBBoxCollisionTree, 0x60);
CHECK_SIZEOF(COBBoxCollisionTree::CTreeNode, 0x48);
