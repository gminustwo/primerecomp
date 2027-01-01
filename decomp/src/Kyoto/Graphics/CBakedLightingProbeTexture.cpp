#include "Kyoto/Graphics/CBakedLightingProbeTexture.hpp"

#include "Kyoto/Graphics/CBakedLightingContextSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/Materials/CBakedLightingProbeTextureMaterialData.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Threads/CThread.hpp"
#include "rstl/reserve_more.hpp"

#include <float.h>
#include <libm.h>

static const ETextureFormat skLayerFormats[] = {kTFmt_Bc6hUfloat, kTFmt_Bc6hUfloat, kTFmt_Bc1Unorm,
                                                kTFmt_Bc1Unorm,   kTFmt_Bc1Unorm,   kTFmt_Bc1Unorm};

// The names of these are guesses.
static inline int divide_floor(int a, int b) { return a < 0 ? (a + 1) / b - 1 : a / b; }

static inline CVector3i divide_floor(const CVector3i& a, const SSparseTextureTileLayout& b) {
  return CVector3i::FromXYZ(divide_floor(a.GetX(), b.mWidth), divide_floor(a.GetY(), b.mHeight),
                            divide_floor(a.GetZ(), b.mDepth));
}

static inline int greatest_common_divisor(int a, int b) {
  a = a < 0 ? -a : a;
  b = b < 0 ? -b : b;
  while (b != 0) {
    const int rest = a % b;
    a = b;
    b = rest;
  }
  return a;
}

static inline int least_common_multiple(int a, int b) { return a * b / greatest_common_divisor(a, b); }

static inline int round_to_texel(float v) { return int(__builtin_floorf(v + 0.5f)); }

static inline ulong pack_coordinate(int v) { return ulong((v < 0 ? -v : v) & 0xfffff) | ulong(v > 0) << 20; }

CBakedLightingProbeTexture::SLayerVirtualTextureStats::SLayerVirtualTextureStats()
: mTiles(CAABox3i::skNullBox), mTileBytes(0), mTilesPerRow(0), mTilesPerSlice(0) {}

CBakedLightingProbeTexture::SLayerVirtualTextureStats::SLayerVirtualTextureStats(const CAABox3i& texels,
                                                                                 ETextureFormat format,
                                                                                 const SSparseTextureTileLayout& tile)
: mTiles(divide_floor(texels.GetMinPoint(), tile), divide_floor(texels.GetMaxPoint(), tile)) {
  const CVector3i size = CVector3i::FromXYZ(tile.mWidth, tile.mHeight, tile.mDepth);
  const uint blockBytes = NTextureFormat::get_bytes_per_block(format);
  const CVector2i block = NTextureFormat::get_block_pixel_dimensions(format);
  mTileBytes = ulong(long(size.GetZ())) * blockBytes *
               ulong(long((size.GetX() + block.GetX() - 1) / block.GetX())) *
               ulong(long((size.GetY() + block.GetY() - 1) / block.GetY()));
  const int width = mTiles.GetMaxPoint().GetX() - mTiles.GetMinPoint().GetX() + 1;
  const int height = mTiles.GetMaxPoint().GetY() - mTiles.GetMinPoint().GetY() + 1;
  mTilesPerRow = ulong(long(width));
  mTilesPerSlice = ulong(long(height) * long(width));
}

SVirtualTextureMappingRequest
CBakedLightingProbeTexture::SLayerVirtualTextureStats::BuildVirtualTextureMappingRequest(
    const rstl::ncrc_ptr< CGraphicsTextureToken >& texture, const CVector3i& tile) const {
  const uint x = uint(tile.GetX() - mTiles.GetMinPoint().GetX());
  const uint y = uint(tile.GetY() - mTiles.GetMinPoint().GetY());
  const uint z = uint(tile.GetZ() - mTiles.GetMinPoint().GetZ());
  return SVirtualTextureMappingRequest(texture.get(), (x + mTilesPerRow * y + mTilesPerSlice * z) * mTileBytes, x, y, z,
                                       mTileBytes);
}

