#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CContextSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CContextSceneNodeProxy.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// The assets that drawing a scene needs besides those of its nodes. The names of the struct and its fields are guesses.
struct SRenderResourcesNodeData {
  inline SRenderResourcesNodeData() : mStoreId(-1), mShellMaterial(CObjectId::Invalid()) {}

  int mStoreId;
  CObjectId mShellMaterial; // for the outlines of models
};
CHECK_SIZEOF(SRenderResourcesNodeData, 0x14);

// Has no table of virtual functions of its own, so what the others derive from is a member here.
class CRenderResourcesContextSceneNodeCreateData {
public:
  CRenderResourcesContextSceneNodeCreateData(const CContextSceneNodeCreateData& base);

  // The name is a guess.
  inline const CContextSceneNodeCreateData& GetBase() const { return mBase; }

private:
  CContextSceneNodeCreateData mBase;
};
CHECK_SIZEOF(CRenderResourcesContextSceneNodeCreateData, 0x8);

class CRenderResourcesContextSceneNodeData final : public CContextSceneNodeData {
public:
  CRenderResourcesContextSceneNodeData();

  SRenderResourcesNodeData mResources;
};
CHECK_SIZEOF(CRenderResourcesContextSceneNodeData, 0x20);

class CRenderResourcesContextSceneNode : public CContextSceneNode {
public:
  CRenderResourcesContextSceneNode(CScene& scene, TNodeId id,
                                   const CRenderResourcesContextSceneNodeCreateData& createData,
                                   const rstl::ncrc_ptr< CRenderResourcesContextSceneNodeData >& data);
  ~CRenderResourcesContextSceneNode() override;
  void PullTransferData(CScene& scene) override;

  const SRenderResourcesNodeData& GetRenderResourcesNodeData() const;
  SRenderResourcesNodeData& RenderResourcesNodeData();

private:
  SRenderResourcesNodeData mResources;
};
CHECK_SIZEOF(CRenderResourcesContextSceneNode, 0x48);

// The same on the game's side.
class CRenderResourcesContextSceneNodeProxy : public CContextSceneNodeProxy {
public:
  static CRenderResourcesContextSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active,
                                                      ushort priority,
                                                      const CRenderResourcesContextSceneNodeCreateData& createData);
  CRenderResourcesContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                        const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                        const rstl::ncrc_ptr< CRenderResourcesContextSceneNodeData >& data,
                                        bool active, ushort priority);
  ~CRenderResourcesContextSceneNodeProxy() override;
  void PushTransferData() override;

  const SRenderResourcesNodeData& GetRenderResourcesNodeData() const;
  SRenderResourcesNodeData& RenderResourcesNodeData();

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  SRenderResourcesNodeData mResources;
};
CHECK_SIZEOF(CRenderResourcesContextSceneNodeProxy, 0x78);
