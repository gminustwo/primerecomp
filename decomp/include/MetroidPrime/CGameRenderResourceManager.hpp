#pragma once

#include "Kyoto/Graphics/CRenderResourcesContextSceneNode.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// Gives the main scene the assets that drawing it needs, as soon as there is somewhere to load them from.
class CGameRenderResourceManager {
public:
  CGameRenderResourceManager(const rstl::ncrc_ptr< CSceneProxy >& scene);
  ~CGameRenderResourceManager();

  void Update();
  void UpdateForShutdown();

private:
  bool RebuildContextNodeIfNecessary(const rstl::ncrc_ptr< CSceneProxy >& scene);

  rstl::ncrc_ptr< CSceneProxy > mScene;
  rstl::single_ptr< CRenderResourcesContextSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mNode;
  bool x18_;
};
CHECK_SIZEOF(CGameRenderResourceManager, 0x20);
