#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGuiRenderCommandState;
class CTransform4f;
class IObjectStore;
class ISceneNodeBuilder;

namespace NGuiMorphSpriteRender {
struct SRenderData;
}

class CGuiMorphSpriteSceneNodeData : public CRenderSceneNodeData {
public:
  CGuiMorphSpriteSceneNodeData();
};
CHECK_SIZEOF(CGuiMorphSpriteSceneNodeData, 0x40);

class CGuiMorphSpriteSceneNodeCreateData {
public:
  CGuiMorphSpriteSceneNodeCreateData(const CRenderSceneNodeCreateData& data, IObjectStore& store, EPrimitive primitive,
                                     const rstl::string& texture, rstl::vector< CVector3f >&& positions,
                                     rstl::vector< CColor4f >&& colors, rstl::vector< CVector4f >&& tangents,
                                     rstl::vector< CVector2f >&& texCoords, bool zoom);

  // The names are guesses.
  CRenderSceneNodeCreateData mBase;
  IObjectStore* mStore;
  EPrimitive mPrimitive;
  rstl::string mTexture; // may be empty
  rstl::vector< CVector3f > mPositions;
  rstl::vector< CColor4f > mColors;
  rstl::vector< CVector4f > mTangents; // may be empty
  rstl::vector< CVector2f > mTexCoords;
  bool mZoom; // shows what is behind it, larger
};
CHECK_SIZEOF(CGuiMorphSpriteSceneNodeCreateData, 0x78);

// A flat shape that can turn into another one: its vertices hold both.
class CGuiMorphSpriteSceneNodeProxy : public CRenderSceneNodeProxy {
public:
  static CGuiMorphSpriteSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                              const CGuiMorphSpriteSceneNodeCreateData& data, bool active);

  CGuiMorphSpriteSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                const rstl::ncrc_ptr< CGuiMorphSpriteSceneNodeData >& data, bool active);
  ~CGuiMorphSpriteSceneNodeProxy() override;
  void PushTransferData() override;

  void QueuePreVisor_Render(CGuiRenderCommandState& state, const CTransform4f& xf,
                            const NGuiMorphSpriteRender::SRenderData& data) const;
  void QueuePreVisor_RenderRanges(CGuiRenderCommandState& state, const CTransform4f& xf,
                                  const NGuiMorphSpriteRender::SRenderData& data,
                                  rstl::vector< SDrawInstancedIndirectData >&& ranges) const;

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }

private:
  CGuiMorphSpriteSceneNodeData mSpriteData; // the name is a guess
};
CHECK_SIZEOF(CGuiMorphSpriteSceneNodeProxy, 0xd8);
