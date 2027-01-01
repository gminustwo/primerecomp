#pragma once

#include "Kyoto/Graphics/CModConSceneNodeProxy.hpp"

// Prime 1's: decals may be on its models.
class CModConSceneNodeProxyMP1 : public CModConSceneNodeProxy {
public:
  static CModConSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                      const CModConSceneNodeCreateData& createData, const CTransform4f& xf, bool active);
  CModConSceneNodeProxyMP1(const rstl::ncrc_ptr< CSceneProxy >& scene,
                           const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                           const rstl::ncrc_ptr< CModConSceneNodeData >& data, const CTransform4f& xf, bool active);
  ~CModConSceneNodeProxyMP1() override;
};
CHECK_SIZEOF(CModConSceneNodeProxyMP1, 0x98);
