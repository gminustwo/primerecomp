#pragma once

#include "Kyoto/Graphics/CGraphicsSystemValues.hpp"
#include "Kyoto/Graphics/CGraphicsTransformCache.hpp"
#include "Kyoto/Graphics/NLightProbe.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Math/CAABox2i.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAABox2f;
class CGraphicsConstantBufferToken;
class CGraphicsFrameBufferToken;
class CGraphicsIndexBufferToken;
class CGraphicsState;
class CGraphicsStorageBufferToken;
class CGraphicsTextureBufferToken;
class CGraphicsTextureToken;
class CGraphicsVertexBufferToken;
class CShader;
class CShaderMaterial;
class CVector2f;
struct SCopyOffset;
struct SCopyRegion;
struct SVertexBufferBindLayout;
namespace rstl {
template < typename T >
class memory_array;
}

// The names of all values here are guesses.
enum EBarrierType : int { kBT_WaitFor0, kBT_WaitFor1, kBT_WaitFor2, kBT_WaitFor3, kBT_WaitFor4, kBT_WaitFor5 };
enum EClearTarget { kCT_Color, kCT_Depth, kCT_Stencil, kCT_Count };
typedef rstl::enum_bit_field< EClearTarget, uchar, kCT_Count > CClearTargets;
enum EResetToSaneStateFlag { kRSS_State, kRSS_FrameBuffer, kRSS_Count = 8 };
typedef rstl::enum_bit_field< EResetToSaneStateFlag, uchar, kRSS_Count > CResetToSaneStateFlags;
enum ESampleShading : int { kSSh_Default };
enum ETiledCacheAction : int;

// One draw each. The names of the fields are guesses.
struct SDrawInstancedIndirectData {
  uint mVertexCount;
  uint mInstanceCount;
  uint mFirstVertex;
  uint mFirstInstance;
};
CHECK_SIZEOF(SDrawInstancedIndirectData, 0x10);

struct SDrawInstancedIndexedIndirectData {
  uint mIndexCount;
  uint mInstanceCount;
  uint mFirstIndex;
  int mFirstVertex;
  uint mFirstInstance;
};
CHECK_SIZEOF(SDrawInstancedIndexedIndirectData, 0x14);

// What the drawing commands of one thread go to.
class CGraphicsDeviceContext {
public:
  // The names of the values are guesses.
  enum EType : int { kT_Invalid = -1, kT_Immediate, kT_Deferred };

  CGraphicsDeviceContext();
  virtual ~CGraphicsDeviceContext();

  void ResetToSaneState(
      rstl::enum_bit_field< EResetToSaneStateFlag, uchar, EResetToSaneStateFlag(8) > flags);
  // Takes over what is bound in the other one.
  void Sync(const CGraphicsDeviceContext& other);

  bool BindFrameBuffer(CGraphicsFrameBufferToken& frameBuffer);
  bool UnBindFrameBuffer();
  CGraphicsFrameBufferToken* GetBoundFrameBuffer();
  // To the main frame buffer when there is no other.
  bool ResolveMultisampleFramebuffer(const CGraphicsFrameBufferToken& from,
                                     CGraphicsFrameBufferToken* to);
  void ClearTarget(rstl::enum_bit_field< EClearTarget, uchar, EClearTarget(3) > targets);

  // False when it can't.
  bool BindVertexBuffer(const CGraphicsVertexBufferToken& buffer);
  bool BindVertexBuffer(const CGraphicsVertexBufferToken& buffer,
                        const CGraphicsVertexBufferToken& instances, uint firstInstance);
  bool BindVertexBuffer(const CGraphicsVertexBufferToken& buffer,
                        const CGraphicsVertexBufferToken& instances, uint firstInstance,
                        const rstl::reserved_vector< uint, 4 >& instanceOffsets);
  bool BindVertexBuffer(const SVertexBufferBindLayout& layout);
  bool BindVertexBuffer(const SVertexBufferBindLayout& layout, uint firstInstance);
  bool BindVertexBuffer(const SVertexBufferBindLayout& layout, uint firstInstance,
                        const rstl::reserved_vector< uint, 4 >& instanceOffsets);
  void ClearBoundVertexBuffer();
  bool BindIndexBuffer(const CGraphicsIndexBufferToken& buffer);
  // For vertices that shaders write.
  bool BindVertexBufferForStreamOut(const CGraphicsVertexBufferToken& buffer, uint offset);
  bool UnBindStreamOutVertexBuffer();

  bool BindShader(CShader& shader);
  bool BindShaderInstance(CShader& shader, const CShaderMaterial& material);
  void UnBindShaderInstance();
  void SetSampleShading(ESampleShading shading);
  ESampleShading GetSampleShading() const;

  // Buffers of variables that shaders share, by their cache and number.
  void CachedSharedBuffer(const void* cache, uint index,
                          const rstl::ncrc_ptr< CGraphicsConstantBufferToken >& buffer);
  void UncacheSharedBuffer(const void* cache, uint index);
  rstl::ncrc_ptr< CGraphicsConstantBufferToken > GetCachedSharedBuffer(const void* cache,
                                                                       uint index);

