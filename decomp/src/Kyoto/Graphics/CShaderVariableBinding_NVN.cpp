#include "Kyoto/Graphics/CShaderVariableBinding_NVN.hpp"

#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsStorageBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsTextureSampler_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken_NVN.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/CVector4i.hpp"
#include "nvn/nvn.hpp"

using namespace NShaderCore;

CShaderVariableBindingInfo_NVN::CShaderVariableBindingInfo_NVN()
: mUniforms(nullptr)
, mUniformCount(0)
, mResources(nullptr)
, mResourceCount(0)
, mTextures()
, xa8_(0) {
  mGlobalBuffers[0] = ~0u;
  mGlobalBuffers[1] = ~0u;
  mGlobalBuffers[2] = ~0u;
}

static inline ulong AlignUp8(ulong value) { return (value + 7) & ~7ul; }

SMemoryAllocDesc CShaderVariableBindingInstance_NVN::ComputeTotalMemoryAllocDesc(
    const CShaderVariableBindingInfo_NVN& info) {
  ulong size = sizeof(CShaderVariableBindingInstance_NVN);
  const uint textures = info.mTextures.mTotal;
  if (textures != 0) {
    size = AlignUp8(size + textures * sizeof(ulong)) + textures * sizeof(ulong);
  }
  const uint buffers = info.mBufferSizes.size();
  if (buffers != 0) {
    size += buffers * (sizeof(uchar*) + sizeof(ulong));
    size += buffers * sizeof(uint);
  }
  return SMemoryAllocDesc(8, size);
}

CShaderVariableBindingInstance_NVN* CShaderVariableBindingInstance_NVN::AllocFromScratch(
    CGraphicsDeviceContext_NVN& context, const CShaderVariableBindingInfo_NVN& info,
    uint bufferMask, TFlags flags) {
  const SMemoryAllocDesc& desc = info.mInstanceMemory;
  uchar* scratch = context.AllocContextScratchMemory(uint(desc.mSize + desc.mAlign - 1));
  uchar* memory = reinterpret_cast< uchar* >(
      (reinterpret_cast< ulong >(scratch) + desc.mAlign - 1) & (0 - desc.mAlign));

  CShaderVariableBindingInstance_NVN* instance = new (memory)
      CShaderVariableBindingInstance_NVN(bufferMask, flags, info.mBufferSizes.size());
  ulong* handles = reinterpret_cast< ulong* >(AlignUp8(reinterpret_cast< ulong >(instance + 1)));
  instance->mTextureHandles = handles;
  handles += info.mTextures.mTotal;
  instance->mImageHandles = handles;
  handles += info.mTextures.mTotal;
  instance->mMappings = reinterpret_cast< uchar** >(handles);
  handles += uint(info.mBufferSizes.size());
  instance->mAddresses = handles;
  handles += uint(info.mBufferSizes.size());
  instance->mSizes = reinterpret_cast< uint* >(handles);
  instance->mTextures = info.mTextures;
  for (int i = 0; i < info.mBufferSizes.size(); ++i) {
    instance->mMappings[i] = nullptr;
    instance->mAddresses[i] = 0;
    instance->mSizes[i] = info.mBufferSizes[i];
  }
  return instance;
}

void CShaderVariableBindingInstance_NVN::SetConstantBufferMapping(uint buffer, uchar* memory,
                                                                  ulong address) {
  mMappings[buffer] = memory;
  mAddresses[buffer] = address;
}

void CShaderVariableBindingInstance_NVN::SetConstantBufferSize(uint buffer, uint size) {
  mSizes[buffer] = size;
}

void CShaderVariableBindingInstance_NVN::FreeFromScratch(CGraphicsDeviceContext_NVN& context,
                                                         CShaderVariableBindingInstance_NVN*) {
  context.FreeContextScratchMemory();
}

void CShaderVariableBindingInstance_NVN::BindTexture(EShader stage, ushort slot, ulong handle) {
  mTextureHandles[mTextures.mFirst[stage] + slot] = handle;
}

