#pragma once

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/CFourCC.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CModelDataSourceManager.hpp"
#include "Kyoto/Graphics/CModelDataSourceStorage.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CRenderOctree.hpp"
#include "Kyoto/Graphics/NRenderInstanced.hpp"
#include "Kyoto/IResourceLoader.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Streams/NDecompressionManager.hpp"
#include "rstl/array.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CFileSystemRequest;
class CInputStream;
class CModConSceneNode;
class CObjectTag;
class COutputStream;
class IObjectStore;

inline __attribute__((noinline)) void* __malloc_for_cache_line_private(ulong len) {
  return CMemory::Alloc((len + 0x3f) & ~0x3ful, IAllocator::kHI_Aligned, IAllocator::kSC_Default, 0x40, "NA", "uint8");
}

// "Modular construction": the many small models a room is built from, drawn by one node.
namespace NModConFormat {
extern const CFourCC k4CC_ModConAsset;
extern const CFourCC k4CC_ModConHeader;
extern const CFourCC k4CC_ModConVisualData;
extern const CFourCC k4CC_ModConVisualDataNonProduction;
extern const CFourCC k4CC_ModConCollisionData;
extern const CFourCC k4CC_ModConVertexBlendData;
extern const CFourCC k4CC_ModConCollisionDataNonProduction;
extern const CFourCC k4CC_ModConOcclusionDataNonProduction;
extern const CFourCC k4CC_ModConDecalData;
extern const CFourCC k4CC_ModConRenderCollisionData;

uint QueryModConReaderVersion();
uint QueryModConWriterVersion();

template < typename T >
using TVector =
    rstl::vector< T, rstl::tracked_allocator< IAllocator::ECategory(36), IAllocator::kHI_ScopedAllocator, 8 > >;
template < typename T >
using TBlendVector = rstl::vector< T, rstl::tracked_allocator< IAllocator::ECategory(36), IAllocator::kHI_None, 8 > >;

// The game's side of the collision; the shapes belong to another part of the engine.
class IModConCollisionTreeData {
public:
  virtual ~IModConCollisionTreeData() {}
};
typedef IModConCollisionTreeData* (*TCollisionTreeBuilder)(CInputStream& in, uint size); // the name is a guess
extern TCollisionTreeBuilder spCollisionTreeBuilderFn;
void set_mod_con_collision_tree_builder(TCollisionTreeBuilder builder);

// The names of the fields from here on are guesses; x.. are unknown.
class CModConVisual {
public:
  CModConVisual(const CTransform4f& xf);
  ~CModConVisual();

  CTransform4f mTransform;
};
CHECK_SIZEOF(CModConVisual, 0x30);

class CModConWorldVisual {
public:
  CModConWorldVisual(const CObjectId& id, const CTransform4f& xf);
  ~CModConWorldVisual();

  CObjectId mId;
  CTransform4f mTransform;
};
CHECK_SIZEOF(CModConWorldVisual, 0x40);

class CModConDecal {
public:
  CModConDecal(CInputStream& in);
  ~CModConDecal();

  CGuid mId;
  CTransform4f mTransform;
  ushort x40_; // of the ids
  float x44_;  // an angle in radians
  ushort x48_;
  uchar x4a_;
};
CHECK_SIZEOF(CModConDecal, 0x4c);

class CModConCollision {
public:
  CModConCollision(CInputStream& in);

  CGuid mId;
  CObjectId x10_;
  CTransform4f mTransform;
};
CHECK_SIZEOF(CModConCollision, 0x50);

struct SModelVertexBlendData {
  SModelVertexBlendData();
  SModelVertexBlendData(CInputStream& in);
  void PutTo(COutputStream& out) const;

  uint x0_;
  rstl::vector< uint > x8_;
  rstl::array< ushort, 8 > x18_;
};
CHECK_SIZEOF(SModelVertexBlendData, 0x28);

struct SNodeVertexBlendData {
  SNodeVertexBlendData();
  SNodeVertexBlendData(CInputStream& in);
  void PutTo(COutputStream& out) const;

