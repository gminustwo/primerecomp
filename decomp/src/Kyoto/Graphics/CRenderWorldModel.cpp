#include "Kyoto/Graphics/CRenderWorldModel.hpp"

CRenderWorldModel::CRenderWorldModel() {}

CRenderWorldModel::~CRenderWorldModel() {}

void CRenderWorldModel::TakeOwnership(rstl::single_ptr< CRenderOctree >&& octree,
                                      rstl::vector< CAABox >&& meshBounds, rstl::vector< float >&& meshSortBiases,
                                      ushort sortGroupCount, rstl::vector< ushort >&& meshSortGroups) {
  mOctree = rstl::move(octree);
  mMeshBounds = rstl::move(meshBounds);
  mMeshSortBiases = rstl::move(meshSortBiases);
  mMeshSortGroups = rstl::move(meshSortGroups);
  mSortGroupCount = sortGroupCount;
}