void CShaderVariableBindingInstance_NVN::BindImage(EShader stage, ushort slot, ulong handle) {
  mImageHandles[mTextures.mFirst[stage] + slot] = handle;
}

uint CShaderVariableBindingInstance_NVN::GetTextureCountForStage(EShader stage) {
  return mTextures.mCount[stage];
}

uint CShaderVariableBindingInstance_NVN::GetImageCountForStage(EShader stage) {
  return mTextures.mCount[stage];
}

ulong* CShaderVariableBindingInstance_NVN::GetTextureArrayForStage(EShader stage) {
  return mTextureHandles + mTextures.mFirst[stage];
}

ulong* CShaderVariableBindingInstance_NVN::GetImageArrayForStage(EShader stage) {
  return mImageHandles + mTextures.mFirst[stage];
}

ulong CShaderVariableBindingInstance_NVN::GetConstantBufferGpuAddress(uint buffer) const {
  return mAddresses[buffer];
}

uchar* CShaderVariableBindingInstance_NVN::ConstantBufferMapping(uint buffer) {
  return mMappings[buffer];
}

uint CShaderVariableBindingInstance_NVN::GetConstantBufferSize(uint buffer) const {
  return mSizes[buffer];
}

CShaderVariableBindingInstance_NVN::CShaderVariableBindingInstance_NVN(uint bufferMask,
                                                                       TFlags flags,
                                                                       uint bufferCount)
: mBufferCount(bufferCount), mBufferMask(bufferMask), mFlags(flags) {}

CShaderVariableBinder_NVN::CShaderVariableBinder_NVN(CGraphicsDeviceContext_NVN& context,
                                                     CShaderVariableBindingInstance_NVN& instance,
                                                     const CShaderVariableBindingInfo_NVN& info)
: mContext(context), mInstance(instance), mInfo(info) {}

void CShaderVariableBinder_NVN::BindInt32(const CShaderVariable& var, int value) {
  BindVariableMemory(var, &value, sizeof(value));
}

void CShaderVariableBinder_NVN::BindReal32(const CShaderVariable& var, float value) {
  BindVariableMemory(var, &value, sizeof(value));
}

void CShaderVariableBinder_NVN::BindVector2f(const CShaderVariable& var, const CVector2f& value) {
  BindVariableMemory(var, &value, 0x8);
}

void CShaderVariableBinder_NVN::BindVector3f(const CShaderVariable& var, const CVector3f& value) {
  BindVariableMemory(var, &value, 0xc);
}

void CShaderVariableBinder_NVN::BindVector4f(const CShaderVariable& var, const CVector4f& value) {
  BindVariableMemory(var, &value, 0x10);
}

void CShaderVariableBinder_NVN::BindVector4i(const CShaderVariable& var, const CVector4i& value) {
  BindVariableMemory(var, &value, 0x10);
}

void CShaderVariableBinder_NVN::BindTexture(const CShaderVariable& var,
                                            const CGraphicsTextureToken& texture) {
  BindTextureAndSampler(var, texture, *texture.GetDefaultSampler());
}

void CShaderVariableBinder_NVN::BindTextureAndSampler(const CShaderVariable& var,
                                                      const CGraphicsTextureToken& texture,
                                                      const CGraphicsTextureSampler& sampler) {
  const CGraphicsTextureToken_NVN& textureNVN =
      static_cast< const CGraphicsTextureToken_NVN& >(texture);
  const CGraphicsTextureSampler_NVN& samplerNVN =
      static_cast< const CGraphicsTextureSampler_NVN& >(sampler);
  int samplerId = samplerNVN.GetId();
  if (mContext.GetSampleShading() != kSSh_Default) {
    samplerId = samplerNVN.GetPlainId();
  }
  if (textureNVN.GetBlendLodLevel() != 0xff) {
    samplerId = samplerNVN.GetBiasedId(textureNVN.GetBlendLodLevel());
  }
  BindTextureAndSamplerNVN(
      var, pfnc_nvnDeviceGetTextureHandle(&mContext.Device().Device(), textureNVN.GetDescriptorId(),
                                          samplerId));
}