  TBlendVector< uchar > x0_;
  TBlendVector< uint > x10_;
  TBlendVector< SModelVertexBlendData > mModels;
  TBlendVector< uchar > x30_;
  uint x40_;
  uint x44_; // how many are in x30_
};
CHECK_SIZEOF(SNodeVertexBlendData, 0x48);

enum EInstanceBufferTrait { kIBT_BakedLighting, kIBT_Count };
enum ERebuildBounds { kRB_No, kRB_Yes };
enum ERebuildActiveBits { kRAB_No, kRAB_Yes }; // the values' names are guesses

// Memory for what is worked through in blocks of 64 bytes.
void* alloc_bitvector_for_cache_line(uint bits);
void clear_cache_aligned_memory(uchar* memory, uint len);
void set_cache_aligned_memory(uchar* memory, uint len);
float get_model_max_inv_scale_squared(const CRenderModel& model, const CTransform4f& xf);
bool should_storage_simulate(const CModelDataSourceStorage& storage);
bool check_storage_allows_instancing(const CModelDataSourceStorage& storage, TMaterialDataMask allowed,
                                     const rstl::memory_array< const ushort >& meshes);

// Everything about the models as arrays with an entry for each time one is used, to go through them quickly. The names
// of the fields are guesses.
class CModConRenderData {
public:
  typedef rstl::enum_bit_field< EInstanceBufferTrait, uchar, kIBT_Count > TInstanceBufferTraits;

  CModConRenderData();
  ~CModConRenderData();

  void Allocate(const rstl::memory_array< const CToken >& models, const rstl::memory_array< const CColor4f >& colors,
                const rstl::memory_array< const uchar >& shadowCasters, const rstl::memory_array< const ushort >& modelIndices,
                const rstl::memory_array< const ushort >& colorIndices, const rstl::memory_array< const uchar >& gBufferFlags,
                const rstl::memory_array< const uchar >& lodBiases, const rstl::memory_array< const CModConVisual >& visuals,
                const rstl::memory_array< const NBakedLighting::SAtlasLookup >& atlasLookups, uint octreeRefCount,
                const CRenderOctree* octree, ERebuildActiveBits rebuildActive, const CTransform4f& xf);
  uchar SetupInstanceDataDescForConfig(TInstanceBufferTraits traits);
  void Reset(const CTransform4f& xf);
  void UpdateTransform(const CTransform4f& oldXf, const CTransform4f& newXf);
  void RebuildTotalBounds(const CAABox* bounds, uint count);
  void AdjustModelRefTransform(uint index, const CTransform4f& xf, ERebuildBounds rebuild);
  void WriteBaseInstancingComponents(NRenderInstanced::CSerializationInfo& info) const;
  void WriteBakedLightingComponents(NRenderInstanced::CSerializationInfo& info) const;

  inline uint GetMeshCount() const { return mMeshCount; }
  inline uint GetModelRefCount() const { return mModelRefCount; }

private:
  friend class ::CModConSceneNode;

  struct SInstanceConfig {
    TInstanceBufferTraits mTraits;
    NRenderInstanced::SInstanceDataDesc mDesc;
    NRenderInstanced::SInstancingSlot mBaseSlot;
    NRenderInstanced::SInstancingSlot mAtlasSlot;
    NRenderInstanced::SInstancingSlot xc8_;
    NRenderInstanced::SInstancingSlot xcc_;
  };
  struct SSimulatedStorage {
    CModelDataSourceStorage* mStorage;
    uint mModelRef;
  };

  typedef rstl::pair< uint, uint > TModelRefRange; // the second isn't part of it

  inline uint BitBytes() const { return (((mModelRefCount + 7) >> 3) + 0x1f) & ~0x1fu; }
  inline void SetMirrored(uint index, bool mirrored);
  inline uchar* AllocBits() const;
  inline TInstanceBufferTraits PickTraits(uint index) const;