  bool CopyTexture(const CGraphicsTextureToken& from, uint fromLevel, uint fromLayer,
                   CGraphicsTextureToken& to, uint toLevel, uint toLayer);
  bool CopyTextureSubregion(const CGraphicsTextureToken& from, uint fromLevel,
                            const SCopyRegion& region, CGraphicsTextureToken& to, uint toLevel,
                            const SCopyOffset& toOffset);
  bool CopyTextureToBuffer(const CGraphicsTextureToken& from, CGraphicsTextureBufferToken& to);
  bool CopyTextureToBuffer(const CGraphicsTextureToken& from, uint level, uint layer,
                           CGraphicsTextureBufferToken& to);
  bool CopyBufferToBuffer(const CGraphicsStorageBufferToken& from, ulong fromOffset,
                          const CGraphicsStorageBufferToken& to, ulong toOffset, ulong size);

  void SetViewport(int x, int y, int width, int height);
  // Does nothing for none, or for more than 16.
  void SetViewports(const CAABox2f* viewports, uint count);
  uint GetViewportCount() const;
  const CAABox2f* GetViewports() const;
  void SetDepthRanges(const CVector2f* ranges, uint count);
  uint GetDepthRangesCount() const;
  const CVector2f* GetDepthRanges() const;

  // Merges it into the bound state.
  void BindState(const CGraphicsState& state);
  // Replaces the bound state.
  void BindExplicitState(const CGraphicsState& state);
  void BindDefaultState();
  const CGraphicsState& GetBoundState() const;
  void EnableRasterizerDiscard(bool enable);

  // They draw nothing when something isn't bound.
  void DrawIndexedPrimitives(EPrimitive primitive, uint firstIndex, uint indexCount);
  void DrawIndexedPrimitives(EPrimitive primitive, uint firstVertex, uint firstIndex,
                             uint indexCount);
  void DrawPrimitives(EPrimitive primitive, uint firstVertex, uint vertexCount);
  void DrawInstancedPrimitives(EPrimitive primitive, uint firstVertex, uint vertexCount,
                               uint instanceCount);
  void DrawInstancedIndexedPrimitives(EPrimitive primitive, uint firstIndex, uint indexCount,
                                      uint instanceCount);
  // The arguments of so many draws are in a buffer.
  void DrawInstancedPrimitivesIndirect(EPrimitive primitive,
                                       const CGraphicsStorageBufferToken& arguments, uint offset,
                                       uint drawCount, uint stride);
  void DrawInstancedIndexedPrimitivesIndirect(EPrimitive primitive,
                                              const CGraphicsStorageBufferToken& arguments,
                                              uint offset, uint drawCount, uint stride);
  void DrawInstancedPrimitivesMulti(
      EPrimitive primitive, const rstl::memory_array< const SDrawInstancedIndirectData >& draws);
  void DrawInstancedIndexedPrimitivesMulti(
      EPrimitive primitive,
      const rstl::memory_array< const SDrawInstancedIndexedIndirectData >& draws);

  void DispatchCompute(uint x, uint y, uint z);
  void DispatchComputeIndirect(const CGraphicsStorageBufferToken& arguments, uint offset);

  void InsertBarrier(EBarrierType type);
  void PerformTiledCacheAction(ETiledCacheAction action);

  // Between the two, another thread records into this context. The number is for
  // ExecuteDeferredToken of the immediate one.
  void BeginDeferredRendering();
  uint EndDeferredRendering();
  void ExecuteDeferredToken(uint token);

  inline CGraphicsTransformCache& TransformCache() { return mTransformCache; }
  inline const CGraphicsTransformCache& GetTransformCache() const { return mTransformCache; } // the name is a guess
  inline CGraphicsSystemValues& SystemValues() { return mSystemValues; }
  inline EType GetType() const { return mType; }
  inline const CAABox2i& GetViewport() const { return mViewport; }

protected:
  // Light probes for the shaders. The names are guesses.
  struct SLightProbes {
    inline SLightProbes() : mChanged(true) {}

    bool mChanged;
    rstl::vector< NLightProbe::SProbeNonlinearGPU > mProbes;
  };
  struct SSharedBufferKey {
    const void* mCache;
    uint mIndex;
  };

  void InitializeBase(EType type);
  void SyncGlobalConstantBufferCaches(const CGraphicsDeviceContext& other);
  void ValidateForEndDeferredRendering();

  EType mType;
  CGraphicsTransformCache mTransformCache;
  CGraphicsSystemValues mSystemValues;
  SLightProbes mLightProbes;
  CAABox2i mViewport;
  ESampleShading mSampleShading;
  rstl::vector< SSharedBufferKey > mSharedBufferKeys;
  rstl::vector< rstl::ncrc_ptr< CGraphicsConstantBufferToken > > mSharedBuffers;
};
CHECK_SIZEOF(CGraphicsDeviceContext, 0x328);