void CShaderVariableBinder_NVN::BindTextureBindless(const CShaderVariable& var,
                                                    const CGraphicsTextureToken& texture) {
  BindTextureAndSamplerBindless(var, texture, *texture.GetDefaultSampler());
}

void CShaderVariableBinder_NVN::BindTextureAndSamplerBindless(
    const CShaderVariable& var, const CGraphicsTextureToken& texture,
    const CGraphicsTextureSampler& sampler) {
  const CGraphicsTextureToken_NVN& textureNVN =
      static_cast< const CGraphicsTextureToken_NVN& >(texture);
  ulong handle;
  if (texture.GetDefaultSampler().get() == &sampler) {
    handle = textureNVN.GetTextureHandle();
  } else {
    handle = pfnc_nvnDeviceGetTextureHandle(
        &mContext.Device().Device(), textureNVN.GetDescriptorId(),
        static_cast< const CGraphicsTextureSampler_NVN& >(sampler).GetId());
  }
  BindVariableMemory(var, &handle, sizeof(handle));
}

void CShaderVariableBinder_NVN::BindMutableTexture(const CShaderVariable& var,
                                                   const CGraphicsTextureToken& texture) {
  const SResource_NVN& resource = mInfo.GetResource(var);
  const ulong handle = static_cast< const CGraphicsTextureToken_NVN& >(texture).GetImageHandle();
  if (resource.mVertex.mIndex != 0xffff) {
    mInstance.BindImage(kS_Vertex, resource.mVertex.mIndex, handle);
  }
  if (resource.mGeometry.mIndex != 0xffff && mInstance.HasGeometry()) {
    mInstance.BindImage(kS_Geometry, resource.mGeometry.mIndex, handle);
  }
  if (resource.mFragment.mIndex != 0xffff) {
    mInstance.BindImage(kS_Fragment, resource.mFragment.mIndex, handle);
  }
  if (resource.mCompute.mIndex != 0xffff) {
    mInstance.BindImage(kS_Compute, resource.mCompute.mIndex, handle);
  }
}

void CShaderVariableBinder_NVN::BindCachedTransform(const CShaderVariable& var,
                                                    ECachedGraphicsTransform transform) {
  BindMatrix4f(var, mContext.TransformCache().GetCachedTransformAsMatrix(transform));
}

void CShaderVariableBinder_NVN::BindMatrix4f(const CShaderVariable& var, const CMatrix4f& value) {
  const CMatrix4f columns = value.GetTranspose();
  BindVariableMemory(var, &columns, sizeof(columns));
}

void CShaderVariableBinder_NVN::BindStorageBuffer(const CShaderVariable& var,
                                                  const CGraphicsStorageBufferToken& buffer) {
  const SResource_NVN& resource = mInfo.GetResource(var);
  const CGraphicsStorageBufferToken_NVN& bufferNVN =
      static_cast< const CGraphicsStorageBufferToken_NVN& >(buffer);
  NVNcommandBuffer& commands = mContext.Commands();
  const ulong address = bufferNVN.GetBuffer().GetAddress();
  const uint size = bufferNVN.GetDataSize();
  if (resource.mVertex.mIndex != 0xffff) {
    pfnc_nvnCommandBufferBindStorageBuffer(&commands, 0, resource.mVertex.mIndex, address, size);
  }
  if (resource.mGeometry.mIndex != 0xffff && mInstance.HasGeometry()) {
    pfnc_nvnCommandBufferBindStorageBuffer(&commands, 2, resource.mGeometry.mIndex, address, size);
  }
  if (resource.mFragment.mIndex != 0xffff) {
    pfnc_nvnCommandBufferBindStorageBuffer(&commands, 1, resource.mFragment.mIndex, address, size);
  }
  if (resource.mCompute.mIndex != 0xffff) {
    pfnc_nvnCommandBufferBindStorageBuffer(&commands, 5, resource.mCompute.mIndex, address, size);
  }
}