SVirtualTextureMappingRequest
CBakedLightingProbeTexture::SLayerVirtualTextureStats::BuildVirtualTextureUnmappingRequest(const CVector3i& tile) const {
  return BuildVirtualTextureMappingRequest(rstl::ncrc_ptr< CGraphicsTextureToken >(), tile);
}

CBakedLightingProbeTexture::SLayerPhysicalTileEntry::SLayerPhysicalTileEntry()
: mNode(uint(-1)), mPriority(0), mGroup(0), mMapped(false) {}

CBakedLightingProbeTexture::SLayerPhysicalTileEntry::SLayerPhysicalTileEntry(
    const SBakedLightingProbeLayerPhysicalTile& tile, const TNodeId& node, int priority, uchar group)
: mTile(tile), mNode(node), mPriority(priority), mGroup(group), mMapped(false) {}

CBakedLightingProbeTexture::CBakedLightingProbeTexture()
: mWorldToProbes(CTransform4f::skIdentity)
, mWorldToTexels(CTransform4f::skIdentity)
, mTexelsToWorld(CTransform4f::skIdentity)
, mTexelsToTexture(CTransform4f::skIdentity)
, mWorldToTexture(CTransform4f::skIdentity)
, mCurrentRequests(0)
, mBounds(CAABox::skInvertedBox)
, mScale(0.f)
, mInitialized(false) {}

CBakedLightingProbeTexture::CBakedLightingProbeTexture(CBakedLightingProbeTexture&& other) = default;

CBakedLightingProbeTexture& CBakedLightingProbeTexture::operator=(CBakedLightingProbeTexture&& other) = default;

CBakedLightingProbeTexture::~CBakedLightingProbeTexture() {
  while (mJob.get() != nullptr && !mJob->IsComplete()) {
    CThread::SleepCurrentThread(1);
  }
}

