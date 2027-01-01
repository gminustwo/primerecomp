#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;
class CVector3f;

// Finds the meshes of a room that a camera may see. The names of the fields are guesses.
class CRenderOctree {
public:
  struct SHeader {
    static const uint skMagic;
    static const uint skVersion;

    SHeader(uint x0, uint meshCount, uint x8, const CAABox& bounds);
    SHeader(CInputStream& in);
    void PutTo(COutputStream& out) const;

    uint x0_;
    uint mMeshCount;
    uint x8_;
    CAABox mBounds;
    uint mWords; // of a set of bits, one for each mesh
  };

  // For each plane, which floats of a box are its corner farthest inside, and which the one farthest outside.
  struct SFrustumTestIndices {
    uchar mCorners[6][6];
  };

  class CNode {
  public:
    int GetNumChildren() const;
    bool GetNodeHasMeshes(const CRenderOctree& tree) const;
    void CheckFrustumPlanesRecursive(rstl::vector< uint >& visible, rstl::vector< uint >& inside,
                                     const CRenderOctree& tree, const CAABox& box, const CFrustumPlanes& planes,
                                     const SFrustumTestIndices& indices) const;
    void CheckFrustumPlanesRecursive(rstl::vector< uint >& visible, rstl::vector< uint >& inside,
                                     const CRenderOctree& tree, const CAABox& box, const CFrustumPlanes& planes,
                                     const SFrustumTestIndices& indices, const CVector3f& padding) const;
    CFrustumPlanes::EBoxCheck BoxFrustumPlanesCheck(const SFrustumTestIndices& indices, const CFrustumPlanes& planes,
                                                    const CAABox& box) const;
    void CheckBoxRecursive(rstl::vector< uint >& visible, rstl::vector< uint >& inside, const CRenderOctree& tree,
                           const CAABox& box, const CAABox& query) const;

  private:
    inline void AddMeshes(rstl::vector< uint >& visible, rstl::vector< uint >& inside, const CRenderOctree& tree,
                          bool isInside) const;

    ushort mMeshes; // which set of bits
    uchar x2_;
    uchar mSplits; // the axes it is split along
    ushort mChildren[8]; // as many as there are
  };

  CRenderOctree(CInputStream& in);
  ~CRenderOctree();

  // A bit for each mesh that may be seen, and for each that is wholly inside.
  void CheckFrustumPlanes(rstl::vector< uint >& visible, rstl::vector< uint >& inside, const CFrustumPlanes& planes,
                          const CVector3f* padding) const;
  void CheckBox(rstl::vector< uint >& visible, rstl::vector< uint >& inside, const CAABox& box) const;
  static bool CheckVisBit(const uint* bits, int mesh);
  inline uint GetVisWordCount() const { return mHeader.mWords; } // the name is a guess

private:
  // The names are guesses.
  inline const CNode& GetNode(uint node) const {
    return *reinterpret_cast< const CNode* >(mNodes.data() + mNodeOffsets[node]);
  }
  inline const uint* GetMeshes(uint set) const { return mBits.data() + mHeader.mWords * set; }

  SHeader mHeader;
  rstl::vector< uint > mBits;
  rstl::vector< uint > mNodeOffsets;
  rstl::vector< uchar > mNodes;
  rstl::vector< CAABox > mNodeBounds;
};
CHECK_SIZEOF(CRenderOctree, 0x68);
