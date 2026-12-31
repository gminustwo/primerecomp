#pragma once

#include "Kyoto/CObjectId.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CGraphicsTextureToken;
class CMaterialInstanceData;
class CScene;
class CVertexBlendContextSceneNode;
class CVertexBlendNodeData;

// The paint on the vertices of a scene's models, and the palette that it uses. The names of the fields are guesses.
class CSceneVertexBlendManager {
public:
  CSceneVertexBlendManager();
  ~CSceneVertexBlendManager();

  bool HasPaintData() const;
  void Update(CGraphicsDeviceContext& context, CScene& scene, CVertexBlendContextSceneNode& node);
  void TransferData(CGraphicsDeviceContext& context, CVertexBlendContextSceneNode& node);
  // Makes room for that many bytes; what comes back is needed for the others.
  uint RegisterMaterialPaintData(uint size);
  void UnregisterMaterialPaintData(uint handle);
  void UploadVertexBlendData(CGraphicsDeviceContext& context, uint handle,
                             const rstl::memory_array< const uchar >& data);
  rstl::rc_ptr< CMaterialInstanceData > BuildVertexBlendMaterial() const;

private:
  void UpdatePaletteStatic(const CVertexBlendNodeData& data);

  rstl::ncrc_ptr< CGraphicsTextureToken > mTexture;
  rstl::vector< uchar > mLastSlice; // room for one that isn't full
  rstl::vector< uint > mHandles;    // by their slices
  rstl::reserved_vector< CObjectId, 3 > mPaletteIds;
  CObjectId mRequesterId;
  int mObjectStoreId;
  int mPalette; // -1: none
};
CHECK_SIZEOF(CSceneVertexBlendManager, 0x80);