bool CBakedLightingProbeTexture::Initialize(const CTransform4f& worldToProbes, const CAABox& bounds, float scale) {
  if (mInitialized) {
    Destroy();
  }
  const SSparseTextureTileLayout layouts[kLayers] = {
      SSparseTextureTileLayout(64, 64, 16),  SSparseTextureTileLayout(64, 64, 16),
      SSparseTextureTileLayout(128, 64, 16), SSparseTextureTileLayout(128, 64, 16),
      SSparseTextureTileLayout(128, 64, 16), SSparseTextureTileLayout(128, 64, 16)};
  // What is a whole number of tiles in each texture.
  SSparseTextureTileLayout step = layouts[0];
  for (int i = 1; i < kLayers; ++i) {
    const SSparseTextureTileLayout layout = layouts[i];
    SSparseTextureTileLayout both;
    both.mWidth = least_common_multiple(step.mWidth, layout.mWidth);
    both.mHeight = least_common_multiple(step.mHeight, layout.mHeight);
    both.mDepth = least_common_multiple(step.mDepth, layout.mDepth);
    step = both;
  }

  const CVector3f& low = bounds.GetMinPoint();
  const CVector3f& high = bounds.GetMaxPoint();
  const CVector3i min = CVector3i::FromXYZ(round_to_texel(low.GetX() * scale), round_to_texel(low.GetY() * scale),
                                           round_to_texel(low.GetZ() * scale));
  const float highX = nextafterf(high.GetX(), -FLT_MAX);
  const float highY = nextafterf(high.GetY(), -FLT_MAX);
  const float highZ = nextafterf(high.GetZ(), -FLT_MAX);
  const CVector3i max =
      CVector3i::FromXYZ(round_to_texel(highX * scale), round_to_texel(highY * scale), round_to_texel(highZ * scale));
  const CVector3i minStep = divide_floor(min, step);
  const CVector3i maxStep = divide_floor(max, step);
  const CAABox3i texels(CVector3i::FromXYZ(minStep.GetX() * step.mWidth, minStep.GetY() * step.mHeight,
                                           minStep.GetZ() * step.mDepth),
                        CVector3i::FromXYZ((maxStep.GetX() + 1) * step.mWidth - 1,
                                           (maxStep.GetY() + 1) * step.mHeight - 1,
                                           (maxStep.GetZ() + 1) * step.mDepth - 1));
  const CVector3i size = texels.GetMaxPoint() - texels.GetMinPoint() + CVector3i::skOneVector;

  for (int i = 0; i < kLayers; ++i) {
    const ETextureFormat format = skLayerFormats[i];
    mStats[i] = SLayerVirtualTextureStats(texels, format, layouts[i]);
    SBuildTextureSamplerParams sampler = SBuildTextureSamplerParams::Simple(
        ETextureFilter(1), ETextureWrap(4), SBuildTextureSamplerParams::skDefaultBorder);
    sampler.mBorder = ETextureBorder(1);
    rstl::ncrc_ptr< CGraphicsTextureToken > texture = CGraphicsUtil::BuildTexture(
        SBuildTextureParams(kTT_3D, format, EMultiSample(0), uint(size.GetX()), uint(size.GetY()), uint(size.GetZ()), 1,
                            0xa1, 0, sampler));
    mTextures[i] = rstl::move(texture);
  }

  const float unit = 1.f / scale;
  const CVector3f minTexel(float(texels.GetMinPoint().GetX()), float(texels.GetMinPoint().GetY()),
                           float(texels.GetMinPoint().GetZ()));
  const CVector3f maxTexel(float(texels.GetMaxPoint().GetX()), float(texels.GetMaxPoint().GetY()),
                           float(texels.GetMaxPoint().GetZ()));
  mWorldToProbes = worldToProbes;
  mWorldToTexels = CTransform4f::Scale(scale) * mWorldToProbes;
  mTexelsToWorld = mWorldToTexels.GetInverse();
  mTexelsToTexture =
      CTransform4f::Scale(CVector3f(FastReciprocalF(float(size.GetX())), FastReciprocalF(float(size.GetY())),
                                    FastReciprocalF(float(size.GetZ())))) *
      CTransform4f::Translate(
          CVector3f(-(minTexel.GetX() - 0.5f), -(minTexel.GetY() - 0.5f), -(minTexel.GetZ() - 0.5f)));
  mWorldToTexture = mTexelsToTexture * mWorldToTexels;
  mBounds = CAABox(CVector3f(unit * minTexel.GetX(), unit * minTexel.GetY(), unit * minTexel.GetZ()),
                   CVector3f(unit * maxTexel.GetX(), unit * maxTexel.GetY(), unit * maxTexel.GetZ()));
  mScale = scale;
  mMaterial.reset(new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(7))
                      TMaterialInstanceData_TypedSingle< CBakedLightingProbeTextureMaterialData >(
                          skUnknownMaterialId, TMaterialFlags(), kMDI_BLPT));
  mInitialized = true;
  return true;
}

bool CBakedLightingProbeTexture::Destroy() {
  *this = CBakedLightingProbeTexture();
  return true;
}

void CBakedLightingProbeTexture::Update(CGraphicsDeviceContext& context, const CTransform4f& camera,
                                        const rstl::optional_object< uchar >& group) {
  if (group.valid() && (group.valid() != mGroup.valid() || *group != *mGroup)) {
    EnsureGroupIdTilesActive(*group);
  }
  mGroup = group;
  ApplyVirtualTextureMappingRequests(context);
  UpdateBakedProbeTexMaterial(camera);
}

void CBakedLightingProbeTexture::EnsureGroupIdTilesActive(uchar group) {
  for (TTiles& tiles : mTiles) {
    const ulong count = ulong(long(tiles.size()));
    for (ulong i = 0; i < count; ++i) {
      SLayerPhysicalTileEntry& entry = tiles.values()[i];
      if (entry.mGroup != group || entry.mMapped) {
        continue;
      }
      SLayerPhysicalTileEntry* old = nullptr;
      for (SLayerPhysicalTileEntry& other : tiles.find_all_sorted(tiles.keys()[i])) {
        if (other.mMapped && entry.mPriority >= other.mPriority) {
          old = &other;
          break;
        }
      }
      if (old != nullptr) {
        AddVirtualTextureReplaceMappingRequest(entry, *old);
      } else {
        AddVirtualTextureMappingRequest(entry);
      }
    }
  }
}

