#pragma once

#include "Kyoto/Graphics/CWorldModelSceneNodeProxy.hpp"

// A room's own model of Prime 1's in a scene.
class CWorldModelSceneNodeProxyMP1 : public CWorldModelSceneNodeProxy {
public:
  static CWorldModelSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                          const CModelSceneNodeCreateData& createData, const CTransform4f& xf,
                                          bool active);
  CWorldModelSceneNodeProxyMP1(const rstl::ncrc_ptr< CSceneProxy >& scene,
                               const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                               const rstl::ncrc_ptr< CModelSceneNodeData >& data, const CTransform4f& xf, bool active);
  ~CWorldModelSceneNodeProxyMP1() override;
};
CHECK_SIZEOF(CWorldModelSceneNodeProxyMP1, 0xe0);
