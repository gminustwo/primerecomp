#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CGraphicsTextureToken;
class IObjectStore;

class CSimpleGeomSceneNodeData;

namespace NSimpleGeom {
// The names are guesses.
enum ESGOptions {
  kSGO_WriteDepth, // it has a material of its own, for the depth only
  kSGO_WriteDepthToo,
  kSGO_TestDepth,
  kSGO_Additive,
  kSGO_Multiply,
  kSGO_SnapToPixels,
  kSGO_FlipVertically,
  kSGO_Last = 7
};
typedef rstl::enum_bit_field< ESGOptions, ushort, kSGO_Last > TOptions;
} // namespace NSimpleGeom

// What a few corners with a texture are made from. The names of the fields are guesses.
class CSimpleGeomSceneNodeCreateData {
public:
  typedef rstl::reserved_vector< CVector3f, 4 > TCorners;

  CSimpleGeomSceneNodeCreateData(const CRenderSceneNodeCreateData& data, IObjectStore& store,
                                 const CObjectId& texture, const CObjectId& id, const CVector2i& grid, uint frame,
                                 const SRenderDepthBiasOverrideData& depthBias,
                                 const CColor4f& color, const NSimpleGeom::TOptions& options);
  CSimpleGeomSceneNodeCreateData(const CRenderSceneNodeCreateData& data, IObjectStore& store,
                                 const CObjectId& texture, const CObjectId& id,
                                 const SRenderDepthBiasOverrideData& depthBias,
                                 const CColor4f& color, const NSimpleGeom::TOptions& options);
  CSimpleGeomSceneNodeCreateData(const CRenderSceneNodeCreateData& data,
                                 const SRenderDepthBiasOverrideData& depthBias,
                                 const CColor4f& color, const NSimpleGeom::TOptions& options,
                                 rstl::optional_object< CVector2i > size);
  CSimpleGeomSceneNodeCreateData(const CRenderSceneNodeCreateData& data, IObjectStore& store,
                                 const CObjectId& texture, const CObjectId& id,
                                 const SRenderDepthBiasOverrideData& depthBias,
                                 const CColor4f& color, const NSimpleGeom::TOptions& options,
                                 rstl::optional_object< CVector2i > tileSize,
                                 rstl::optional_object< TCorners > corners);

  inline const rstl::ncrc_ptr< CGraphicsTextureToken >& TextureToken() const { return mTextureToken; }

  CRenderSceneNodeCreateData mData;
  IObjectStore* mStore;
  CObjectId mTexture;
  CObjectId mId;
  rstl::ncrc_ptr< CGraphicsTextureToken > mTextureToken; // the type is a guess
  CVector2i mGrid; // how many pictures the texture has beside and above each other
  uint mFrame;     // which one it shows
  SRenderDepthBiasOverrideData mDepthBias;
  CColor4f mColor;
  NSimpleGeom::TOptions mOptions;
  rstl::optional_object< CVector2i > mTileSize;
  rstl::optional_object< TCorners > mCorners;
};
CHECK_SIZEOF(CSimpleGeomSceneNodeCreateData, 0xb0);

// The picture in a scene. The names of the fields are guesses.
class CSimpleGeomSceneNodeProxy : public CRenderSceneNodeProxy {
public:
  static CSimpleGeomSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                          const CSimpleGeomSceneNodeCreateData& data, const CTransform4f& xf,
                                          bool active);
  CSimpleGeomSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                            const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                            const rstl::ncrc_ptr< CSimpleGeomSceneNodeData >& data, const CTransform4f& xf,
                            bool active, const CColor4f& color, const uint& frame);
  ~CSimpleGeomSceneNodeProxy() override;
  void PushTransferData() override;

  void SetColorDiffuse(const CColor4f& color);
  void SetFrame(const uint& frame);
  bool GetBoundsIfChanged(CAABox& bounds);

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }

private:
  bool mColorChanged : 1;
  bool mFrameChanged : 1;
  bool mBoundsChanged : 1;
  CColor4f mColor;
  uint mFrame;
  CAABox mBounds;
};
CHECK_SIZEOF(CSimpleGeomSceneNodeProxy, 0xc8);
