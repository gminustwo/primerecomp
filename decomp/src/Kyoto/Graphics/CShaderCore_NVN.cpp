#include "Kyoto/Graphics/CShaderCore_NVN.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Graphics/CFrameDelayedKiller_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsConstantBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsDevice_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsPoolAllocator.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CShader.hpp"
#include "Kyoto/Graphics/CShaderPart.hpp"
#include "Kyoto/Graphics/CShaderUtil.hpp"
#include "Kyoto/Graphics/NShaderHint.hpp"
#include "Kyoto/Graphics/NVNUtil.hpp"
#include "Kyoto/Graphics/SBuildShaderParams.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "Kyoto/Streams/CZipInputStream.hpp"
#include "rstl/algorithm.hpp"

using namespace NShaderCore;

CShaderCore_NVN::CShaderCore_NVN()
: mStages(0)
, mBoundStages(0)
, mInputMapId(kSIM_None)
, mDelayed()
, mScratchMemory(0)
, mBuilt(false)
, mMutex(CMutex::kR_Yes) {}

CShaderCore_NVN::~CShaderCore_NVN() { Destroy(); }

void CShaderCore_NVN::Destroy() {
  CFrameDelayedKiller_NVN::AddProgram(rstl::move(mPrograms[0]));
  CFrameDelayedKiller_NVN::AddProgram(rstl::move(mPrograms[1]));
  CFrameDelayedKiller_NVN::AddProgram(rstl::move(mPrograms[2]));
  CFrameDelayedKiller_NVN::AddBuffer(rstl::move(mCode));
  mControl.reset();
}

bool CShaderCore_NVN::BuildShader_AnyThread(CShader& shader, SBuildShaderParams& params) {
  Destroy();
  CGraphicsDevice_NVN& device = *CGraphicsServerDevice::NVN_Device();
  const CShaderPart* part = CShaderUtil::GetRepresentativePart(params);
  if (part == nullptr || part->GetState() == CShaderPart::kSt_Text) {
    return false;
  }

  uint stages = 0;
  LoadBinaryPools(device, *part, stages);
  mStages = stages;
  mBoundStages = (stages & kSF_Compute) != 0 ? kSF_Compute : kSF_AllGraphics;
  if (!LoadAdditionalData_AnyThread(shader, *params.mAdditionalData)) {
    return false;
  }
  if (!NShaderHint::should_decompress_on_load(params.mMaterialId, params.mIdentifier) &&
      params.x90_) {
    return true;
  }
  return EnsureShaderBuilt(nullptr, device);
}

static inline uint StageFlag(uint stage) {
  switch (stage) {
  case 1:
    return CShaderCore_NVN::kSF_Fragment;
  case 2:
    return CShaderCore_NVN::kSF_Geometry;
  case 3:
    return CShaderCore_NVN::kSF_Compute;
  default:
    return CShaderCore_NVN::kSF_Vertex;
  }
}

bool CShaderCore_NVN::LoadBinaryPools(const CGraphicsDevice_NVN&, const CShaderPart& part,
                                      uint& stages) {
  CMemoryInStream in(part.GetData().get(), part.GetSize());
  mDelayed.mCodeSize = in.ReadUint32();
  mDelayed.mControlSize = in.ReadUint32();
  in.ReadUint8();
  const uint size = in.ReadUint32();
  if (size != 0) {
    mDelayed.mPacked.resize_uninitialized(size);
    in.Get(mDelayed.mPacked.data(), size, CInputStream::kRA_Advance);
  }

  uint scratch = 0;
  const uint count = in.ReadUint32();
  for (uint i = 0; i < count; ++i) {
    const uint stage = in.ReadUint32();
    const uint codeOffset = in.ReadUint32();
    const uint controlOffset = in.ReadUint32();
    const uint a = in.ReadUint32();
    const uint b = in.ReadUint32();
    scratch = rstl::max_val(scratch, rstl::max_val(a, b));
    stages |= StageFlag(stage);
    mDelayed.mCodeOffsets.push_back(codeOffset);
    mDelayed.mControlOffsets.push_back(controlOffset);
  }
  if (scratch != 0) {
    mScratchMemory = scratch;
  }
  return true;
}

