#pragma once

#include "Kyoto/Alloc/IAllocator.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CSceneRenderContext;
class CTerrainSceneNode;

namespace NTerrainClutter {
// The terrains with small things on them.
class CTerrainClutterManager {
public:
  CTerrainClutterManager();
  ~CTerrainClutterManager();

  void RegisterTerrainClutterNode(CTerrainSceneNode* node);
  void UnregisterTerrainClutterNode(CTerrainSceneNode* node);
  void PrepareRenderData(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext);

private:
  typedef rstl::vector< CTerrainSceneNode*,
                        rstl::tracked_allocator< IAllocator::ECategory(33), IAllocator::EHint(0), 8 > >
      TNodes;

  TNodes mNodes;
};
CHECK_SIZEOF(CTerrainClutterManager, 0x10);
} // namespace NTerrainClutter
