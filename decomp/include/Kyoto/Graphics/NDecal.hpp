#pragma once

#include "Collision/COBBox.hpp"
#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CDecalMaterialDataCache.hpp"
#include "Kyoto/Graphics/CDecalStreamOutManager.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/NRenderDecalCommands.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/MaterialTechnique.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/bit_vector.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CCameraSceneNode;
class CGraphicsDeviceContext;
class CObjectId;
class CScene;
class CSceneDecalTargetManager;
class CSceneRenderContext;
namespace NMaterialInstance {
class CMaterialInstanceResource;
}

// What the shaders of a decal on geometry get. The names of the fields are guesses.
struct SDecalSystemParams {
  SDecalSystemParams(const CColor4f& color, const rstl::memory_array< const CVector4f >& textureTransforms,
                     const COBBox& box);

  CColor4f mColor;
  CVector4f mTextureTransforms[3];
  CColor4f mAttenuationPlane;
  CColor4f mAttenuationExtents;
};
CHECK_SIZEOF(SDecalSystemParams, 0x60);

// Marks on what is around them: those drawn over the picture afterwards (deferred), and those that get the triangles
// below them from the graphics processor (geometry). The names of the fields are guesses.
namespace NDecal {
typedef rstl::tracked_allocator< IAllocator::ECategory(7), IAllocator::EHint(0), 8 > TAllocator;

enum EType { kT_Deferred, kT_Geometry };

enum EPass { kP_GBuffer, kP_Other, kP_Count };
typedef rstl::enum_bit_field< EPass, uchar, kP_Count > TPasses;

struct SInfo {
  SInfo();

  CTransform4f mBoxToWorld; // the size is in it, too
  CTransform4f mWorldToBox;
  CAABox mBounds;
  COBBox mBox;
  CVector3f mHalfSize;
  TPasses mPasses; // where it is drawn (a guess)
  uint mHandle;
  CColor4f mColor;
};
CHECK_SIZEOF(SInfo, 0xd8);
CHECK_OFFSETOF(SInfo, mHandle, 0xc4);

struct SDeferredDecalInfo : public SInfo {
  SDeferredDecalInfo();

  uint mMaterial; // the cache's number
  CVector4f xdc_;
  CVector4f xec_;
};
CHECK_SIZEOF(SDeferredDecalInfo, 0xfc);

// The decals of one kind. Their handles say where they are.
template < typename TInfo, typename TBits, typename TInfos >
struct SDecalPool {
  inline SDecalPool() : mCount(0) {}

  inline void MakeRoom(uint index) {
    const ulong count = ulong(index) + 1;
    if (count > mActive.size()) {
      mActive.resize(count, false);
      mInfos.resize(count, TInfo());
    }
  }

  rstl::bit_vector< TBits > mActive;
  TInfos mInfos;
  uint mCount; // of the decals, also those that aren't active
};

// Decals that are drawn in one go.
struct SDeferredBatch {
  inline SDeferredBatch() : mCount(0), mFirst(0), mCameraOutside(-1), mMaterial(-1) {}

  uint mCount;
  uint mFirst;
  int mCameraOutside; // 0 when the near plane is in the box, else 1
  uint mMaterial;
};
CHECK_SIZEOF(SDeferredBatch, 0x10);

struct SDeferredDecalData {
  ~SDeferredDecalData();

  rstl::single_ptr< CMaterialInstanceData > mCommonMaterial;
  CGraphicsState mStates[2]; // with the near plane in the decal's box, and with it outside
  CDecalMaterialDataCache mMaterials;
  rstl::single_ptr< CMaterialInstanceData > mInstanceMaterial;
  SDecalPool< SDeferredDecalInfo, rstl::vector< uint >, rstl::vector< SDeferredDecalInfo > > mDecals;
  rstl::ncrc_ptr< CGraphicsVertexBufferToken > mInstanceBuffer;
  rstl::vector< SDeferredBatch > mBatches;
};
CHECK_SIZEOF(SDeferredDecalData, 0x2b8);

struct SDecalRenderContext {
  SDecalRenderContext(EBlendMode blendMode, EMaterialTechnique technique, const COBBox& nearPlane);

  CMaterialInstance mMaterial;
  CMaterialInstance::SMaterialInstanceLinkState mMaterialState; // what all decals have
  int mBoundState;                                              // which of the two
  SBlendModeState mBlendMode;
  EMaterialTechnique mTechnique;
  uchar mPass; // an EPass
  COBBox mNearPlane;
  bool mFirst;
};
CHECK_SIZEOF(SDecalRenderContext, 0x2b8);

// A material that is on its way or there.
struct SMaterialToken {
  typedef TCachedToken< NMaterialInstance::CMaterialInstanceResource > TMaterial;