template < typename T >
static inline void SetItems(CShaderVariableBindingInfo_NVN::TItems< T >& items, const uchar* arrays,
                            const SDataOffsetAndCount& where) {
  if (where.mCount != 0) {
    items.mItems = reinterpret_cast< const T* >(arrays + where.mOffset);
    items.mCount = where.mCount;
  }
}

static inline void CountSlots(uint& count, const SBinding_NVN& slot) {
  if (slot.IsValid()) {
    count = rstl::max_val(count, uint(slot.mIndex + 1));
  }
}

bool CShaderCore_NVN::LoadAdditionalData_AnyThread(CShader& shader,
                                                   const rstl::vector< uchar >& in) {
  const SAdditionalDataHeader_NVN& header =
      *reinterpret_cast< const SAdditionalDataHeader_NVN* >(in.data());
  const uchar* data = in.data() + sizeof(SAdditionalDataHeader_NVN);
  mInfo.xa8_ = header.x0_;

  if (header.mConstantBuffers.mCount != 0) {
    const uint count = header.mConstantBuffers.mCount;
    const SConstantBuffer* buffers =
        reinterpret_cast< const SConstantBuffer* >(data + header.mConstantBuffers.mOffset);
    mInfo.mBufferSizes.reserve(count);
    const uint shared = count_shared_constant_buffers(buffers, count);
    mInfo.mSharedBuffers.reserve(shared);
    mNewSharedBuffers.reserve(mInfo.mSharedBuffers.capacity());
    for (uint i = 0; i < count; ++i) {
      const SConstantBuffer& buffer = buffers[i];
      if ((buffer.mFlags & kCBF_GlobalTransforms) != 0) {
        mInfo.mGlobalBuffers[NGraphics::kGCB_Transforms] = i;
      } else if ((buffer.mFlags & kCBF_GlobalSystemValues) != 0) {
        mInfo.mGlobalBuffers[NGraphics::kGCB_SystemValues] = i;
      } else if ((buffer.mFlags & kCBF_BakedLightProbeData) != 0) {
        mInfo.mGlobalBuffers[NGraphics::kGCB_LightProbes] = i;
      } else if (is_constant_buffer_shared(buffer)) {
        mNewSharedBuffers.push_back(SSharedBuffer(buffer, i));
      }
      mInfo.mBufferSizes.push_back(buffer.mSize);
    }
  }

  if (header.mArrays.mCount != 0) {
    const uint size = header.mArrays.mCount;
    mArrays.reset(new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(5)) uchar[size]);
    CBasics::FastMemCopy(mArrays.get(), data + header.mArrays.mOffset, size);
    SetItems(mInfo.mStageBuffers[kS_Vertex], mArrays.get(), header.mVertexBuffers);
    SetItems(mInfo.mStageBuffers[kS_Fragment], mArrays.get(), header.mFragmentBuffers);
    SetItems(mInfo.mStageBuffers[kS_Geometry], mArrays.get(), header.mGeometryBuffers);
    SetItems(mInfo.mStageBuffers[kS_Compute], mArrays.get(), header.mComputeBuffers);
    mInfo.mUniforms =
        header.mUniforms.mCount != 0
            ? reinterpret_cast< const SUniform* >(mArrays.get() + header.mUniforms.mOffset)
            : nullptr;
    mInfo.mUniformCount = header.mUniforms.mCount;
    mInfo.mResources =
        header.mResources.mCount != 0
            ? reinterpret_cast< const SResource_NVN* >(mArrays.get() + header.mResources.mOffset)
            : nullptr;
    mInfo.mResourceCount = header.mResources.mCount;
  }

  uint vertex = 0;
  uint fragment = 0;
  uint geometry = 0;
  uint compute = 0;
  for (uint i = 0; i < mInfo.mResourceCount; ++i) {
    const SResource_NVN& resource = mInfo.mResources[i];
    if (resource.mType == kRT_Texture) {
      CountSlots(vertex, resource.mVertex);
      CountSlots(fragment, resource.mFragment);
      CountSlots(geometry, resource.mGeometry);
      CountSlots(compute, resource.mCompute);
    }
  }
  CShaderVariableBindingInfo_NVN::SStageTextures& textures = mInfo.mTextures;
  CBasics::FastZeroMemory(&textures, sizeof(textures));
  textures.mFirst[kS_Vertex] = 0;
  textures.mFirst[kS_Fragment] = uchar(vertex);
  textures.mFirst[kS_Geometry] = uchar(vertex + fragment);
  textures.mFirst[kS_Compute] = uchar(vertex + fragment + geometry);
  textures.mCount[kS_Vertex] = uchar(vertex);
  textures.mCount[kS_Fragment] = uchar(fragment);
  textures.mCount[kS_Geometry] = uchar(geometry);
  textures.mCount[kS_Compute] = uchar(compute);
  textures.mTotal = uchar(vertex + fragment + geometry + compute);
  mInfo.mInstanceMemory = CShaderVariableBindingInstance_NVN::ComputeTotalMemoryAllocDesc(mInfo);

  if (header.mShaderData.mCount != 0) {
    CMemoryInStream stream(data + header.mShaderData.mOffset, header.mShaderData.mCount);
    if (!shader.LoadAdditionalDataFromStream_AnyThread(stream)) {
      return false;
    }
  }
  return true;
}

