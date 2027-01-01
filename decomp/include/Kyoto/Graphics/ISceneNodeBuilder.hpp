#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/ISceneNode.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CContextSceneNode;
class CRenderSceneNode;
class CScene;

// Makes a node on the graphics thread, from what the game's side gave it.
class ISceneNodeBuilder {
public:
  virtual ~ISceneNodeBuilder();
  virtual ISceneNode::EType GetBuilderType() const = 0;

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }
};
CHECK_SIZEOF(ISceneNodeBuilder, 0x8);

class CRenderSceneNodeBuilder : public ISceneNodeBuilder {
public:
  typedef CValueVersionId< uint, uint, ushort, 24, 8 > TNodeId;

  ISceneNode::EType GetBuilderType() const override;
  virtual rstl::ncrc_ptr< CRenderSceneNode > Build(CScene& scene, TNodeId id) const = 0;
};

class CContextSceneNodeBuilder : public ISceneNodeBuilder {
public:
  typedef CValueVersionId< uint, ushort, ushort, 16, 16 > TNodeId;

  ISceneNode::EType GetBuilderType() const override;
  virtual rstl::ncrc_ptr< CContextSceneNode > Build(CScene& scene, TNodeId id) const = 0;
};
