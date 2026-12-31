#pragma once

#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "types.h"

class CContextSceneNodeData;

// A node that changes how the scene around it is drawn, seen from outside. Only what others use.
class CContextSceneNodeProxy : public CSceneNodeProxy {
public:
  CContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                         const rstl::ncrc_ptr< CContextSceneNodeData >& data, bool active, ushort priority);
  ~CContextSceneNodeProxy() override;
  void PushTransferData() override;

protected:
  rstl::ncrc_ptr< CContextSceneNodeData > mData;
  ushort mPriority; // the name is a guess
};
CHECK_SIZEOF(CContextSceneNodeProxy, 0x68);
