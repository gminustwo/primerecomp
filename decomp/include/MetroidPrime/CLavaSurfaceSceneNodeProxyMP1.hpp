#pragma once

#include "Kyoto/Graphics/CLavaSurfaceSceneNodeProxy.hpp"

class CGameRenderCommandState;

// The surface of lava, drawn when the game asks for it.
class CLavaSurfaceSceneNodeProxyMP1 : public CLavaSurfaceSceneNodeProxy {
public:
  static CLavaSurfaceSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                           const CLavaSurfaceSceneNodeCreateData& createData, const CTransform4f& xf,
                                           bool active);
  CLavaSurfaceSceneNodeProxyMP1(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                const rstl::ncrc_ptr< CLavaSurfaceSceneNodeData >& data, const CTransform4f& xf,
                                bool active);
  ~CLavaSurfaceSceneNodeProxyMP1() override;

  void QueueRenderDefault(CGameRenderCommandState& state);
  void QueueRenderThermal(CGameRenderCommandState& state);

private:
  void RequestPreRenderIfFirstCommand(CGameRenderCommandState& state);

  uint mLastFrame; // the last one it was drawn in
};
CHECK_SIZEOF(CLavaSurfaceSceneNodeProxyMP1, 0x100);