bool CShaderCore_NVN::EnsureShaderBuilt(CGraphicsDeviceContext_NVN* context,
                                        CGraphicsDevice_NVN& device) {
  if (mBuilt) {
    return true;
  }
  bool built = true;
  mMutex.Lock();
  if (!mBuilt) {
    if (BuildFromDelayedData(device, mDelayed)) {
      device.RequestShaderCodeAndUniformBufferCacheInvalidation(context);
      mBuilt = true;
      mDelayed.mPacked.clear();
      mDelayed.mPacked = rstl::vector< uchar >();
    } else {
      built = false;
    }
  }
  mMutex.Unlock();
  return built;
}

bool CShaderCore_NVN::BuildShader_GraphicsThread(CGraphicsDevice& device, CShader& shader,
                                                 SBuildShaderParams& params) {
  CShaderInputMap_NVN& inputMap = static_cast< CGraphicsDevice_NVN& >(device).InputMap();
  mSharedBufferCache = params.mSharedBuffers;
  SLoadData data;
  LoadAdditionalData_GraphicsThread(shader, data, *params.mAdditionalData);
  if ((mStages & kSF_Compute) == 0) {
    mInputMapId = inputMap.MapIdForShader(data.mInputs, data.mInputCount);
  }
  return true;
}

// The tables' places are counted from the end of the header.
const NShaderCore::SAdditionalDataHeader_NVN* additional_data_header(const rstl::vector< uchar >& data);
const uchar* additional_data_base(const NShaderCore::SAdditionalDataHeader_NVN* header);

const NShaderCore::SAdditionalDataHeader_NVN* additional_data_header(const rstl::vector< uchar >& data) {
  return reinterpret_cast< const NShaderCore::SAdditionalDataHeader_NVN* >(data.data());
}

const uchar* additional_data_base(const NShaderCore::SAdditionalDataHeader_NVN* header) {
  return reinterpret_cast< const uchar* >(header + 1);
}