void CBakedLightingProbeTexture::ApplyVirtualTextureMappingRequests(CGraphicsDeviceContext&) {
  int count = 0;
  for (const rstl::vector< SVirtualTextureMappingRequest, TAlloc >& requests : mRequests[mCurrentRequests]) {
    count |= requests.size();
  }
  if (count == 0) {
    return;
  }
  if (mJob.get() == nullptr) {
    mJob.reset(NEW CVirtualTextureMappingJob());
  } else if (!mJob->IsComplete()) {
    return;
  }
  mJob->PerformReset();
  mJob->mTextures = &mTextures;
  mJob->mRequests = &mRequests[mCurrentRequests];
  NJobSystem::kernel_priority_manager().Enqueue(*mJob);
  mCurrentRequests ^= 1;
}

void CBakedLightingProbeTexture::UpdateBakedProbeTexMaterial(const CTransform4f& camera) {
  CBakedLightingProbeTextureMaterialData* const data =
      static_cast< CBakedLightingProbeTextureMaterialData* >(mMaterial->ComplexData(kMDI_BLPT));
  if (data == nullptr) {
    return;
  }
  CTransform4f worldToView;
  CGraphicsMath::CreateNativeWorldToView(camera, worldToView);
  const CTransform4f viewToWorld = worldToView.GetInverse();
  const CTransform4f inverseTranspose = viewToWorld.GetInverseTranspose();
  data->SetTransforms(mWorldToTexture * viewToWorld, inverseTranspose);
  data->Textures() = mTextures;
}

bool CBakedLightingProbeTexture::IsInitialized() const { return mInitialized; }

bool CBakedLightingProbeTexture::HasValidData() const { return !mTiles[0].empty(); }

void CBakedLightingProbeTexture::OnRegisterContextNode(const CBakedLightingContextSceneNode& node) {
  if (node.GetStorage() == nullptr) {
    return;
  }
  const CBakedLightingUniformProbeStorage* const storage =
      static_cast< const CBakedLightingUniformProbeStorage* >(node.GetStorage()->GetBakedLightingProbeStorage());
  for (const SBakedLightingProbeLayerPhysicalTile& tile : storage->GetProbeLayerPhysicalTiles()) {
    const ulong key = BuildTileKey(tile.mTile);
    SLayerPhysicalTileEntry entry(tile, node.GetId(), node.GetPriority(), node.GetGroup());
    SLayerPhysicalTileEntry* old = nullptr;
    for (SLayerPhysicalTileEntry& other : mTiles[tile.mLayer].find_all_sorted(key)) {
      if (other.mMapped) {
        old = &other;
        break;
      }
    }
    if (old == nullptr) {
      AddVirtualTextureMappingRequest(entry);
    } else if (old->mPriority < node.GetPriority()) {
      AddVirtualTextureReplaceMappingRequest(entry, *old);
    }
    mTiles[tile.mLayer].insert_sorted(key, static_cast< const SLayerPhysicalTileEntry& >(entry));
  }
}

ulong CBakedLightingProbeTexture::BuildTileKey(const CVector3i& tile) {
  return pack_coordinate(tile.GetX()) | pack_coordinate(tile.GetY()) << 21 | pack_coordinate(tile.GetZ()) << 42;
}

void CBakedLightingProbeTexture::AddVirtualTextureReplaceMappingRequest(SLayerPhysicalTileEntry& entry,
                                                                        SLayerPhysicalTileEntry& old) {
  old.mMapped = false;
  AddVirtualTextureMappingRequest(entry);
}

void CBakedLightingProbeTexture::AddVirtualTextureMappingRequest(SLayerPhysicalTileEntry& entry) {
  const SLayerVirtualTextureStats& stats = mStats[entry.mTile.mLayer];
  if (stats.mTiles.PointInside(entry.mTile.mTile)) {
    const SVirtualTextureMappingRequest request =
        stats.BuildVirtualTextureMappingRequest(entry.mTile.mTexture, entry.mTile.mTile);
    rstl::vector< SVirtualTextureMappingRequest, TAlloc >& requests = mRequests[mCurrentRequests][entry.mTile.mLayer];
    rstl::reserve_more(requests, 1);
    requests.push_back(request);
  }
  entry.mMapped = true;
}

