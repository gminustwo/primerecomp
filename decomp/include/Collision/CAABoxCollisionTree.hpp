#pragma once

#include "Collision/CCollisionMaterial.hpp"
#include "Collision/CCollisionTriangle.hpp"
#include "Collision/CIndexedTriangle.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class CTransform4f;

// Triangles for collision, sorted into boxes.
class CAABoxCollisionTree {
public:
  enum ETreeNodeType { kTNT_Branch, kTNT_Leaf }; // the values' names are guesses

  // The names of the inline functions are guesses.
  class CTreeNode {
  public:
    CTreeNode(ETreeNodeType type, int first, int end, const CAABox& box);
    CTreeNode(CInputStream& in);

    inline const CAABox& GetBox() const { return mBox; }
    inline int GetFirst() const { return mFirst; }
    inline int GetEnd() const { return mEnd; }
    inline ETreeNodeType GetType() const { return mType; }

  private:
    CAABox mBox;
    int mFirst; // of the nodes under a branch or the triangles of a leaf
    int mEnd;
    ETreeNodeType mType;
  };

  CAABoxCollisionTree(CInputStream& in, long length);
  // Takes what is in them.
  CAABoxCollisionTree(rstl::vector< CVector3f >& vertices, rstl::vector< CIndexedTriangle >& triangles,
                      rstl::vector< CTreeNode >& nodes, rstl::vector< CCollisionMaterial >& materials);
  virtual ~CAABoxCollisionTree();
  virtual int GetVertexCount() const;
  virtual const CVector3f& GetVertex(int index) const;
  virtual int GetTriangleCount() const;
  virtual const CIndexedTriangle& GetIndexedTriangle(int index) const;
  virtual const rstl::vector< CCollisionMaterial >& GetMaterialVector() const;

  static uint CurrentVersion();
  static uint ResType();

  void UpdateStaticPhysics(rstl::vector< CVector3f >& vertices, rstl::vector< CIndexedTriangle >& triangles,
                           rstl::vector< CTreeNode >& nodes, rstl::vector< CCollisionMaterial >& materials);
  CCollisionTriangle GetTriangle(int index) const;
  CCollisionTriangle GetTriangle(int index, const CTransform4f& xf) const;
  // Adds the numbers of the leaves whose boxes the point is in: whether there are any.
  bool FindContainingLeaves(const CVector3f& point, rstl::vector< int >& leaves) const;

  inline const rstl::vector< CTreeNode >& GetNodes() const { return mNodes; }
  inline const CTreeNode& GetNode(int index) const { return mNodes[index]; }
  inline const CCollisionMaterial& GetMaterial(int triangle) const {
    return mMaterials[mTriangles[triangle].GetMaterialIndex()];
  }

private:
  rstl::vector< CVector3f > mVertices;
  rstl::vector< CIndexedTriangle > mTriangles;
  rstl::vector< CTreeNode > mNodes;
  rstl::vector< CCollisionMaterial > mMaterials;
};
CHECK_SIZEOF(CAABoxCollisionTree, 0x48);
CHECK_SIZEOF(CAABoxCollisionTree::CTreeNode, 0x24);