bool CShaderCore_NVN::LoadAdditionalData_GraphicsThread(CShader& shader, SLoadData& data,
                                                        const rstl::vector< uchar >& in) {
  const SAdditionalDataHeader_NVN& header =
      *reinterpret_cast< const SAdditionalDataHeader_NVN* >(in.data());
  data.mInputs = reinterpret_cast< const SShaderVertexLayoutEntry* >(
      in.data() + sizeof(SAdditionalDataHeader_NVN) + header.mInputs.mOffset);
  data.mInputCount = header.mInputs.mCount;
  for (int i = 0; i < mNewSharedBuffers.size(); ++i) {
    const SSharedBuffer& buffer = mNewSharedBuffers[i];
    const uint handle = mSharedBufferCache->AddControlShader(shader, buffer.mBuffer, buffer.mSlot);
    mInfo.mSharedBuffers.push_back(SSharedConstantBufferDesc(buffer.mSlot, handle));
  }
  mNewSharedBuffers.clear();
  mNewSharedBuffers = rstl::vector< SSharedBuffer >();
  return true;
}

bool CShaderCore_NVN::SetupForCache(CGraphicsDeviceContext& context, const CShader& shader,
                                    const CShaderMaterial& material,
                                    CGraphicsConstantBufferToken& buffer, uint slot) const {
  CGraphicsDeviceContext_NVN& contextNVN = static_cast< CGraphicsDeviceContext_NVN& >(context);
  CShaderVariableBindingInstance_NVN* instance =
      CShaderVariableBindingInstance_NVN::AllocFromScratch(
          contextNVN, mInfo, 1u << slot, CShaderVariableBindingInstance_NVN::TFlags());
  const rstl::ncrc_ptr< CGraphicsConstantBuffer_NVN >& shared =
      static_cast< CGraphicsConstantBufferToken_NVN& >(buffer).GetSharedBuffer();
  const CGraphicsMemoryFrameAllocator_NVN::SAllocation memory =
      contextNVN.FrameAllocator().Alloc(shared->GetSize(), 0x100);
  shared->SetAddress(memory.mAddress);
  bool done;
  {
    CShaderVariableBinderCached_NVN binder(contextNVN, *instance, mInfo,
                                           static_cast< uchar* >(memory.mPointer), shared->GetSize());
    done = shader.BindShaderVariables_IgnoreFailure(material, binder);
  }
  CShaderVariableBindingInstance_NVN::FreeFromScratch(contextNVN, instance);
  return done;
}

static inline uint WithoutBuffer(uint slot) { return slot != ~0u ? ~(1u << slot) : ~0u; }

bool CShaderCore_NVN::SetupForInstance(CGraphicsDeviceContext& context, const CShader& shader,
                                       const CShaderMaterial& material) const {
  CGraphicsDeviceContext_NVN& contextNVN = static_cast< CGraphicsDeviceContext_NVN& >(context);
  const uchar flags = (mStages & kSF_Geometry) != 0 ? 1 : 0;
  CShaderVariableBindingInstance_NVN& instance =
      *CShaderVariableBindingInstance_NVN::AllocFromScratch(
          contextNVN, mInfo, ~0u, CShaderVariableBindingInstance_NVN::TFlags(flags));

  uint mask = WithoutBuffer(mInfo.mGlobalBuffers[NGraphics::kGCB_Transforms]) &
              WithoutBuffer(mInfo.mGlobalBuffers[NGraphics::kGCB_SystemValues]) &
              WithoutBuffer(mInfo.mGlobalBuffers[NGraphics::kGCB_LightProbes]);
  for (int i = 0; i < mInfo.mSharedBuffers.size(); ++i) {
    const SSharedConstantBufferDesc& desc = mInfo.mSharedBuffers[i];
    // The cache keeps it.
    CGraphicsConstantBufferToken* buffer =
        mSharedBufferCache->GetCachedBuffer(contextNVN, desc.mHandle).get();
    if (buffer != nullptr) {
      const ulong address =
          static_cast< CGraphicsConstantBufferToken_NVN* >(buffer)->GetSharedBuffer()->GetAddress();
      instance.SetConstantBufferMapping(desc.mSlot, nullptr, address);
      mask &= ~(1u << desc.mSlot);
    }
  }
  instance.SetBufferMask(mask);
  for (int i = 0; i < mInfo.mBufferSizes.size(); ++i) {
    if (((mask >> i) & 1) != 0) {
      const CGraphicsMemoryFrameAllocator_NVN::SAllocation memory =
          contextNVN.FrameAllocator().Alloc(mInfo.mBufferSizes[i], 0x100);
      instance.SetConstantBufferMapping(i, static_cast< uchar* >(memory.mPointer), memory.mAddress);
    }
  }

  bool done;
  {
    CShaderVariableBinder_NVN binder(contextNVN, instance, mInfo);
    done = shader.BindShaderVariables(material, binder);
  }
  if (done) {
    contextNVN.SetShaderVariableBindingInstance(&instance);
  }
  return done;
}

