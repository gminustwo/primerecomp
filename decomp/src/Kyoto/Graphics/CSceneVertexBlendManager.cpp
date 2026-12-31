#include "Kyoto/Graphics/CSceneVertexBlendManager.hpp"

#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CStoreManager.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsTokenFactory.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/CVertexBlendContextSceneNode.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/Graphics/NVertexBlend.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Math/CAABox3i.hpp"
#include "Kyoto/Math/CVector3i.hpp"

CSceneVertexBlendManager::CSceneVertexBlendManager()
: mPaletteIds(3, CObjectId::Invalid()), mRequesterId(CObjectId::Invalid()), mObjectStoreId(-1), mPalette(-1) {}

CSceneVertexBlendManager::~CSceneVertexBlendManager() {}

bool CSceneVertexBlendManager::HasPaintData() const { return mHandles.size() != 0; }

void CSceneVertexBlendManager::Update(CGraphicsDeviceContext&, CScene&, CVertexBlendContextSceneNode& node) {
  UpdatePaletteStatic(node.NodeData());
}

void CSceneVertexBlendManager::TransferData(CGraphicsDeviceContext&, CVertexBlendContextSceneNode& node) {
  UpdatePaletteStatic(node.NodeData());
}

// Only seen inlined: the name is a guess.
static inline rstl::ncrc_ptr< CGraphicsTextureToken > build_texture(const SBuildTextureParams& params) {
  rstl::ncrc_ptr< CGraphicsTextureToken > texture = CGraphicsTokenFactory::BuildTextureResourceToken();
  if (!CGraphicsServerDevice::BuildTextureResource(*texture, params)) {
    return rstl::ncrc_ptr< CGraphicsTextureToken >();
  }
  return texture;
}

uint CSceneVertexBlendManager::RegisterMaterialPaintData(uint size) {
  if (mTexture.get() == nullptr) {
    mHandles.reserve(NVertexBlend::skVertexBlendTextureSlices);
    mTexture = build_texture(SBuildTextureParams(
        kTT_2DArray, kTFmt_R8Uint, kMS_1, NVertexBlend::skVertexBlendTextureDim, NVertexBlend::skVertexBlendTextureDim,
        NVertexBlend::skVertexBlendTextureSlices, 0xff, 4, 0,
        SBuildTextureSamplerParams::Simple(ETextureFilter(0), ETextureWrap(1), ETextureWrap(1), ETextureWrap(0),
                                           SBuildTextureSamplerParams::skDefaultBorder)));
    mLastSlice.resize(NVertexBlend::skVertexBlendTextureSize);
  }
  uint slices = size / NVertexBlend::skVertexBlendTextureSize;
  if (size % NVertexBlend::skVertexBlendTextureSize != 0) {
    ++slices;
  }
  const ushort count = slices;
  if (mHandles.size() == 0) {
    const uint handle = NVertexBlend::make_material_paint_handle(0, count);
    mHandles.push_back(handle);
    return handle;
  }
  const ushort end = NVertexBlend::get_end_slice_index_from_handle(mHandles[mHandles.size() - 1]);
  if (end + count < NVertexBlend::skVertexBlendTextureSlices) {
    const uint handle = NVertexBlend::make_material_paint_handle(end, end + count);
    mHandles.push_back(handle);
    return handle;
  }
  // Something may have gone in the middle.
  for (rstl::vector< uint >::iterator it = mHandles.begin() + 1; it != mHandles.end(); ++it) {
    const ushort before = NVertexBlend::get_end_slice_index_from_handle(*(it - 1));
    const ushort after = NVertexBlend::get_start_slice_index_from_handle(*it);
    if (after - before >= count) {
      // The game's mistake: the end should be before + count.
      const uint handle = NVertexBlend::make_material_paint_handle(before, count);
      mHandles.insert(it, handle);
      return handle;
    }
  }
  return NVertexBlend::skInvalidBlendDataHandle;
}

