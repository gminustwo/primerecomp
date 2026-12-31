#pragma once

#include "Kyoto/Graphics/NShaderCore.hpp"
#include "Kyoto/Graphics/NShaderCore_NVN.hpp"
#include "Kyoto/Materials/CShaderVariable.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGraphicsDeviceContext_NVN;

// How much memory something needs. The name is from the function that computes it.
struct SMemoryAllocDesc {
  inline SMemoryAllocDesc() : mAlign(1), mSize(0) {}
  inline SMemoryAllocDesc(ulong align, ulong size) : mAlign(align), mSize(size) {}

  ulong mAlign;
  ulong mSize;
};

// Where a shader wants its variables. The fields' names are guesses.
class CShaderVariableBindingInfo_NVN {
public:
  static const int kNumStages = 4;

  // Items that are in the shader's own memory.
  template < typename T >
  struct TItems {
    inline TItems() : mItems(nullptr), mCount(0) {}

    const T* mItems;
    uint mCount;
  };

  // The textures of all stages are in one array, by stage.
  struct SStageTextures {
    uchar mFirst[kNumStages];
    uchar mCount[kNumStages];
    uchar mTotal;
  };
  CHECK_SIZEOF(SStageTextures, 0x9);

  CShaderVariableBindingInfo_NVN();

  inline const NShaderCore::SUniform& GetUniform(const CShaderVariable& var) const {
    return mUniforms[var.GetIndex()];
  }
  inline const NShaderCore::SResource_NVN& GetResource(const CShaderVariable& var) const {
    return mResources[var.GetIndex()];
  }

  const NShaderCore::SUniform* mUniforms; // the buffer and the offset in it
  uint mUniformCount;
  const NShaderCore::SResource_NVN* mResources;
  uint mResourceCount;
  uint mGlobalBuffers[3]; // by EGlobalConstantBuffer, -1: not used
  rstl::vector< NShaderCore::SSharedConstantBufferDesc > mSharedBuffers;
  rstl::vector< uint, rstl::tracked_allocator< IAllocator::ECategory(6), IAllocator::EHint(0), 8 > >
      mBufferSizes;
  TItems< NShaderCore::SConstantBufferRef > mStageBuffers[kNumStages]; // NVN's slot and the buffer
  SStageTextures mTextures;
  SMemoryAllocDesc mInstanceMemory; // for a CShaderVariableBindingInstance_NVN
  uint xa8_;
};
CHECK_SIZEOF(CShaderVariableBindingInfo_NVN, 0xb0);
CHECK_OFFSETOF(CShaderVariableBindingInfo_NVN, mGlobalBuffers, 0x1c);
CHECK_OFFSETOF(CShaderVariableBindingInfo_NVN, mStageBuffers, 0x48);
CHECK_OFFSETOF(CShaderVariableBindingInfo_NVN, mTextures, 0x88);
CHECK_OFFSETOF(CShaderVariableBindingInfo_NVN, mInstanceMemory, 0x98);

// The variables for one draw. Its arrays follow it in the context's scratch memory.
class CShaderVariableBindingInstance_NVN {
public:
  enum EFlag { kF_Geometry };
  typedef rstl::enum_bit_field< EFlag, uchar, EFlag(1) > TFlags;

  // Only the buffers in the mask take variables.
  CShaderVariableBindingInstance_NVN(uint bufferMask, TFlags flags, uint bufferCount);

  static SMemoryAllocDesc ComputeTotalMemoryAllocDesc(const CShaderVariableBindingInfo_NVN& info);
  static CShaderVariableBindingInstance_NVN*
  AllocFromScratch(CGraphicsDeviceContext_NVN& context, const CShaderVariableBindingInfo_NVN& info,
                   uint bufferMask, TFlags flags);
  static void FreeFromScratch(CGraphicsDeviceContext_NVN& context,
                              CShaderVariableBindingInstance_NVN* instance);

  void SetConstantBufferMapping(uint buffer, uchar* memory, ulong address);
  void SetConstantBufferSize(uint buffer, uint size);
  uchar* ConstantBufferMapping(uint buffer);
  ulong GetConstantBufferGpuAddress(uint buffer) const;
  uint GetConstantBufferSize(uint buffer) const;

  void BindTexture(NShaderCore::EShader stage, ushort slot, ulong handle);
  void BindImage(NShaderCore::EShader stage, ushort slot, ulong handle);
  uint GetTextureCountForStage(NShaderCore::EShader stage);
  uint GetImageCountForStage(NShaderCore::EShader stage);
  ulong* GetTextureArrayForStage(NShaderCore::EShader stage);
  ulong* GetImageArrayForStage(NShaderCore::EShader stage);

