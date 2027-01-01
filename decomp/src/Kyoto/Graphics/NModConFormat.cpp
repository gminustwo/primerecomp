#include "Kyoto/Graphics/NModConFormat.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/FileSystem/CFileSystemRequest.hpp"
#include "Kyoto/Graphics/CRenderModel.hpp"
#include "Kyoto/Graphics/NBakedLighting.hpp"
#include "Kyoto/Graphics/NRenderUtil.hpp"
#include "Kyoto/Graphics/NModelFormat.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/IResourceReader.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/NAssetTypesList.hpp"
#include "Kyoto/Streams/CBufferedCompression.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/array_stream.hpp"

namespace NModConFormat {

const CFourCC k4CC_ModConAsset('M', 'C', 'O', 'N');
const CFourCC k4CC_ModConHeader('M', 'C', 'H', 'D');
const CFourCC k4CC_ModConVisualData('M', 'C', 'V', 'D');
const CFourCC k4CC_ModConVisualDataNonProduction('M', 'C', 'V', 'N');
const CFourCC k4CC_ModConCollisionData('M', 'C', 'C', 'D');
const CFourCC k4CC_ModConVertexBlendData('M', 'C', 'V', 'B');
const CFourCC k4CC_ModConCollisionDataNonProduction('M', 'C', 'C', 'N');
const CFourCC k4CC_ModConOcclusionDataNonProduction('M', 'C', 'O', 'D');
const CFourCC k4CC_ModConDecalData('M', 'C', 'D', 'D');
const CFourCC k4CC_ModConRenderCollisionData('M', 'C', 'R', 'C');
bool sLoadModels = true;
TCollisionTreeBuilder spCollisionTreeBuilderFn = nullptr;

static const uint skModConType = 'MCON';
static const uint skWorldModelType = 'WMDL';
static const uint skFirstVersionWithDecals = 19; // the name is a guess

uint QueryModConReaderVersion() { return NAssetTypesList::query_asset_type_info_by_type(skModConType)->mVersion; }

uint QueryModConWriterVersion() { return NAssetTypesList::query_asset_type_info_by_type(skModConType)->mWriterVersion; }

CModConVisual::CModConVisual(const CTransform4f& xf) : mTransform(xf) {}

CModConVisual::~CModConVisual() {}

CModConWorldVisual::CModConWorldVisual(const CObjectId& id, const CTransform4f& xf) : mId(id), mTransform(xf) {}

CModConWorldVisual::~CModConWorldVisual() {}

CModConDecal::CModConDecal(CInputStream& in)
: mId(in), mTransform(in), x40_(in.ReadUint16()), x44_(in.ReadReal32()), x48_(in.ReadUint16()), x4a_(in.ReadUint8()) {}

CModConDecal::~CModConDecal() {}

CModConCollision::CModConCollision(CInputStream& in) : mId(in), x10_(in), mTransform(in) {}

SModelVertexBlendData::SModelVertexBlendData() : x0_(0), x18_() {}

SModelVertexBlendData::SModelVertexBlendData(CInputStream& in) : x0_(in.ReadUint32()), x8_(in), x18_() {
  rstl::array< ushort, 8 >::FromStream(in, x18_);
}

void SModelVertexBlendData::PutTo(COutputStream& out) const {
  out.WriteUint32(x0_);
  x8_.PutTo(out);
  x18_.PutTo(out);
}

SNodeVertexBlendData::SNodeVertexBlendData() : x40_(0), x44_(0) {}

SNodeVertexBlendData::SNodeVertexBlendData(CInputStream& in)
: x0_(in), x10_(in), mModels(in), x30_(in), x40_(in.ReadUint32()), x44_(x30_.size()) {}

void SNodeVertexBlendData::PutTo(COutputStream& out) const {
  x0_.PutTo(out);
  x10_.PutTo(out);
  mModels.PutTo(out);
  x30_.PutTo(out);
  out.WriteUint32(x40_);
}

void* alloc_bitvector_for_cache_line(uint bits) { return __malloc_for_cache_line_private((bits + 7) >> 3); }

void clear_cache_aligned_memory(uchar* memory, uint len) { CBasics::FastZeroMemory(memory, len); }

void set_cache_aligned_memory(uchar* memory, uint len) { CBasics::FastMemSet(memory, 0xff, len); }

static inline float GetMaxInvScaleSquared(const CRenderModel& model, const CTransform4f& xf) {
  float scale = 1.f;
  if (!model.GetMaterialCache().AnyHasData(EMaterialDataId(40))) {
    scale = NRenderUtil::GetMaxAxisScale(xf);
    scale *= scale;
  }
  return FastReciprocalF(__builtin_fmaxf(scale, __FLT_EPSILON__));
}

float get_model_max_inv_scale_squared(const CRenderModel& model, const CTransform4f& xf) {
  return GetMaxInvScaleSquared(model, xf);
}

// Wind alone is simulated elsewhere.
bool should_storage_simulate(const CModelDataSourceStorage& storage) {
  return (storage.GetUsedPasses().GetBits() & 1) != 0 && storage.HasAnyExcluding({CFourCC('W', 'I', 'N', 'D')});
}

bool check_storage_allows_instancing(const CModelDataSourceStorage& storage, TMaterialDataMask allowed,
                                     const rstl::memory_array< const ushort >& meshes) {
  const CMeshMaterialInstanceData* data = &*storage.GetMeshMaterialData().begin();
  if (meshes.size() != 0 && data != nullptr) {
    for (const ushort mesh : meshes) {
      TMaterialDataMask other = data[mesh].GetDataMask();
      other.Remove(allowed);
      if (!other.IsEmpty()) {
        return false;
      }
    }
  }
  return true;
}

CModConRenderData::CModConRenderData()
: mMeshCount(0), mModelRefCount(0), mVisuals(nullptr), mOctreeRefCount(0), mOctree(nullptr), mTotalBounds(CAABox::skInvertedBox) {}

CModConRenderData::~CModConRenderData() {}

uchar CModConRenderData::SetupInstanceDataDescForConfig(TInstanceBufferTraits traits) {
  for (uint i = 0; i < uint(mConfigs.size()); ++i) {
    if (mConfigs[i].mTraits.GetBits() == traits.GetBits()) {
      return uchar(i);
    }
  }
  mConfigs.push_back(SInstanceConfig());
  SInstanceConfig& config = mConfigs.back();
  config.mTraits = traits;
  NRenderInstanced::CInstancingRegistration registration;
  NRenderInstanced::add_basic_instancing_components(registration, &config.mBaseSlot);
  registration.AddSerializationFunction(
      [](NRenderInstanced::CSerializationInfo& info, const void* context) {
        static_cast< const CModConRenderData* >(context)->WriteBaseInstancingComponents(info);
      },
      this);
  if (traits.Has(kIBT_BakedLighting)) {
    NBakedLighting::register_baked_lighting_texture_instancing_components(
        registration, config.mAtlasSlot,
        [](NRenderInstanced::CSerializationInfo& info, const void* context) {
          static_cast< const CModConRenderData* >(context)->WriteBakedLightingComponents(info);
        },
        this);
  }
  registration.FinalizeComponents(config.mDesc);
  return uchar(mConfigs.size() - 1);
}

template < typename T >
static inline T* AllocForCacheLine(uint count) {
  return static_cast< T* >(__malloc_for_cache_line_private(ulong(count) * sizeof(T)));
}

inline uchar* CModConRenderData::AllocBits() const {
  return static_cast< uchar* >(alloc_bitvector_for_cache_line(mModelRefCount));
}

static inline TMaterialDataMask MaskOf(EMaterialDataId a, EMaterialDataId b) {
  TMaterialDataMask mask;
  mask.Set(a);
  mask.Set(b);
  return mask;
}

// The meshes that get a level of detail may be drawn many at once when nothing else than this differs. The name is a guess.
static bool ModelAllowsInstancing(const CRenderModel& model, const CModelDataSourceStorage& storage) {
  static const TMaterialDataMask skAllowed = MaskOf(kMDI_LIT, kMDI_WIND);
  bool allowed = true;
  long count = 0;
  for (const SRenderModelLOD& lod : model.GetLods()) {
    const rstl::memory_array< const ushort >& meshes = lod.mMeshes[kMG_Unsorted];
    count += meshes.size();
    if (!check_storage_allows_instancing(storage, skAllowed, meshes)) {
      allowed = false;
    }
  }
  return allowed && count != 0;
}

inline CModConRenderData::TInstanceBufferTraits CModConRenderData::PickTraits(uint index) const {
  TInstanceBufferTraits traits;
  if (mAtlasLookups.size() != 0) {
    const CRenderModel& model = *mModels.get()[mModelIndices[index]];
    if (mAtlasLookups[index].IsValid() && model.GetMaterialCache().AnyHasFlag(kMF_MFLB)) {
      traits.Set(kIBT_BakedLighting, true);
    }
  }
  return traits;
}

static inline void SetBit(uchar* bits, uint index, bool on) {
  uchar& byte = bits[index >> 3];
  const uchar bit = uchar(1 << (index & 7));
  byte = on ? byte | bit : byte & ~bit;
}

inline void CModConRenderData::SetMirrored(uint index, bool mirrored) {
  SetBit(mMirrored.get(), index, mirrored);
}

void CModConRenderData::Allocate(const rstl::memory_array< const CToken >& models,
                                 const rstl::memory_array< const CColor4f >& colors,
                                 const rstl::memory_array< const uchar >& shadowCasters,
                                 const rstl::memory_array< const ushort >& modelIndices,
                                 const rstl::memory_array< const ushort >& colorIndices,
                                 const rstl::memory_array< const uchar >& gBufferFlags,
                                 const rstl::memory_array< const uchar >& lodBiases,
                                 const rstl::memory_array< const CModConVisual >& visuals,
                                 const rstl::memory_array< const NBakedLighting::SAtlasLookup >& atlasLookups,
                                 uint octreeRefCount, const CRenderOctree* octree, ERebuildActiveBits rebuildActive,
                                 const CTransform4f& xf) {
  mVisuals = visuals.begin();
  mModelRefCount = uint(visuals.size());
  mTransforms.reset(AllocForCacheLine< CTransform4f >(mModelRefCount));
  mBounds.reset(AllocForCacheLine< CAABox >(mModelRefCount));
  mCenters.reset(AllocForCacheLine< CVector3f >(mModelRefCount));
  mRadiiSquared.reset(AllocForCacheLine< float >(mModelRefCount));
  mInvScalesSquared.reset(AllocForCacheLine< float >(mModelRefCount));
  mLods.reset(AllocForCacheLine< uchar >(mModelRefCount));
  mSeenRefs.reset(AllocBits());
  mVisibleRefs.reset(AllocBits());
  mContextRefs.reset(AllocBits());
  mFirstVisibleRefs.reset(AllocBits());
  mNoRefs.reset(AllocBits());
  CBasics::FastZeroMemory(mNoRefs.get(), BitBytes());
  if (rebuildActive == kRAB_Yes) {
    mActive.reset(AllocBits());
    CBasics::FastMemSet(mActive.get(), 0xff, BitBytes());
  }
  mInstancedRefs[0].reset(AllocBits());
  CBasics::FastZeroMemory(mInstancedRefs[0].get(), BitBytes());
  mInstancedRefs[1].reset(AllocBits());
  CBasics::FastZeroMemory(mInstancedRefs[1].get(), BitBytes());
  mInstancedRefs[2].reset(AllocBits());
  CBasics::FastZeroMemory(mInstancedRefs[2].get(), BitBytes());
  mConfigIndices[0].reset(AllocForCacheLine< uchar >(mModelRefCount));
  mConfigIndices[1].reset(AllocForCacheLine< uchar >(mModelRefCount));
  mConfigIndices[2].reset(AllocForCacheLine< uchar >(mModelRefCount));
  mMirrored.reset(AllocBits());
  CBasics::FastZeroMemory(mMirrored.get(), BitBytes());

  mMeshCount = uint(models.size());
  mModels.reset(static_cast< const CRenderModel** >(CMemory::Alloc(ulong(mMeshCount) * sizeof(const CRenderModel*),
                                                                   IAllocator::kHI_None, IAllocator::kSC_Default, 8,
                                                                   "NA", "CRenderModel const*")));
  mModelRefRanges.reset(AllocForCacheLine< TModelRefRange >(mMeshCount));
  mLodMasks.reset(AllocForCacheLine< uchar >(mMeshCount));

  mColors = colors;
  mShadowCasters = shadowCasters;
  mGBufferFlags = gBufferFlags;
  mModelIndices = modelIndices;
  mColorIndices = colorIndices;
  mLodBiases = lodBiases;
  mAtlasLookups = atlasLookups;
  mOctreeRefCount = octreeRefCount;
  mOctree = octree;

  for (uint i = 0; i < mMeshCount; ++i) {
    mModels.get()[i] = TToken< CRenderModel >(models[i]).GetT();
    mModelRefRanges.get()[i].first = 0xffffffff;
    mModelRefRanges.get()[i].second = 0;
  }

  CBasics::FastZeroMemory(mContextRefs.get(), BitBytes());
  CBasics::FastZeroMemory(mFirstVisibleRefs.get(), BitBytes());
  mStorages.clear();
  mStorages.reserve(mModelRefCount);
  mTotalBounds = CAABox::skInvertedBox;
  mTraits = NMaterialInstance::TTraits();

  uint simulated = 0;
  for (uint i = 0; i < mModelRefCount; ++i) {
    const CTransform4f& local = mVisuals[i].mTransform;
    const ushort modelIndex = mModelIndices[i];
    const CRenderModel& model = *mModels.get()[modelIndex];
    TModelRefRange& range = mModelRefRanges.get()[modelIndex];
    range.first = i < range.first ? i : range.first;
    range.second = i + 1 > range.second ? i + 1 : range.second;
    const CTransform4f world = xf * local;
    mTransforms.get()[i] = world;
    SetMirrored(i, CMath::IsTransformMirrored(local));
    mBounds.get()[i] = model.GetBounds().GetTransformedAABox(world);
    mCenters.get()[i] = mBounds.get()[i].GetCenterPoint();
    mRadiiSquared.get()[i] = mBounds.get()[i].GetBoundingRadiusSquared();
    mInvScalesSquared.get()[i] = GetMaxInvScaleSquared(model, world);
    mTotalBounds.AccumulateBounds(mBounds.get()[i].GetMinPoint());
    mTotalBounds.AccumulateBounds(mBounds.get()[i].GetMaxPoint());
    mTraits = NMaterialInstance::TTraits(mTraits.GetBits() | model.GetMaterialCache().GetTraits().GetBits());

    CModelDataSourceInstance::TMaterials materials(ulong(model.GetMeshes().size()),
                                                   CMeshMaterialInstanceDataFramework());
    mStorages.push_back(CModelDataSourceStorage());
    mStorages.back().Rebuild(mSourceManager, model, materials);
    if (should_storage_simulate(mStorages.back())) {
      ++simulated;
    }
    const CModelDataSourceInstance::TPasses passes = mStorages.back().GetUsedPasses();
    SetBit(mFirstVisibleRefs.get(), i, passes.Has(CModelDataSourceInstance::kP_FirstVisible));
    SetBit(mContextRefs.get(), i, passes.Has(CModelDataSourceInstance::kP_Context));
    const bool instancing = ModelAllowsInstancing(model, mStorages.back());
    SetBit(mInstancedRefs[0].get(), i, instancing);
    SetBit(mInstancedRefs[1].get(), i, instancing);
    SetBit(mInstancedRefs[2].get(), i, instancing);
  }

  mSimulated.clear();
  if (simulated != 0) {
    mSimulated.reserve(simulated);
    for (uint i = 0; i < mModelRefCount; ++i) {
      if (should_storage_simulate(mStorages[i])) {
        mSimulated.push_back(SSimulatedStorage{&mStorages[i], i});
      }
    }
  }

  mConfigs.clear();
  for (uint i = 0; i < mModelRefCount; ++i) {
    mConfigIndices[0].get()[i] = SetupInstanceDataDescForConfig(PickTraits(i));
  }
  for (uint i = 0; i < mModelRefCount; ++i) {
    mConfigIndices[1].get()[i] = SetupInstanceDataDescForConfig(PickTraits(i));
  }
  for (uint i = 0; i < mModelRefCount; ++i) {
    PickTraits(i); // not used: shadows need no light
    mConfigIndices[2].get()[i] = SetupInstanceDataDescForConfig(TInstanceBufferTraits());
  }
}

void CModConRenderData::Reset(const CTransform4f& xf) {
  if (mActive.get() != nullptr) {
    CBasics::FastMemSet(mActive.get(), 0xff, BitBytes());
  }
  mSourceManager.ResetToInitialState();
  for (CModelDataSourceStorage& storage : mStorages) {
    storage.ResetToInitialState();
  }
  mTotalBounds = CAABox::skInvertedBox;
  CBasics::FastZeroMemory(mMirrored.get(), BitBytes());
  for (uint i = 0; i < mModelRefCount; ++i) {
    const CRenderModel& model = *mModels.get()[mModelIndices[i]];
    const CTransform4f& local = mVisuals[i].mTransform;
    const CTransform4f world = xf * local;
    mTransforms.get()[i] = world;
    SetMirrored(i, CMath::IsTransformMirrored(local));
    mBounds.get()[i] = model.GetBounds().GetTransformedAABox(world);
    mCenters.get()[i] = mBounds.get()[i].GetCenterPoint();
    mRadiiSquared.get()[i] = mBounds.get()[i].GetBoundingRadiusSquared();
    mInvScalesSquared.get()[i] = GetMaxInvScaleSquared(model, world);
    mTotalBounds.AccumulateBounds(mBounds.get()[i].GetMinPoint());
    mTotalBounds.AccumulateBounds(mBounds.get()[i].GetMaxPoint());
  }
}

void CModConRenderData::UpdateTransform(const CTransform4f& oldXf, const CTransform4f& newXf) {
  const CTransform4f change = newXf * oldXf.GetInverse();
  for (uint i = 0; i < mModelRefCount; ++i) {
    const CRenderModel& model = *mModels.get()[mModelIndices[i]];
    CTransform4f& xf = mTransforms.get()[i];
    CAABox& bounds = mBounds.get()[i];
    xf = change * xf;
    bounds = model.GetBounds().GetTransformedAABox(xf);
    mCenters.get()[i] = bounds.GetCenterPoint();
    mRadiiSquared.get()[i] = bounds.GetBoundingRadiusSquared();
    mInvScalesSquared.get()[i] = GetMaxInvScaleSquared(model, xf);
    SetMirrored(i, CMath::IsTransformMirrored(xf));
    mTotalBounds.AccumulateBounds(bounds.GetMinPoint());
    mTotalBounds.AccumulateBounds(bounds.GetMaxPoint());
  }
  RebuildTotalBounds(mBounds.get(), mModelRefCount);
}

void CModConRenderData::RebuildTotalBounds(const CAABox* bounds, uint count) {
  mTotalBounds = CAABox::skInvertedBox;
  for (uint i = 0; i < count; ++i) {
    mTotalBounds.AccumulateBounds(bounds[i].GetMinPoint());
    mTotalBounds.AccumulateBounds(bounds[i].GetMaxPoint());
  }
}

void CModConRenderData::AdjustModelRefTransform(uint index, const CTransform4f& newXf, ERebuildBounds rebuild) {
  const CRenderModel& model = *mModels.get()[mModelIndices[index]];
  const CTransform4f xf = newXf;
  mTransforms.get()[index] = xf;
  mBounds.get()[index] = model.GetBounds().GetTransformedAABox(xf);
  mCenters.get()[index] = mBounds.get()[index].GetCenterPoint();
  mRadiiSquared.get()[index] = mBounds.get()[index].GetBoundingRadiusSquared();
  mInvScalesSquared.get()[index] = GetMaxInvScaleSquared(model, xf);
  SetMirrored(index, CMath::IsTransformMirrored(xf));
  if (rebuild == kRB_Yes) {
    RebuildTotalBounds(mBounds.get(), mModelRefCount);
  }
}

void CModConRenderData::WriteBaseInstancingComponents(NRenderInstanced::CSerializationInfo& info) const {
  const uint index = info.GetIndex();
  uchar* data = info.BufferDataBytes(static_cast< const SInstanceConfig* >(info.GetOwner())->mBaseSlot);
  __builtin_memcpy(data + 4, &mColors[mColorIndices[index]], sizeof(CColor4f));
  __builtin_memcpy(data + 0x14, &mTransforms.get()[index], sizeof(CTransform4f));
}

void CModConRenderData::WriteBakedLightingComponents(NRenderInstanced::CSerializationInfo& info) const {
  const NBakedLighting::SAtlasLookup& lookup = mAtlasLookups[info.GetIndex()];
  uchar* data = info.BufferDataBytes(static_cast< const SInstanceConfig* >(info.GetOwner())->mAtlasSlot);
  __builtin_memcpy(data, &lookup, sizeof(lookup));
}

CModConData::CModConData(IObjectStore& store, CInputStream& in, const CObjectTag& tag, uint version, uint otherVersion)
: x128_(0), mRenderDataUser(nullptr) {
  const CChunkDescriptor header(in);
  in.ReadUint32();
  const CChunkDescriptor visuals(in);

  const uint modelCount = in.ReadUint32();
  if (sLoadModels) {
    mModels.reserve(modelCount);
  }
  for (uint i = 0; i != modelCount; ++i) {
    const CObjectId id(in);
    if (sLoadModels) {
      CToken token = store.GetObj(NModelFormat::build_model_tag(id, tag.GetRequester()));
      token.Lock();
      mModels.push_back(token);
    }
  }
  const uint worldModelCount = in.ReadUint32();
  mWorldModels.reserve(worldModelCount);
  for (uint i = 0; i != worldModelCount; ++i) {
    const CObjectId id(in);
    if (sLoadModels) {
      CToken token = store.GetObj(CObjectTag(skWorldModelType, id, tag.GetRequester(), nullptr));
      token.Lock();
      mWorldModels.push_back(token);
    }
  }
  mColors = TVector< CColor4f >(in);
  const uint visualCount = in.ReadUint32();
  mVisuals.reserve(visualCount);
  for (uint i = 0; i != visualCount; ++i) {
    mVisuals.push_back(CModConVisual(CTransform4f(in)));
  }
  const uint worldVisualCount = in.ReadUint32();
  mWorldVisuals.reserve(worldVisualCount);
  for (uint i = 0; i != worldVisualCount; ++i) {
    const CObjectId id(in);
    const CTransform4f xf(in);
    mWorldVisuals.push_back(CModConWorldVisual(id, xf));
  }
  x50_ = TVector< uchar >(in);
  mModelIndices = TVector< ushort >(in);
  x70_ = TVector< ushort >(in);
  x80_ = TVector< uchar >(in);
  x90_ = TVector< uchar >(in);
  mAtlasLookups = TVector< NBakedLighting::SAtlasLookup >(in);
  mWorldAtlasLookups = TVector< NBakedLighting::SAtlasLookup >(in);
  x128_ = in.ReadUint32();
  if (x128_ != 0) {
    mOctree.reset(NEW CRenderOctree(in));
  }

  const CChunkDescriptor collision(in);
  mCollision.reset(spCollisionTreeBuilderFn(in, uint(collision.GetSize())));
  if (k4CC_ModConVertexBlendData == CFourCC::PeekFourCC(in)) {
    const CChunkDescriptor chunk(in);
    mVertexBlendData.reset(NEW SNodeVertexBlendData(in));
  }
  if (otherVersion >= skFirstVersionWithDecals && k4CC_ModConDecalData == CFourCC::PeekFourCC(in)) {
    const CChunkDescriptor chunk(in);
    const uint decalCount = in.ReadUint32();
    const ushort idCount = in.ReadUint16();
    in.ReadUint16();
    in.ReadUint32();
    in.ReadUint32();
    mDecalIds.reserve(idCount);
    for (uint i = 0; i < idCount; ++i) {
      mDecalIds.emplace_back(in);
    }
    mDecals.reserve(decalCount);
    for (uint i = 0; i < decalCount; ++i) {
      mDecals.emplace_back(in);
    }
  }
  // Only the editor's files have the next three.
  if (k4CC_ModConVisualDataNonProduction == CFourCC::PeekFourCC(in)) {
    const CChunkDescriptor chunk(in);
    const uint count = in.ReadUint32();
    mVisualIds.reserve(count);
    for (uint i = 0; i < count; ++i) {
      mVisualIds.push_back(CGuid(in));
    }
  }
  if (k4CC_ModConCollisionDataNonProduction == CFourCC::PeekFourCC(in)) {
    const CChunkDescriptor chunk(in);
    mCollisions.push_back(in, rstl::false_type());
  }
  if (k4CC_ModConOcclusionDataNonProduction == CFourCC::PeekFourCC(in)) {
    const CChunkDescriptor chunk(in);
    mOcclusion = TVector< uchar >(in);
  }
  if (k4CC_ModConRenderCollisionData == CFourCC::PeekFourCC(in)) {
    const CChunkDescriptor chunk(in);
    mRenderCollision.reset(spCollisionTreeBuilderFn(in, uint(chunk.GetSize())));
  }
  const CFourCC end(in);
}

CModConData::~CModConData() {}

uint CModConData::ResType() { return skModConType; }

bool CModConData::GetShouldLoadModels() { return sLoadModels; }

void CModConData::SetShouldLoadModels(bool load) { sLoadModels = load; }

template < typename T >
static inline rstl::memory_array< const T > AsArray(const TVector< T >& items) {
  return rstl::memory_array< const T >(&*items.begin(), items.size());
}

void CModConData::InitializeRenderData() {
  mRenderData.reset(NEW CModConRenderData);
  mRenderData->Allocate(AsArray(mModels), AsArray(mColors), AsArray(x50_), AsArray(mModelIndices), AsArray(x70_),
                        AsArray(x80_), AsArray(x90_), AsArray(mVisuals), AsArray(mAtlasLookups), x128_, mOctree.get(),
                        kRAB_No, CTransform4f::skIdentity);
}

CModConRenderData* CModConData::RequestShareRenderData(const void* user) {
  mRenderDataUser = user;
  return mRenderData.release();
}

void CModConData::ReleaseShareRenderData(const void* user, CModConRenderData* data) {
  mRenderDataUser = nullptr;
  mRenderData.reset(data);
}

bool CModConData::AreModelsLoaded() const {
  for (const CToken& model : mModels) {
    if (!model.HasLoaded()) {
      return false;
    }
  }
  return true;
}

CAABox CModConData::GetTotalBounds() const {
  CAABox bounds = CAABox::skInvertedBox;
  for (int i = 0; i < mVisuals.size(); ++i) {
    TCachedToken< CRenderModel > model(mModels[mModelIndices[i]]);
    const CAABox box = model.GetCached()->GetBounds().GetTransformedAABox(mVisuals[i].mTransform);
    bounds.AccumulateBounds(box.GetMinPoint());
    bounds.AccumulateBounds(box.GetMaxPoint());
  }
  return bounds;
}

static inline uchar* AllocBuffer(size_t len, IAllocator::EHint hint, size_t alignment) {
  return static_cast< uchar* >(CMemory::Alloc(len, hint, IAllocator::kSC_Default, alignment, "NA", "uint8"));
}

// What is made from the file stays in the room's own memory.
static inline IAllocator::EHint ScopedHint() {
  return IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator);
}