void CSceneVertexBlendManager::UnregisterMaterialPaintData(uint handle) {
  for (rstl::vector< uint >::iterator it = mHandles.begin(); it != mHandles.end(); ++it) {
    if (*it == handle) {
      *it = mHandles[mHandles.size() - 1];
      mHandles.pop_back();
      return;
    }
  }
}

void CSceneVertexBlendManager::UploadVertexBlendData(CGraphicsDeviceContext& context, uint handle,
                                                     const rstl::memory_array< const uchar >& data) {
  uint left = data.size();
  uint slice = NVertexBlend::get_start_slice_index_from_handle(handle);
  const uint dim = NVertexBlend::skVertexBlendTextureDim;
  const CAABox3i box(CVector3i::FromXYZ(0, 0, 0), CVector3i::FromXYZ(dim, dim, 1));
  const uint size = NVertexBlend::skVertexBlendTextureSize;
  uint at = 0;
  while (left >= size) {
    mTexture->UpdateFromMemory(context, data.begin() + at, dim, size, 0, slice, box);
    ++slice;
    left -= size;
    at += size;
  }
  if (left != 0) {
    CBasics::FastMemCopy(mLastSlice.data(), data.begin() + at, left);
    mTexture->UpdateFromMemory(context, mLastSlice.data(), dim, size, 0, slice, box);
  }
}

rstl::rc_ptr< CMaterialInstanceData > CSceneVertexBlendManager::BuildVertexBlendMaterial() const {
  if (mPalette == 0) {
    rstl::reserved_vector< TCachedToken< CGraphicsTextureToken >, 3 > palette;
    const int store = mObjectStoreId;
    for (int i = 0; i < 3; ++i) {
      const rstl::optional_object< CToken > token =
          CStoreManager::GetObj(store, CObjectTag('TXTR', mPaletteIds[i], mRequesterId, nullptr));
      if (!token.valid()) {
        return rstl::rc_ptr< CMaterialInstanceData >();
      }
      palette.emplace_back(*token);
    }
    CMaterialInstanceDataBuilder builder;
    builder.AddTextureRaw(NVertexBlend::get_vertex_paint_mesh_data_id(), mTexture)
        .AddTextureToken(NVertexBlend::get_vertex_paint_diffuse_palette_id(), palette[0], STextureUsageInfo())
        .AddTextureToken(NVertexBlend::get_vertex_paint_normal_palette_id(), palette[1], STextureUsageInfo())
        .AddTextureToken(NVertexBlend::get_vertex_paint_specular_palette_id(), palette[2], STextureUsageInfo());
    return rstl::rc_ptr< CMaterialInstanceData >(builder.Finalize(skUnknownMaterialId, TMaterialFlags()).release());
  }
  return rstl::rc_ptr< CMaterialInstanceData >();
}

// Only seen inlined: the name is a guess.
static inline bool same_ids(const CVertexBlendNodeData::TPaletteIds& a, const CVertexBlendNodeData::TPaletteIds& b) {
  if (a.size() != b.size()) {
    return false;
  }
  for (int i = 0; i < a.size(); ++i) {
    if (a[i] != b[i]) {
      return false;
    }
  }
  return true;
}

void CSceneVertexBlendManager::UpdatePaletteStatic(const CVertexBlendNodeData& data) {
  if (data.GetPaletteType() != NVertexBlend::kPRT_ObjectStore) {
    return;
  }
  const CVertexBlendNodeData::TPaletteIds& ids = data.GetPaletteIds();
  if (same_ids(mPaletteIds, ids)) {
    return;
  }
  const bool valid = data.GetRequesterId() != CObjectId::Invalid() && ids[0] != CObjectId::Invalid() &&
                     ids[1] != CObjectId::Invalid() && ids[2] != CObjectId::Invalid();
  mPalette = valid ? 0 : -1;
  mObjectStoreId = valid ? data.GetObjectStoreId() : NVertexBlend::skInvalidObjectStoreId;
  mPaletteIds = ids;
  mRequesterId = data.GetRequesterId();
  if (!valid) {
    mTexture = rstl::ncrc_ptr< CGraphicsTextureToken >();
  }
}