void CBakedLightingProbeTexture::OnUnRegisterContextNode(const CBakedLightingContextSceneNode& node) {
  if (node.GetStorage() == nullptr) {
    return;
  }
  const TNodeId id = node.GetId();
  for (TTiles& tiles : mTiles) {
    tiles.remove_if([&id, &tiles, this](ulong key, SLayerPhysicalTileEntry& entry) {
      if (entry.mNode != id) {
        return false;
      }
      if (entry.mMapped) {
        // The best of the others takes its place.
        SLayerPhysicalTileEntry* best = nullptr;
        for (SLayerPhysicalTileEntry& other : tiles.find_all_sorted(key)) {
          if (other.mNode != id && (best == nullptr || other.mPriority > best->mPriority)) {
            best = &other;
          }
        }
        if (best != nullptr) {
          AddVirtualTextureReplaceMappingRequest(*best, entry);
        } else {
          AddVirtualTextureUnmappingRequest(entry);
        }
      }
      return true;
    });
  }
}

const CTransform4f& CBakedLightingProbeTexture::GetWorldToTextureSpace() const { return mWorldToTexture; }

const rstl::ncrc_ptr< CGraphicsTextureToken >& CBakedLightingProbeTexture::GetProbeAmbientTexture() const {
  return mTextures[0];
}

rstl::memory_array< const rstl::ncrc_ptr< CGraphicsTextureToken > >
CBakedLightingProbeTexture::GetProbeTexturePtrs() const {
  return rstl::memory_array< const rstl::ncrc_ptr< CGraphicsTextureToken > >(mTextures.data(), kLayers);
}

const CMaterialInstanceData* CBakedLightingProbeTexture::GetBakedProbeTexMaterial() const { return mMaterial.get(); }

void CBakedLightingProbeTexture::AddVirtualTextureUnmappingRequest(SLayerPhysicalTileEntry& entry) {
  const SLayerVirtualTextureStats& stats = mStats[entry.mTile.mLayer];
  if (stats.mTiles.PointInside(entry.mTile.mTile)) {
    const SVirtualTextureMappingRequest request = stats.BuildVirtualTextureUnmappingRequest(entry.mTile.mTile);
    rstl::vector< SVirtualTextureMappingRequest, TAlloc >& requests = mRequests[mCurrentRequests][entry.mTile.mLayer];
    rstl::reserve_more(requests, 1);
    requests.push_back(request);
  }
  entry.mMapped = false;
}

CBakedLightingProbeTexture::CVirtualTextureMappingJob::CVirtualTextureMappingJob()
: NJobSystem::CJob(NJobSystem::EJobClass(2), 0, 0), mTextures(nullptr), mRequests(nullptr) {}

CBakedLightingProbeTexture::CVirtualTextureMappingJob::~CVirtualTextureMappingJob() {}

NJobSystem::EJobResult CBakedLightingProbeTexture::CVirtualTextureMappingJob::PerformJob() {
  if (mTextures != nullptr && mRequests != nullptr) {
    TTextures& textures = *mTextures;
    TRequests& requests = *mRequests;
    for (int i = 0; i < kLayers; ++i) {
      CGraphicsTextureToken_NVN* const texture = static_cast< CGraphicsTextureToken_NVN* >(textures[i].get());
      if (texture != nullptr && !requests[i].empty()) {
        texture->MapVirtualTiles(
            rstl::memory_array< const SVirtualTextureMappingRequest >(requests[i].data(), requests[i].size()));
        requests[i].clear();
      }
    }
  }
  return NJobSystem::kJR_Done;
}

CBakedLightingProbeTextureMaterialData::CBakedLightingProbeTextureMaterialData(EMaterialDataId id)
: CMaterialData(id, kMDT_CPLX)
, mViewToTexture(CTransform4f::skIdentity)
, mViewToProbeSpaceInverseTranspose(CTransform4f::skIdentity) {}

CBakedLightingProbeTextureMaterialData::~CBakedLightingProbeTextureMaterialData() {}
