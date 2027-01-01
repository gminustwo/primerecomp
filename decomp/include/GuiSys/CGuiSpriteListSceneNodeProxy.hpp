#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "Kyoto/Math/CColor4i.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CColor4f;
class CGuiRenderCommandState;
class CTransform4f;
class IObjectStore;
class ISceneNodeBuilder;
struct SBlendModeState;
struct SDepthModeState;

namespace NGuiSpriteList {
// One of the quads. This is what the vertex shader reads for each. The fields' names are guesses.
struct SSpriteInstance {
  inline SSpriteInstance(float x, float y, float size, const CColor4i& color)
  : mX(x), mY(y), mSize(size), mColor(color) {}

  float mX;
  float mY;
  float mSize;
  CColor4i mColor;
};
CHECK_SIZEOF(SSpriteInstance, 0x10);

typedef rstl::vector< SSpriteInstance, rstl::tracked_allocator< IAllocator::ECategory(6), IAllocator::EHint(0), 8 > >
    TSprites;
} // namespace NGuiSpriteList

class CGuiSpriteListSceneNodeData : public CRenderSceneNodeData {
public:
  CGuiSpriteListSceneNodeData();

  NGuiSpriteList::TSprites mSprites;
};
CHECK_SIZEOF(CGuiSpriteListSceneNodeData, 0x50);

class CGuiSpriteListSceneNodeCreateData {
public:
  CGuiSpriteListSceneNodeCreateData(const CRenderSceneNodeCreateData& data, IObjectStore& store,
                                    const rstl::string& texture);

  // The names are guesses.
  CRenderSceneNodeCreateData mBase;
  IObjectStore* mStore;
  rstl::string mTexture;
  CGuiSpriteListSceneNodeData mData;
};
CHECK_SIZEOF(CGuiSpriteListSceneNodeCreateData, 0x78);

// Many quads of any size and color with the same texture, drawn at once: the radar's dots.
class CGuiSpriteListSceneNodeProxy : public CRenderSceneNodeProxy {
public:
  static CGuiSpriteListSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                             const CGuiSpriteListSceneNodeCreateData& data, bool active);

  CGuiSpriteListSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                               const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                               const rstl::ncrc_ptr< CGuiSpriteListSceneNodeData >& data,
                               const CGuiSpriteListSceneNodeCreateData& createData, bool active);
  ~CGuiSpriteListSceneNodeProxy() override;
  void PushTransferData() override;

  void ClearSpriteList();
  void AddSprite(float x, float y, float size, const CColor4f& color); // no more than there is room for
  void QueueSpriteList_Render(CGuiRenderCommandState& state, const CTransform4f& xf, const SDepthModeState& depth,
                              const SBlendModeState& blend) const;

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  CGuiSpriteListSceneNodeData mSpriteData;
};
CHECK_SIZEOF(CGuiSpriteListSceneNodeProxy, 0xe8);
