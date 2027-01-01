#pragma once

#include "Kyoto/Graphics/CRenderModel.hpp"
#include "rstl/bit_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// A model with bones. The names of the fields are guesses.
class CRenderSkinnedModel : public CRenderModel {
public:
  CRenderSkinnedModel(rstl::bit_vector< rstl::vector< uint > >&& switchedMeshes, rstl::vector< uchar >&& meshStates,
                      uint boneCount);
  ~CRenderSkinnedModel();

  // Whether a mesh is drawn with these states, one bit each, of the character.
  inline bool IsMeshVisible(uint mesh, uint states) const {
    return !mSwitchedMeshes[mesh] || ((states >> mMeshStates[mesh]) & 1) != 0;
  }
  inline uint GetBoneCount() const { return mBoneCount; }

private:
  rstl::bit_vector< rstl::vector< uint > > mSwitchedMeshes; // those that aren't always drawn
  rstl::vector< uchar > mMeshStates;                        // the bit of each
  uint mBoneCount;
};
CHECK_SIZEOF(CRenderSkinnedModel, 0x108);