CModConResourceLoader::CModConResourceLoader() : mState(kS_Start) { mDecompression.mValue = -1; }

CModConResourceLoader::~CModConResourceLoader() {}

CFactoryFnReturn CModConResourceLoader::LoadObject(const CObjectTag& tag, IResourceReader& reader, IObjectStore* store,
                                                   rstl::optional_object< float > seconds) {
  CStopwatch watch;
  while (has_time_remaining(watch, seconds)) {
    switch (mState) {
    case kS_Start: {
      const size_t size = reader.GetResourceUncompressedSize();
      const size_t compressedSize = reader.GetResourceCompressedSize();
      const bool isCompressed = reader.GetResourceUncompressedSize() != reader.GetResourceCompressedSize();
      const size_t alignment = reader.GetReadAlignment();
      if (isCompressed) {
        mCompressed = rstl::auto_ptr< uchar >(AllocBuffer(compressedSize, IAllocator::kHI_Aligned, alignment));
        mRequest = reader.AsyncRead(mCompressed.get(), compressedSize);
        mState = kS_ReadCompressed;
      } else {
        mBuffer = rstl::auto_ptr< uchar >(AllocBuffer(size, IAllocator::kHI_Aligned, alignment));
        mRequest = reader.AsyncRead(mBuffer.get(), size);
        mState = kS_Read;
      }
      break;
    }
    case kS_ReadCompressed: {
      if (!mRequest->IsComplete()) {
        return CFactoryFnReturn();
      }
      const size_t compressedSize = reader.GetResourceCompressedSize();
      const size_t size = reader.GetResourceUncompressedSize();
      mBuffer = rstl::auto_ptr< uchar >(AllocBuffer(size, IAllocator::kHI_None, 8));
      NDecompressionManager::SRequest request;
      request.mSource = mCompressed.get();
      request.mSourceLen = uint(compressedSize);
      request.mDest = mBuffer.get();
      request.mDestLen = uint(size);
      if (NDecompressionManager::is_async_decompression_is_enabled()) {
        mDecompression = NDecompressionManager::async_decompress(request);
        mState = kS_Decompress;
        return CFactoryFnReturn();
      }
      CBufferedCompression::DecompressBuffer(request.mSource, request.mSourceLen, request.mDest, request.mDestLen);
      mState = kS_Build;
      break;
    }
    case kS_Read:
      if (!mRequest->IsComplete()) {
        return CFactoryFnReturn();
      }
      mState = kS_Build;
      break;
    case kS_Decompress:
      if (mDecompression.mValue != -1) {
        if (!NDecompressionManager::is_decompression_complete(&mDecompression, 1)) {
          NDecompressionManager::sync_decompress_assist();
          return CFactoryFnReturn();
        }
        NDecompressionManager::free_async_decompress_handles(&mDecompression, 1);
        mDecompression.mValue = -1;
      }
      mState = kS_Build;
      break;
    case kS_Build: {
      mRequest = rstl::ncrc_ptr< CFileSystemRequest >();
      CMemory::CScopedAllocatorPusher allocator(tag.GetAllocator(), tag.GetType(), tag.GetId(), tag.GetRequester());
      const uint size = uint(reader.GetResourceUncompressedSize());
      CMemory::COverrideAllocationHintPusher hint(ScopedHint());
      CMemoryInStream in(mBuffer.get(), size);
      const CFormDescriptor form(in);
      mObject.reset(NEW CModConData(*store, in, tag, form.GetVersion(), form.GetOtherVersion()));
      mState = kS_WaitForModels;
      break;
    }
    case kS_WaitForModels:
      if (sLoadModels) {
        for (const CToken& model : mObject->mModels) {
          if (!model.HasLoaded()) {
            return CFactoryFnReturn();
          }
        }
        for (const CToken& model : mObject->mWorldModels) {
          if (!model.HasLoaded()) {
            return CFactoryFnReturn();
          }
        }
      }
      mState = kS_Finish;
      break;
    case kS_Finish: {
      CMemory::CScopedAllocatorPusher allocator(tag.GetAllocator(), tag.GetType(), tag.GetId(), tag.GetRequester());
      CMemory::COverrideAllocationHintPusher hint(ScopedHint());
      if (sLoadModels) {
        mObject->InitializeRenderData();
      }
      return CFactoryFnReturn(
          rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CModConData >(mObject.release())));
    }
    default:
      return CFactoryFnReturn();
    }
  }
  return CFactoryFnReturn();
}

bool CModConResourceLoader::UnloadObject(IObj* object, rstl::optional_object< float > seconds) {
  if (object != nullptr) {
    CStopwatch watch;
    while (has_time_remaining(watch, seconds)) {
      switch (mState) {
      case kS_Decompress:
        if (!NDecompressionManager::is_decompression_complete(&mDecompression, 1)) {
          NDecompressionManager::sync_decompress_assist();
          return false;
        }
        NDecompressionManager::free_async_decompress_handles(&mDecompression, 1);
        mDecompression.mValue = -1;
        mState = kS_Build;
        break;
      case kS_Start:
      case kS_ReadCompressed:
      case kS_Read:
      case kS_Build:
        NGameFile::cancel_read_request(mRequest);
        mBuffer = rstl::auto_ptr< uchar >();
        mCompressed = rstl::auto_ptr< uchar >();
        delete object;
        return true;
      default:
        return true;
      }
    }
  }
  return true;
}

void set_mod_con_collision_tree_builder(TCollisionTreeBuilder builder) { spCollisionTreeBuilderFn = builder; }

rstl::ncrc_ptr< IResourceLoader > build_mod_con_resource_loader() {
  return rstl::make_ncrc_ptr< CModConResourceLoader >();
}

} // namespace NModConFormat