void CShaderCore_NVN::BindShader(CGraphicsDeviceContext_NVN& context, CGraphicsDevice_NVN& device,
                                 NVNcommandBuffer& commands) {
  if (EnsureShaderBuilt(&context, device)) {
    pfnc_nvnCommandBufferBindProgram(
        &commands, &mPrograms[context.GetSampleShading()]->GetProgram(), mBoundStages);
  }
}

void CShaderCore_NVN::UnbindShaderInstance(CGraphicsDeviceContext_NVN& context) {
  if (context.GetShaderVariableBindingInstance() != nullptr) {
    CShaderVariableBindingInstance_NVN::FreeFromScratch(
        context, context.GetShaderVariableBindingInstance());
    context.SetShaderVariableBindingInstance(nullptr);
  }
}

void CShaderCore_NVN::DestroyShader(CShader& shader) {
  if (mSharedBufferCache.get() != nullptr) {
    mSharedBufferCache->RemoveControlShader(shader);
  }
  Destroy();
}

static inline void BindStageTextures(NVNcommandBuffer& commands,
                                     CShaderVariableBindingInstance_NVN& instance, EShader stage,
                                     int stageNVN) {
  const uint count = instance.GetTextureCountForStage(stage);
  if (count != 0) {
    pfnc_nvnCommandBufferBindTextures(&commands, stageNVN, 0, count,
                                      instance.GetTextureArrayForStage(stage));
  }
}

static inline void BindStageImages(NVNcommandBuffer& commands,
                                   CShaderVariableBindingInstance_NVN& instance, EShader stage,
                                   int stageNVN) {
  const uint count = instance.GetImageCountForStage(stage);
  if (count != 0) {
    pfnc_nvnCommandBufferBindImages(&commands, stageNVN, 0, rstl::min_val(count, 8u),
                                    instance.GetImageArrayForStage(stage));
  }
}

static inline void
BindStageBuffers(NVNcommandBuffer& commands, const CShaderVariableBindingInstance_NVN& instance,
                 const CShaderVariableBindingInfo_NVN::TItems< SConstantBufferRef >& buffers,
                 int stageNVN) {
  for (uint i = 0; i < buffers.mCount; ++i) {
    const SConstantBufferRef& ref = buffers.mItems[i];
    pfnc_nvnCommandBufferBindUniformBuffer(&commands, stageNVN, ref.x0_,
                                           instance.GetConstantBufferGpuAddress(ref.x4_),
                                           instance.GetConstantBufferSize(ref.x4_));
  }
}

void CShaderCore_NVN::PreDrawCallback(CGraphicsDeviceContext_NVN& context) const {
  CShaderVariableBindingInstance_NVN& instance = *context.GetShaderVariableBindingInstance();
  NVNcommandBuffer& commands = context.Commands();
  BindStageTextures(commands, instance, kS_Vertex, 0);
  if (instance.HasGeometry()) {
    BindStageTextures(commands, instance, kS_Geometry, 2);
  }
  BindStageTextures(commands, instance, kS_Fragment, 1);
  BindStageTextures(commands, instance, kS_Compute, 5);
  BindStageImages(commands, instance, kS_Vertex, 0);
  if (instance.HasGeometry()) {
    BindStageImages(commands, instance, kS_Geometry, 2);
  }
  BindStageImages(commands, instance, kS_Fragment, 1);
  BindStageImages(commands, instance, kS_Compute, 5);
  BindStageBuffers(commands, instance, mInfo.mStageBuffers[kS_Vertex], 0);
  BindStageBuffers(commands, instance, mInfo.mStageBuffers[kS_Fragment], 1);
  BindStageBuffers(commands, instance, mInfo.mStageBuffers[kS_Geometry], 2);
  BindStageBuffers(commands, instance, mInfo.mStageBuffers[kS_Compute], 5);
}

