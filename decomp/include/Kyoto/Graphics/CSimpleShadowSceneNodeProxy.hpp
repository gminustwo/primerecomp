#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "types.h"

class CSimpleShadowSceneNodeData;
class IObjectStore;

// The names of the fields are guesses.
class CSimpleShadowSceneNodeCreateData : public CRenderSceneNodeCreateData {
public:
  CSimpleShadowSceneNodeCreateData(const CRenderSceneNodeCreateData& data, IObjectStore& store,
                                   const CObjectId& texture, const CObjectId& requester, float depthBias);

  IObjectStore* mStore;
  CObjectId mTexture;
  CObjectId mRequester;
  float mDepthBias;
};
CHECK_SIZEOF(CSimpleShadowSceneNodeCreateData, 0x38);

// A picture of a shadow on the ground. The names of the fields are guesses.
class CSimpleShadowSceneNodeProxy : public CRenderSceneNodeProxy {
public:
  static CSimpleShadowSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                            const CSimpleShadowSceneNodeCreateData& data, const CTransform4f& xf,
                                            bool active);
  CSimpleShadowSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                              const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                              const rstl::ncrc_ptr< CSimpleShadowSceneNodeData >& data, const CTransform4f& xf,
                              bool active);
  ~CSimpleShadowSceneNodeProxy() override;
  void PushTransferData() override;

  void SetOpacity(float opacity);
  void SetVertexClipBounds(const CVector4f& bounds); // from -1 to 1, the lowest first

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }

private:
  float mOpacity;
  CVector4f mVertexClipBounds;
  CVector4f mTexcoordClipBounds;
};
CHECK_SIZEOF(CSimpleShadowSceneNodeProxy, 0xc0);