  inline SMaterialToken(const TMaterial& token) : mReady(false), mToken(token) { mToken.Lock(); }

  bool mReady;
  TMaterial mToken;
};
CHECK_SIZEOF(SMaterialToken, 0x20);

enum EStreamOutState : int { kSOS_None, kSOS_Resident, kSOS_NoGeometry, kSOS_TooLarge };

struct SGeometryDecalInfo : public SInfo {
  inline SGeometryDecalInfo()
  : mStreamOutState(kSOS_None), mBuffer(-1), mFirstVertex(0), mVertexCount(0)
  , mAngle(CRelAngle::FromDegrees(90.f)), mSortKey(0) {}

  rstl::optional_object< SMaterialToken > mMaterial;
  EStreamOutState mStreamOutState;
  uint mBuffer;
  uint mFirstVertex;
  uint mVertexCount;
  CRelAngle mAngle;
  short mSortKey;
};
CHECK_SIZEOF(SGeometryDecalInfo, 0x114);
CHECK_OFFSETOF(SGeometryDecalInfo, mStreamOutState, 0xfc);

struct SGeometrySortData {
  inline bool operator<(const SGeometrySortData& other) const { return mSortKey < other.mSortKey; }

  ushort mIndex;
  short mSortKey;
};
CHECK_SIZEOF(SGeometrySortData, 0x4);

struct SGeometryDecalData {
  ~SGeometryDecalData();

  SDecalPool< SGeometryDecalInfo, rstl::growable_reserved_vector< uint, 4, TAllocator >,
              rstl::growable_reserved_vector< SGeometryDecalInfo, 128, TAllocator > >
      mDecals;
  rstl::growable_reserved_vector< uint, 128, TAllocator > mRequests; // the handles of those that need new triangles
  rstl::growable_reserved_vector< SGeometrySortData, 128, TAllocator > mSortData;
  uint mPendingDecal = uint(-1); // what the graphics processor works on
  NRenderDecal::CDecalStreamOutManager mStreamOut{0x20000};
  NRenderDecal::CDecalStreamOutCommand mCommand;
  rstl::growable_reserved_vector< ushort, 4, TAllocator > mReceiverLists;
  bool mRetry = false; // asks again for those that had nothing below them
};
CHECK_SIZEOF(SGeometryDecalData, 0x9158);
CHECK_OFFSETOF(SGeometryDecalData, mRequests, 0x8a70);
CHECK_OFFSETOF(SGeometryDecalData, mStreamOut, 0x8ec8);

SDeferredDecalData* init_deferred_decal_data();
rstl::single_ptr< CMaterialInstanceData > build_deferred_decal_mtrl(int storeId, const SDecalMaterialTextures& textures);
void render_deferred_for_pass(CGraphicsDeviceContext& context, CScene& scene, CSceneRenderContext& renderContext,
                              CSceneDecalTargetManager& targets, EBlendMode blendMode, EMaterialTechnique technique,
                              uchar group, SDeferredDecalData& data);
void render_deferred_instanced(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                               CSceneDecalTargetManager& targets, const CCameraSceneNode& camera,
                               SDecalRenderContext& decalContext, uchar group, SDeferredDecalData& data);

SGeometryDecalData* init_geometry_decal_data();
void add_to_geometry_decal_receiver_list(SGeometryDecalData& data, ushort list);
rstl::optional_object< SMaterialToken > build_locked_mtrl_instance_token(int storeId, const CObjectId& id,
                                                                         const CObjectId& requester);
void push_geometry_recache_request(SGeometryDecalData& data, uint handle);
void remove_geometry_recache_request(SGeometryDecalData& data, uint handle);
void remove_geometry_stream_out_residency(SGeometryDecalData& data, SGeometryDecalInfo& info);
void process_pending_geometry_stream_out(CGraphicsDeviceContext& context, SGeometryDecalData& data);
void update_geometry_material_readiness(SGeometryDecalData& data);
void submit_new_stream_out_requests(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                    SGeometryDecalData& data);
void render_geometry_decals(CGraphicsDeviceContext& context, const CScene& scene, CSceneRenderContext& renderContext,
                            uchar group, SGeometryDecalData& data);

SGeometrySortData build_sort_data(uint index, short key);
uint build_decal_handle(uint index, EType type); // -1 when the index is too large
uint handle_to_index(uint handle);
EType handle_to_type(uint handle);
uint get_max_expected_decal_count();
} // namespace NDecal
