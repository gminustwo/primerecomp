#pragma once

#include "Kyoto/Graphics/CRenderModel.hpp"
#include "Kyoto/Graphics/CRenderOctree.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// A room's own model. The names of the fields are guesses.
class CRenderWorldModel : public CRenderModel {
public:
  CRenderWorldModel();
  ~CRenderWorldModel();
  void TakeOwnership(rstl::single_ptr< CRenderOctree >&& octree, rstl::vector< CAABox >&& meshBounds,
                     rstl::vector< float >&& meshSortBiases, ushort sortGroupCount,
                     rstl::vector< ushort >&& meshSortGroups);

  inline const CRenderOctree* GetOctree() const { return mOctree.get(); }
  inline const rstl::vector< CAABox >& GetMeshBounds() const { return mMeshBounds; }
  inline const rstl::vector< float >& GetMeshSortBiases() const { return mMeshSortBiases; }
  // The group of each mesh, 0xffff when it is drawn alone.
  inline const rstl::vector< ushort >& GetMeshSortGroups() const { return mMeshSortGroups; }
  inline ushort GetSortGroupCount() const { return mSortGroupCount; }

private:
  rstl::single_ptr< CRenderOctree > mOctree;
  rstl::vector< CAABox > mMeshBounds;
  rstl::vector< float > mMeshSortBiases;
  rstl::vector< ushort > mMeshSortGroups;
  ushort mSortGroupCount;
};
CHECK_SIZEOF(CRenderWorldModel, 0x118);
