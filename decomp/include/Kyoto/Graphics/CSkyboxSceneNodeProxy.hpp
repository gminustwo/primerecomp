#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "types.h"

class IObjectStore;

class CSkyboxSceneNodeCreateData : public CRenderSceneNodeCreateData {
public:
  CSkyboxSceneNodeCreateData(const CRenderSceneNodeCreateData& data, IObjectStore* store, const CObjectId& model,
                             const CObjectId& requester);
  inline ~CSkyboxSceneNodeCreateData() override {}

  IObjectStore* mStore;
  CObjectId mModel;
  CObjectId mRequester;
};
CHECK_SIZEOF(CSkyboxSceneNodeCreateData, 0x30);

class CSkyboxSceneNodeData;

// The sky of a room.
class CSkyboxSceneNodeProxy : public CRenderSceneNodeProxy {
public:
  static CSkyboxSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                      const CSkyboxSceneNodeCreateData& data, const CTransform4f& xf, bool active);

  CSkyboxSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                        const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                        const rstl::ncrc_ptr< CSkyboxSceneNodeData >& data, const CTransform4f& xf, bool active);
  ~CSkyboxSceneNodeProxy() override;
  void PushTransferData() override;

  void SetColorModulate(const CColor4f& color);

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }

private:
  CColor4f mColorModulate;
};
CHECK_SIZEOF(CSkyboxSceneNodeProxy, 0xa8);
