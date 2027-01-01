#pragma once

#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAABox;
class CGraphicsIndexBufferToken;
class CInputStream;
class CMaterialCache;
class CObjectId;
class IObjectStore;
struct SGraphicsModelLoadData;

// The parts of a model's file. Those with Generic in their names keep the buffers in the program's memory, the others
// put them into the graphics card's right away.
class CGraphicsModelLoadUtil {
public:
  typedef rstl::vector< rstl::ncrc_ptr< CGraphicsVertexBufferToken > > TVertexBuffers;
  typedef rstl::vector< rstl::ncrc_ptr< CGraphicsIndexBufferToken > > TIndexBuffers;

  static void LoadMaterialCache(CMaterialCache& cache, CInputStream& in, IObjectStore& store,
                                const CObjectId& requester, const CAABox& bounds);

  static void AllocateResources(SGraphicsModelLoadData& load);
  static void CleanupResources(SGraphicsModelLoadData& load);
  static void LoadNormalVertexBuffers(CInputStream& in, SGraphicsModelLoadData& load, TVertexBuffers& buffers);
  static void LoadSkinnedVertexBuffers(CInputStream& in, SGraphicsModelLoadData& load, TVertexBuffers& buffers);
  static void LoadNormalIndexBuffers(CInputStream& in, SGraphicsModelLoadData& load, TIndexBuffers& buffers);

  static void AllocateResources_Generic(SGraphicsModelLoadData& load);
  static void CleanupResources_Generic(SGraphicsModelLoadData& load);
  static void LoadVertexBuffers_Generic(CInputStream& in, SGraphicsModelLoadData& load, TVertexBuffers& buffers,
                                        SBuildVertexBufferParams::ECPUAccess access);
  static void LoadNormalIndexBuffers_Generic(CInputStream& in, SGraphicsModelLoadData& load, TIndexBuffers& buffers);
};