  inline bool HasGeometry() const { return mFlags.Has(kF_Geometry); }
  inline bool TakesVariables(uint buffer) const { return ((mBufferMask >> buffer) & 1) != 0; }
  inline void SetBufferMask(uint mask) { mBufferMask = mask; }

private:
  uint mBufferCount;
  uint mBufferMask;
  TFlags mFlags;
  CShaderVariableBindingInfo_NVN::SStageTextures mTextures;
  ulong* mTextureHandles;
  ulong* mImageHandles;
  uchar** mMappings;
  ulong* mAddresses;
  uint* mSizes;
};
CHECK_SIZEOF(CShaderVariableBindingInstance_NVN, 0x40);

struct SConstantBufferRefCollection_NVN {
  SConstantBufferRefCollection_NVN();

  const void* x0_; // what they are isn't known
  int x8_;
};

// Puts variables where a draw wants them.
class CShaderVariableBinder_NVN : public IShaderVariableBinder {
public:
  CShaderVariableBinder_NVN(CGraphicsDeviceContext_NVN& context,
                            CShaderVariableBindingInstance_NVN& instance,
                            const CShaderVariableBindingInfo_NVN& info);
  ~CShaderVariableBinder_NVN() override;
  void BindInt32(const CShaderVariable& var, int value) override;
  void BindReal32(const CShaderVariable& var, float value) override;
  void BindVector2f(const CShaderVariable& var, const CVector2f& value) override;
  void BindVector3f(const CShaderVariable& var, const CVector3f& value) override;
  void BindVector4f(const CShaderVariable& var, const CVector4f& value) override;
  void BindVector4i(const CShaderVariable& var, const CVector4i& value) override;
  void BindTexture(const CShaderVariable& var, const CGraphicsTextureToken& texture) override;
  void BindTextureAndSampler(const CShaderVariable& var, const CGraphicsTextureToken& texture,
                             const CGraphicsTextureSampler& sampler) override;
  void BindTextureBindless(const CShaderVariable& var,
                           const CGraphicsTextureToken& texture) override;
  void BindTextureAndSamplerBindless(const CShaderVariable& var,
                                     const CGraphicsTextureToken& texture,
                                     const CGraphicsTextureSampler& sampler) override;
  void BindMutableTexture(const CShaderVariable& var,
                          const CGraphicsTextureToken& texture) override;
  void BindCachedTransform(const CShaderVariable& var,
                           ECachedGraphicsTransform transform) override;
  void BindMatrix4f(const CShaderVariable& var, const CMatrix4f& value) override;
  void BindStorageBuffer(const CShaderVariable& var,
                         const CGraphicsStorageBufferToken& buffer) override;
  void BindMem32(const CShaderVariable& var, uint offset, const void* data, uint size) override;
  void FlushGlobalConstantBuffer(NGraphics::EGlobalConstantBuffer buffer) override;
  virtual void BindVariableMemory(const CShaderVariable& var, const void* data, uint size);
  virtual void BindVariableArrayMemory(const CShaderVariable& var, uint offset, const void* data,
                                       uint size);
  virtual void BindTextureAndSamplerNVN(const CShaderVariable& var, ulong handle);

protected:
  CGraphicsDeviceContext_NVN& mContext;
  CShaderVariableBindingInstance_NVN& mInstance;
  const CShaderVariableBindingInfo_NVN& mInfo;
};
CHECK_SIZEOF(CShaderVariableBinder_NVN, 0x20);

// Fills in one buffer that several shaders use: there is no place for textures.
class CShaderVariableBinderCached_NVN : public CShaderVariableBinder_NVN {
public:
  CShaderVariableBinderCached_NVN(CGraphicsDeviceContext_NVN& context,
                                  CShaderVariableBindingInstance_NVN& instance,
                                  const CShaderVariableBindingInfo_NVN& info, uchar* memory,
                                  uint size);
  void BindStorageBuffer(const CShaderVariable& var,
                         const CGraphicsStorageBufferToken& buffer) override;
  void FlushGlobalConstantBuffer(NGraphics::EGlobalConstantBuffer buffer) override;
  void BindVariableMemory(const CShaderVariable& var, const void* data, uint size) override;
  void BindVariableArrayMemory(const CShaderVariable& var, uint offset, const void* data,
                               uint size) override;
  void BindTextureAndSamplerNVN(const CShaderVariable& var, ulong handle) override;

private:
  uchar* mMemory;
  uint mSize;
};
CHECK_SIZEOF(CShaderVariableBinderCached_NVN, 0x30);
