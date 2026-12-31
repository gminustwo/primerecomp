#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "types.h"

class CGuiModelNodeData;
class CGuiRenderCommandState;
class IObjectStore;

class CGuiModelCreateData : public CRenderSceneNodeCreateData {
public:
  CGuiModelCreateData(const CRenderSceneNodeCreateData& data, IObjectStore* store,
                      const CObjectId& model, const CObjectId& area);

  // The names are guesses.
  IObjectStore* mStore;
  CObjectId mModelId;
  CObjectId mAreaId;
};
CHECK_SIZEOF(CGuiModelCreateData, 0x30);

// A model that the HUD draws.
class CGuiModelSceneNodeProxy : public CRenderSceneNodeProxy {
public:
  static CGuiModelSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                        const CGuiModelCreateData& data, const CTransform4f& xf,
                                        bool active);

  CGuiModelSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                          const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                          const rstl::ncrc_ptr< CGuiModelNodeData >& data, const CTransform4f& xf,
                          bool active);
  ~CGuiModelSceneNodeProxy() override;
  void PushTransferData() override;

  void SetModelFlags(const CModelFlagsMPT& flags);
  void QueueRenderVisorHUD(CGuiRenderCommandState& state, const CTransform4f& xf,
                           const CModelFlagsMPT& flags);
  void QueueRenderVisorHUD(CGuiRenderCommandState& state, const CTransform4f& a,
                           const CTransform4f& b, const CModelFlagsMPT& flags);
  void QueueRenderPreVisorGUI(CGuiRenderCommandState& state, const CTransform4f& xf,
                              const CModelFlagsMPT& flags);
  void QueueRenderPreVisorGUI(CGuiRenderCommandState& state, const CTransform4f& a,
                              const CTransform4f& b, const CModelFlagsMPT& flags);

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }

private:
  bool mFlagsChanged : 1;
  CModelFlagsMPT mFlags;
};
CHECK_SIZEOF(CGuiModelSceneNodeProxy, 0xb8);