void CShaderVariableBinder_NVN::BindMem32(const CShaderVariable& var, uint offset,
                                          const void* data, uint size) {
  BindVariableArrayMemory(var, offset, data, size);
}

void CShaderVariableBinder_NVN::FlushGlobalConstantBuffer(
    NGraphics::EGlobalConstantBuffer buffer) {
  const ulong address = mContext.FlushGlobalConstantBuffer(buffer);
  mInstance.SetConstantBufferMapping(mInfo.mGlobalBuffers[buffer], nullptr, address);
}

void CShaderVariableBinder_NVN::BindVariableMemory(const CShaderVariable& var, const void* data,
                                                   uint size) {
  const SUniform& uniform = mInfo.GetUniform(var);
  if (mInstance.TakesVariables(uniform.x0_)) {
    CBasics::FastMemCopy(mInstance.ConstantBufferMapping(uniform.x0_) + uniform.x2_, data, size);
  }
}

void CShaderVariableBinder_NVN::BindVariableArrayMemory(const CShaderVariable& var, uint offset,
                                                        const void* data, uint size) {
  const SUniform& uniform = mInfo.GetUniform(var);
  if (mInstance.TakesVariables(uniform.x0_)) {
    CBasics::FastMemCopy(mInstance.ConstantBufferMapping(uniform.x0_) + (uniform.x2_ + offset),
                         data, size);
  }
}

void CShaderVariableBinder_NVN::BindTextureAndSamplerNVN(const CShaderVariable& var,
                                                         ulong handle) {
  const SResource_NVN& resource = mInfo.GetResource(var);
  if (resource.mVertex.mIndex != 0xffff) {
    mInstance.BindTexture(kS_Vertex, resource.mVertex.mIndex, handle);
  }
  if (resource.mGeometry.mIndex != 0xffff && mInstance.HasGeometry()) {
    mInstance.BindTexture(kS_Geometry, resource.mGeometry.mIndex, handle);
  }
  if (resource.mFragment.mIndex != 0xffff) {
    mInstance.BindTexture(kS_Fragment, resource.mFragment.mIndex, handle);
  }
  if (resource.mCompute.mIndex != 0xffff) {
    mInstance.BindTexture(kS_Compute, resource.mCompute.mIndex, handle);
  }
}

CShaderVariableBinderCached_NVN::CShaderVariableBinderCached_NVN(
    CGraphicsDeviceContext_NVN& context, CShaderVariableBindingInstance_NVN& instance,
    const CShaderVariableBindingInfo_NVN& info, uchar* memory, uint size)
: CShaderVariableBinder_NVN(context, instance, info), mMemory(memory), mSize(size) {}

void CShaderVariableBinderCached_NVN::FlushGlobalConstantBuffer(NGraphics::EGlobalConstantBuffer) {
}

void CShaderVariableBinderCached_NVN::BindVariableMemory(const CShaderVariable& var,
                                                         const void* data, uint size) {
  const SUniform& uniform = mInfo.GetUniform(var);
  if (mInstance.TakesVariables(uniform.x0_)) {
    CBasics::FastMemCopy(mMemory + uniform.x2_, data, size);
  }
}

void CShaderVariableBinderCached_NVN::BindVariableArrayMemory(const CShaderVariable& var,
                                                              uint offset, const void* data,
                                                              uint size) {
  const SUniform& uniform = mInfo.GetUniform(var);
  if (mInstance.TakesVariables(uniform.x0_)) {
    CBasics::FastMemCopy(mMemory + (uniform.x2_ + offset), data, size);
  }
}

void CShaderVariableBinderCached_NVN::BindTextureAndSamplerNVN(const CShaderVariable&, ulong) {}

void CShaderVariableBinderCached_NVN::BindStorageBuffer(const CShaderVariable&,
                                                        const CGraphicsStorageBufferToken&) {}

SConstantBufferRefCollection_NVN::SConstantBufferRefCollection_NVN() : x0_(nullptr), x8_(0) {}

CShaderVariableBinder_NVN::~CShaderVariableBinder_NVN() {}