  CModelDataSourceManager mSourceManager;
  rstl::vector< CModelDataSourceStorage > mStorages;
  rstl::vector< SSimulatedStorage > mSimulated;
  rstl::single_ptr< uchar > mContextRefs; // a bit for each model
  rstl::single_ptr< uchar > mFirstVisibleRefs; // a bit for each model
  uint mMeshCount; // what gets a level of detail and is put in a bin
  rstl::single_ptr< const CRenderModel* > mModels;
  rstl::memory_array< const CColor4f > mColors;
  uint mModelRefCount; // what is in the picture or not
  const CModConVisual* mVisuals; // as many
  rstl::memory_array< const uchar > mShadowCasters; // bits
  rstl::memory_array< const ushort > mModelIndices;
  rstl::memory_array< const ushort > mColorIndices;
  rstl::memory_array< const uchar > mGBufferFlags;
  rstl::memory_array< const uchar > mLodBiases; // four bits each
  rstl::single_ptr< CTransform4f > mTransforms; // in the world
  rstl::single_ptr< uchar > mMirrored;          // a bit for each model
  rstl::single_ptr< CAABox > mBounds;
  rstl::single_ptr< CVector3f > mCenters;
  rstl::single_ptr< float > mRadiiSquared;
  rstl::single_ptr< float > mInvScalesSquared;
  rstl::single_ptr< uchar > mInstancedRefs[3]; // a bit for each that may be drawn as a copy, for three kinds of drawing
  rstl::single_ptr< uchar > mNoRefs; // none, for when copies are not allowed
  rstl::single_ptr< uchar > mActive; // a bit for each model, may be missing
  rstl::single_ptr< uchar > mSeenRefs; // those that were in one of the pictures of this frame
  rstl::single_ptr< uchar > mVisibleRefs; // those in the picture
  rstl::single_ptr< uchar > mLods;
  rstl::single_ptr< uchar > mLodMasks; // which levels of detail each model needs
  rstl::single_ptr< TModelRefRange > mModelRefRanges; // of each model
  rstl::single_ptr< uchar > mConfigIndices[3]; // which of mConfigs each model uses, for the same three
  uint mOctreeRefCount; // the first ones are in the octree
  const CRenderOctree* mOctree;
  rstl::vector< uint > mOctreeVisible;
  rstl::vector< uint > mOctreeInside; // wholly
  CAABox mTotalBounds;
  NMaterialInstance::TTraits mTraits; // of all models together
  rstl::reserved_vector< SInstanceConfig, 2 > mConfigs;
  rstl::memory_array< const NBakedLighting::SAtlasLookup > mAtlasLookups;
};
CHECK_SIZEOF(CModConRenderData, 0x368);

extern bool sLoadModels;

// What the file has.
class CModConData {
public:
  CModConData(IObjectStore& store, CInputStream& in, const CObjectTag& tag, uint version, uint otherVersion);
  ~CModConData();

  static uint ResType();
  static bool GetShouldLoadModels();
  static void SetShouldLoadModels(bool load);

  void InitializeRenderData();
  // One user at a time may have it.
  CModConRenderData* RequestShareRenderData(const void* user);
  void ReleaseShareRenderData(const void* user, CModConRenderData* data);
  bool AreModelsLoaded() const;
  CAABox GetTotalBounds() const;

  TVector< CToken > mModels;
  TVector< CToken > mWorldModels;
  TVector< CColor4f > mColors;
  TVector< CModConVisual > mVisuals;
  TVector< CModConWorldVisual > mWorldVisuals;
  TVector< uchar > x50_;
  TVector< ushort > mModelIndices; // each visual's
  TVector< ushort > x70_;
  TVector< uchar > x80_;
  TVector< uchar > x90_;
  TVector< NBakedLighting::SAtlasLookup > mAtlasLookups;
  TVector< NBakedLighting::SAtlasLookup > mWorldAtlasLookups;
  TVector< CGuid > mVisualIds; // not in the game's files
  rstl::single_ptr< IModConCollisionTreeData > mCollision;
  TVector< CModConCollision > mCollisions; // not in the game's files
  rstl::single_ptr< IModConCollisionTreeData > mRenderCollision;
  TVector< uchar > mOcclusion; // not in the game's files
  rstl::single_ptr< SNodeVertexBlendData > mVertexBlendData;
  TVector< CModConDecal > mDecals;
  TVector< CGuid > mDecalIds;
  uint x128_;
  rstl::single_ptr< CRenderOctree > mOctree; // when x128_ isn't 0
  rstl::single_ptr< CModConRenderData > mRenderData;
  const void* mRenderDataUser;
};
CHECK_SIZEOF(CModConData, 0x148);

class CModConResourceLoader final : public IResourceLoader {
public:
  CModConResourceLoader();
  ~CModConResourceLoader() override;
  CFactoryFnReturn LoadObject(const CObjectTag& tag, IResourceReader& reader, IObjectStore* store,
                              rstl::optional_object< float > seconds) override;
  bool UnloadObject(IObj* object, rstl::optional_object< float > seconds) override;

private:
  enum EState { kS_Start, kS_ReadCompressed, kS_Read, kS_Decompress, kS_Build, kS_WaitForModels, kS_Finish };

  EState mState;
  rstl::auto_ptr< uchar > mBuffer;
  rstl::auto_ptr< uchar > mCompressed;
  rstl::ncrc_ptr< CFileSystemRequest > mRequest;
  NDecompressionManager::THandle mDecompression;
  rstl::single_ptr< CModConData > mObject;
};
CHECK_SIZEOF(CModConResourceLoader, 0x50);

rstl::ncrc_ptr< IResourceLoader > build_mod_con_resource_loader();
} // namespace NModConFormat