void CShaderCore_NVN::PostDrawCallback(CGraphicsDeviceContext_NVN&) const {}

bool CShaderCore_NVN::LoadAdditionalData(CShader& shader, SLoadData& data,
                                         const rstl::vector< uchar >& in) {
  if (!LoadAdditionalData_AnyThread(shader, in)) {
    return false;
  }
  LoadAdditionalData_GraphicsThread(shader, data, in);
  return true;
}

static inline bool SetShaders(NVNManaged::CProgram& program, int shading,
                              const rstl::reserved_vector< NVNshaderData, 4 >& stages) {
  pfnc_nvnProgramSetSampleShading(&program.Program(), shading);
  return pfnc_nvnProgramSetShaders(&program.Program(), stages.size(), stages.data()) == 1;
}

bool CShaderCore_NVN::BuildFromDelayedData(CGraphicsDevice_NVN& device,
                                           const SDelayedBuildData& data) {
  mPrograms[0].reset(new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6))
                    NVNManaged::CProgram);
  if (!mPrograms[0]->Init(device)) {
    return false;
  }
  mPrograms[1].reset(new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6))
                    NVNManaged::CProgram);
  if (!mPrograms[1]->Init(device)) {
    return false;
  }
  mPrograms[2].reset(new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6))
                    NVNManaged::CProgram);
  if (!mPrograms[2]->Init(device)) {
    return false;
  }

  const uint codeSize = data.mCodeSize;
  const rstl::ncrc_ptr< IGraphicsPoolAlloc > memory = CGraphicsPoolAllocator::Alloc(
      codeSize, uint(NVNUtil::get_buffer_alignment(NVNUtil::kA_13)),
      SGraphicsAllocCtx(kGMC_2, rstl::string_l("CShaderCore_NVN")),
      SGraphicsPoolAttrs(kGMT_0, 0x62));
  if (memory.get() == nullptr) {
    return false;
  }

  CMemoryInStream packed(data.mPacked.data(), data.mPacked.size());
  CZipInputStream in(packed, data.mPacked.size(), data.mCodeSize + data.mControlSize);
  if (!memory->ReadFrom(in, 0, data.mCodeSize, true)) {
    return false;
  }
  NVNbufferBuilder builder;
  pfnc_nvnBufferBuilderSetDefaults(&builder);
  mCode.reset(new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6))
                    NVNManaged::CBuffer);
  if (!mCode->Init(device, builder, memory, codeSize)) {
    return false;
  }
  mControl.reset(static_cast< uchar* >(CMemory::Alloc(
      data.mControlSize, IAllocator::EHint(2), IAllocator::EScope(1), 8, "NA", "uint8")));
  in.Get(mControl.get(), data.mControlSize, CInputStream::kRA_Advance);

  rstl::reserved_vector< NVNshaderData, 4 > stages;
  for (int i = 0; i < data.mCodeOffsets.size(); ++i) {
    NVNshaderData stage;
    stage.mData = mCode->GetAddress() + data.mCodeOffsets[i];
    stage.mControl = mControl.get() + data.mControlOffsets[i];
    stages.push_back(stage);
  }
  if (!SetShaders(*mPrograms[0], 0, stages) || !SetShaders(*mPrograms[1], 1, stages) ||
      !SetShaders(*mPrograms[2], 2, stages)) {
    return false;
  }
  if (mScratchMemory != 0) {
    CGraphicsServerDevice::NVN_EnsureScratchMemRequirementsMet(mScratchMemory);
  }
  return true;
}
