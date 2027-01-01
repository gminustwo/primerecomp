#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureSampler.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CStreamedGeometrySceneNodeData;

// The names of the fields are guesses.
struct SStreamedGeometryVertex {
  SStreamedGeometryVertex(const CVector3f& position, const CVector2f& uv, const CColor4f& color);

  CVector3f mPosition;
  CVector2f mUV;
  CColor4f mColor;
};
CHECK_SIZEOF(SStreamedGeometryVertex, 0x24);

// Vertices that are drawn alike. The names of most fields are guesses.
struct SStreamedGeometryDrawRequest {
  enum EViewProjectionType { kVPT_Scene, kVPT_Normalized }; // the names are guesses

  SStreamedGeometryDrawRequest(EPrimitive primitive, uint count, ECullMode cull, const SBlendModeState& blend,
                               const SDepthModeState& depth, const CTransform4f& xf,
                               const rstl::optional_object< CToken >& texture);

  uint mVertexCount;
  uint mFirstVertex;
  CColor4f mTextureModColor;
  float mLineWidth;
  uchar mCullMode;
  EPrimitive mPrimitive;
  CTransform4f mTransform;
  ETextureWrap mTextureWrapMode;
  ETextureFilter mTextureFilterMode;
  SBlendModeState mBlendMode;
  SDepthModeState mDepthMode;
  int mRequestedBy; // 1 when a command of its own draws it
  EViewProjectionType mViewProjectionType;
  rstl::optional_object< CToken > mTexture;
};
CHECK_SIZEOF(SStreamedGeometryDrawRequest, 0xe8);
CHECK_OFFSETOF(SStreamedGeometryDrawRequest, mTransform, 0x20);
CHECK_OFFSETOF(SStreamedGeometryDrawRequest, mDepthMode, 0xc0);

// What the node is made from: only what all of them have.
class CStreamedGeometrySceneNodeCreateData : public CRenderSceneNodeCreateData {
public:
  explicit CStreamedGeometrySceneNodeCreateData(const CRenderSceneNodeCreateData& data);
};
CHECK_SIZEOF(CStreamedGeometrySceneNodeCreateData, 0x8);

// Draws the vertices that it is given. The names of the fields are guesses.
class CStreamedGeometrySceneNodeProxy : public CRenderSceneNodeProxy {
public:
  enum EDepthSort { kDS_Sort0, kDS_Sort1 }; // the names of the values are guesses

  CStreamedGeometrySceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                  const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                  const rstl::ncrc_ptr< CStreamedGeometrySceneNodeData >& data,
                                  const CTransform4f& xf, bool active, const EDepthSort& sort);
  ~CStreamedGeometrySceneNodeProxy() override;
  void PushTransferData() override;
  virtual void EndDrawRequest();
  virtual void AddVertex(const CVector3f& position, const CVector2f& uv, const CColor4f& color);

  static CStreamedGeometrySceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                const char* name, const CTransform4f& xf,
                                                bool active, const EDepthSort& sort);
  void BeginDrawRequest(EPrimitive primitive, uint count, ECullMode cull,
                        const SBlendModeState& blend, const SDepthModeState& depth,
                        const CTransform4f& xf, const rstl::optional_object< CToken >& texture);
  void SetViewProjectionType(SStreamedGeometryDrawRequest::EViewProjectionType type);
  void SetTextureModColor(const CColor4f& color);
  void SetTextureWrapMode(ETextureWrap wrap);
  void SetTextureFilterMode(ETextureFilter filter);
  void SetLineWidth(float width);

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

protected:
  bool mSorted;
  bool mInRequest;
  CAABox mBounds;
  CAABox mRequestBounds; // before its transform, when it has many vertices
  rstl::vector< SStreamedGeometryVertex > mVertices;
  rstl::vector< SStreamedGeometryDrawRequest > mDrawRequests;
};
CHECK_SIZEOF(CStreamedGeometrySceneNodeProxy, 0xe8);
