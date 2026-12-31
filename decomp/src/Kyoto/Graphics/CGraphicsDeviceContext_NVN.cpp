#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Graphics/CFrameDelayedKiller_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsDescriptorTable_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsIndexBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CGraphicsPoolAllocator.hpp"
#include "Kyoto/Graphics/CGraphicsStorageBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsTextureBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CShader.hpp"
#include "Kyoto/Graphics/CShaderCore_NVN.hpp"
#include "Kyoto/Graphics/NVNUtil.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "nvn/nvn.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/memory_array.hpp"

// All contexts are of the console's class.
static inline CGraphicsDeviceContext_NVN& ToNVN(CGraphicsDeviceContext& context) {
  return static_cast< CGraphicsDeviceContext_NVN& >(context);
}
static inline const CGraphicsDeviceContext_NVN& ToNVN(const CGraphicsDeviceContext& context) {
  return static_cast< const CGraphicsDeviceContext_NVN& >(context);
}
static inline ulong AddressOf(const CGraphicsStorageBufferToken& buffer) {
  return static_cast< const CGraphicsStorageBufferToken_NVN& >(buffer).GetBuffer().GetAddress();
}

bool operator==(const NVNbufferRange& a, const NVNbufferRange& b) {
  return a.mAddress == b.mAddress && a.mSize == b.mSize;
}

static inline const rstl::reserved_vector< uint, 4 >& GetDefaultInstanceOffsets() {
  static const rstl::reserved_vector< uint, 4 > skOffsets(4, 0);
  return skOffsets;
}

void CGraphicsDeviceContext::ResetToSaneState(
    rstl::enum_bit_field< EResetToSaneStateFlag, uchar, EResetToSaneStateFlag(8) > flags) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  if (flags.Has(kRSS_State)) {
    NVNcommandBuffer& commands = self.Commands();
    self.mStateCache.Reset();
    self.mShader.mToken = nullptr;
    self.mShader.mId = -1;
    ClearBoundVertexBuffer();
    self.mIndexBuffer.mToken = nullptr;
    self.mIndexBuffer.mId = -1;
    self.mColorTargetCount = 0;
    self.mInstanceOffsets = GetDefaultInstanceOffsets();
    self.mFetchData = nullptr;
    self.mFetchBuffers.clear();
    self.mBindingInstance = nullptr;
    self.mDescriptorTable->Bind(commands);
  }
  if (flags.Has(kRSS_FrameBuffer)) {
    self.mFrameBuffer = nullptr;
    self.RebindMainFrameBuffer();
  }
}

bool CGraphicsDeviceContext::BindFrameBuffer(CGraphicsFrameBufferToken& frameBuffer) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  if (self.mFrameBuffer != &frameBuffer) {
    NVNcommandBuffer& commands = self.Commands();
    self.BindNvnFrameBuffer(commands, static_cast< CGraphicsFrameBufferToken_NVN& >(frameBuffer));
    mViewport = frameBuffer.GetViewport();
    self.mViewports.clear();
    self.mViewports.push_back(CGraphicsMath::ConvertBox2iTo2f(mViewport));
    self.BindNvnViewports(commands, self.mViewports.data(), 1);
    self.mStateCache.BindScissorState(self.mStateCache.GetBoundState().mScissorTest,
                                      self.GetRenderTargetBounds());
  }
  return true;
}

void CGraphicsDeviceContext::ClearBoundVertexBuffer() { ToNVN(*this).ClearNvnVertexBuffers(); }

void CGraphicsDeviceContext_NVN::ClearNvnVertexBuffers() {
  mVertexBuffers.Set(nullptr, -1, kVIM_None);
  mInstanceBuffers.Set(nullptr, -1, kVIM_None);
  mFirstInstance = 0;
}

bool CGraphicsDeviceContext::BindVertexBuffer(const CGraphicsVertexBufferToken& buffer) {
  ToNVN(*this).BindNvnVertexBuffers(static_cast< const CGraphicsVertexBufferToken_NVN& >(buffer),
                                    nullptr, 0);
  return true;
}

void CGraphicsDeviceContext_NVN::BindNvnVertexBuffers(
    const CGraphicsVertexBufferToken_NVN& buffer, const CGraphicsVertexBufferToken_NVN* instances,
    uint firstInstance) {
  mVertexBuffers.Set(&buffer, buffer.GetId(), buffer.GetBindingInfo().mInputMapId);
  for (uint i = 0; i < buffer.CGraphicsVertexBufferToken_NVN::GetBufferCount(); ++i) {
    mVertexBuffers.mRanges.push_back(buffer.GetBindingInfo().mRanges[i]);
  }
  if (instances != nullptr) {
    mInstanceBuffers.Set(instances, instances->GetId(), instances->GetBindingInfo().mInputMapId);
    for (uint i = 0; i < instances->CGraphicsVertexBufferToken_NVN::GetBufferCount(); ++i) {
      mInstanceBuffers.mRanges.push_back(instances->GetBindingInfo().mRanges[i]);
    }
  } else {
    mInstanceBuffers.Set(nullptr, -1, kVIM_None);
  }
  mFirstInstance = firstInstance;
}

bool CGraphicsDeviceContext::BindVertexBuffer(const CGraphicsVertexBufferToken& buffer,
                                              const CGraphicsVertexBufferToken& instances,
                                              uint firstInstance) {
  return BindVertexBuffer(buffer, instances, firstInstance,
                          GetDefaultInstanceOffsets());
}

bool CGraphicsDeviceContext::BindVertexBuffer(
    const CGraphicsVertexBufferToken& buffer, const CGraphicsVertexBufferToken& instances,
    uint firstInstance, const rstl::reserved_vector< uint, 4 >& instanceOffsets) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  self.mInstanceOffsets = instanceOffsets;
  self.BindNvnVertexBuffers(static_cast< const CGraphicsVertexBufferToken_NVN& >(buffer),
                            &static_cast< const CGraphicsVertexBufferToken_NVN& >(instances),
                            firstInstance);
  return true;
}

bool CGraphicsDeviceContext::BindVertexBuffer(const SVertexBufferBindLayout& layout) {
  return BindVertexBuffer(layout, 0);
}

bool CGraphicsDeviceContext::BindVertexBuffer(
    const SVertexBufferBindLayout& layout, uint firstInstance,
    const rstl::reserved_vector< uint, 4 >& instanceOffsets) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  self.mInstanceOffsets = instanceOffsets;
  self.BindNvnVertexBuffers(layout, firstInstance);
  return true;
}

bool CGraphicsDeviceContext::BindVertexBuffer(const SVertexBufferBindLayout& layout,
                                              uint firstInstance) {
  return BindVertexBuffer(layout, firstInstance,
                          GetDefaultInstanceOffsets());
}

static inline NVNbufferRange RangeFrom(const NVNbufferRange& range, uint offset) {
  NVNbufferRange rest;
  rest.mAddress = range.mAddress + offset;
  rest.mSize = range.mSize - offset;
  return rest;
}

void CGraphicsDeviceContext_NVN::BindNvnVertexBuffers(const SVertexBufferBindLayout& layout,
                                                      uint firstInstance) {
  const SVertexBufferBindDesc& vertices = layout.mBuffers[0];
  if (vertices.mBuffer != nullptr) {
    const CGraphicsBufferToken_NVN* buffer =
        static_cast< const CGraphicsBufferToken_NVN* >(vertices.mBuffer);
    mVertexBuffers.Set(buffer, buffer->GetId(), vertices.mInputMapping);
    mVertexBuffers.mRanges.push_back(RangeFrom(buffer->GetRange(), vertices.mOffset));
  } else if (vertices.mVertexBuffer != nullptr) {
    const CGraphicsVertexBufferToken_NVN* buffer =
        static_cast< const CGraphicsVertexBufferToken_NVN* >(vertices.mVertexBuffer);
    mVertexBuffers.Set(buffer, buffer->GetId(), vertices.mInputMapping);
    const uint count = buffer->CGraphicsVertexBufferToken_NVN::GetBufferCount();
    for (uint i = 0; i < count; ++i) {
      mVertexBuffers.mRanges.push_back(
          RangeFrom(buffer->GetBindingInfo().mRanges[i], vertices.mOffset));
    }
  } else {
    mVertexBuffers.Set(nullptr, -1, kVIM_None);
  }

  const SVertexBufferBindDesc& instances = layout.mBuffers[1];
  if (instances.mBuffer != nullptr) {
    const CGraphicsBufferToken_NVN* buffer =
        static_cast< const CGraphicsBufferToken_NVN* >(instances.mBuffer);
    mInstanceBuffers.Set(buffer, buffer->GetId(), instances.mInputMapping);
    mInstanceBuffers.mRanges.push_back(RangeFrom(buffer->GetRange(), instances.mOffset));
  } else if (instances.mVertexBuffer != nullptr) {
    // The game takes the mapping and the offset of the vertices here.
    const CGraphicsVertexBufferToken_NVN* buffer =
        static_cast< const CGraphicsVertexBufferToken_NVN* >(instances.mVertexBuffer);
    mInstanceBuffers.Set(buffer, buffer->GetId(), vertices.mInputMapping);
    mInstanceBuffers.mRanges.push_back(
        RangeFrom(buffer->GetBindingInfo().mRanges[0], vertices.mOffset));
  } else {
    mInstanceBuffers.Set(nullptr, -1, kVIM_None);
  }
  mFirstInstance = firstInstance;
}

bool CGraphicsDeviceContext::BindIndexBuffer(const CGraphicsIndexBufferToken& buffer) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  const CGraphicsIndexBufferToken_NVN& bufferNVN =
      static_cast< const CGraphicsIndexBufferToken_NVN& >(buffer);
  const int id = bufferNVN.GetId();
  if (self.mIndexBuffer.mToken != &bufferNVN || self.mIndexBuffer.mId != id) {
    self.mIndexBuffer.mToken = &bufferNVN;
    self.mIndexBuffer.mId = id;
  }
  return true;
}

bool CGraphicsDeviceContext::BindVertexBufferForStreamOut(const CGraphicsVertexBufferToken& buffer,
                                                          uint offset) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  NVNcommandBuffer& commands = self.Commands();
  const NVNbufferRange range = RangeFrom(
      static_cast< const CGraphicsVertexBufferToken_NVN& >(buffer).GetBindingInfo().mRanges[0],
      offset);
  pfnc_nvnCommandBufferBindTransformFeedbackBuffer(&commands, 0, range.mAddress,
                                                   range.mSize & ~3ul);
  pfnc_nvnCommandBufferBeginTransformFeedback(&commands,
                                              self.mTransformFeedbackControl->GetAddress());
  return true;
}

bool CGraphicsDeviceContext::UnBindStreamOutVertexBuffer() {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  NVNcommandBuffer& commands = self.Commands();
  pfnc_nvnCommandBufferBindTransformFeedbackBuffer(&commands, 0, 0, 0);
  pfnc_nvnCommandBufferEndTransformFeedback(&commands,
                                            self.mTransformFeedbackControl->GetAddress() + 0x20);
  pfnc_nvnCommandBufferBarrier(&commands, 8);
  return true;
}

void CGraphicsDeviceContext_NVN::BindNvnFrameBuffer(NVNcommandBuffer& commands,
                                                    CGraphicsFrameBufferToken_NVN& frameBuffer) {
  pfnc_nvnCommandBufferSetRenderTargets(
      &commands, frameBuffer.GetColorCount(), frameBuffer.GetColorTextures(),
      frameBuffer.GetColorViews(), frameBuffer.GetDepthTexture(), frameBuffer.GetDepthView());
  mFrameBuffer = &frameBuffer;
  mColorTargetCount = frameBuffer.GetColorCount();
}

void CGraphicsDeviceContext_NVN::BindNvnViewports(NVNcommandBuffer& commands,
                                                  const CAABox2f* viewports, uint count) {
  float values[16][4];
  for (uint i = 0; i < count; ++i) {
    const CAABox2f box = CGraphicsMath::ConvertViewportBoxToNativeF(
        viewports[i], float(GetRenderTargetBounds().GetHeight()));
    values[i][0] = box.GetMinPoint().GetX();
    values[i][1] = box.GetMinPoint().GetY();
    values[i][2] = box.GetWidth();
    values[i][3] = box.GetHeight();
  }
  pfnc_nvnCommandBufferSetViewports(&commands, 0, count, values[0]);
}

const CGraphicsState& CGraphicsDeviceContext::GetBoundState() const {
  return ToNVN(*this).mStateCache.GetBoundState();
}

const CAABox2i& CGraphicsDeviceContext_NVN::GetRenderTargetBounds() const {
  return mFrameBuffer != nullptr ? mFrameBuffer->GetViewport() : mMainFrameBuffer->GetViewport();
}

bool CGraphicsDeviceContext::UnBindFrameBuffer() {
  ToNVN(*this).mFrameBuffer = nullptr;
  return true;
}

CGraphicsFrameBufferToken* CGraphicsDeviceContext::GetBoundFrameBuffer() {
  return ToNVN(*this).mFrameBuffer;
}

void CGraphicsDeviceContext::SetSampleShading(ESampleShading shading) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  if (mSampleShading != shading) {
    self.mShader.mToken = nullptr;
    mSampleShading = shading;
    self.mShader.mId = -1;
  }
}

bool CGraphicsDeviceContext::BindShader(CShader& shader) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  CShaderCore_NVN* core = static_cast< CShaderCore_NVN* >(shader.ShaderCore());
  const int id = core->GetId();
  if (self.mShader.mToken != core || self.mShader.mId != id) {
    core->BindShader(self, *self.mDevice, self.Commands());
    self.mShader.mToken = core;
    self.mShader.mId = id;
  }
  return true;
}

bool CGraphicsDeviceContext::BindShaderInstance(CShader& shader, const CShaderMaterial& material) {
  return shader.BindInstance(*this, material);
}

void CGraphicsDeviceContext::UnBindShaderInstance() {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  if (self.mShader.mToken != nullptr) {
    self.mShader.mToken->UnbindShaderInstance(self);
  }
}

bool CGraphicsDeviceContext::ResolveMultisampleFramebuffer(const CGraphicsFrameBufferToken& from,
                                                           CGraphicsFrameBufferToken* to) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  NVNcommandBuffer& commands = self.Commands();
  const CGraphicsFrameBufferToken_NVN& fromNVN =
      static_cast< const CGraphicsFrameBufferToken_NVN& >(from);
  if (to != nullptr) {
    const CGraphicsFrameBufferToken_NVN& toNVN =
        static_cast< const CGraphicsFrameBufferToken_NVN& >(*to);
    for (int i = 0; i < fromNVN.GetColorCount(); ++i) {
      pfnc_nvnCommandBufferDownsample(&commands, fromNVN.GetColorTextures()[i],
                                      toNVN.GetColorTextures()[i]);
    }
  } else {
    pfnc_nvnCommandBufferDownsample(&commands, fromNVN.GetColorTextures()[0],
                                    self.mMainFrameBuffer->GetColorTextures()[0]);
  }
  return true;
}

bool CGraphicsDeviceContext::CopyTexture(const CGraphicsTextureToken& from, uint fromLevel,
                                         uint fromLayer, CGraphicsTextureToken& to, uint toLevel,
                                         uint toLayer) {
  CGraphicsTextureToken_NVN::CopyTexture(
      ToNVN(*this).Commands(), static_cast< const CGraphicsTextureToken_NVN& >(from), fromLevel,
      fromLayer, static_cast< CGraphicsTextureToken_NVN& >(to), toLevel, toLayer);
  return true;
}

bool CGraphicsDeviceContext::CopyTextureSubregion(const CGraphicsTextureToken& from,
                                                  uint fromLevel, const SCopyRegion& region,
                                                  CGraphicsTextureToken& to, uint toLevel,
                                                  const SCopyOffset& toOffset) {
  NVNcommandBuffer& commands = ToNVN(*this).Commands();
  const NVNcopyRegion fromRegion =
      NVNUtil::build_copy_region(region.mOffset.mX, region.mOffset.mY, region.mOffset.mZ,
                                 region.mWidth, region.mHeight, region.mDepth);
  const NVNcopyRegion toRegion = NVNUtil::build_copy_region(
      toOffset.mX, toOffset.mY, toOffset.mZ, region.mWidth, region.mHeight, region.mDepth);
  CGraphicsTextureToken_NVN::CopyTextureSubRegion(
      commands, static_cast< const CGraphicsTextureToken_NVN& >(from), fromLevel, fromRegion,
      static_cast< CGraphicsTextureToken_NVN& >(to), toLevel, toRegion);
  return true;
}

bool CGraphicsDeviceContext::CopyTextureToBuffer(const CGraphicsTextureToken& from,
                                                 CGraphicsTextureBufferToken& to) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  return static_cast< CGraphicsTextureBufferToken_NVN& >(to).CopyTextureToBuffer(
      *self.mDevice, self.CommandBuffer(), static_cast< const CGraphicsTextureToken_NVN& >(from));
}

const rstl::ncrc_ptr< CGraphicsQueueCommandBuffer_NVN >&
CGraphicsDeviceContext_NVN::CommandBuffer() {
  return mCommands;
}

bool CGraphicsDeviceContext::CopyTextureToBuffer(const CGraphicsTextureToken& from, uint level,
                                                 uint layer, CGraphicsTextureBufferToken& to) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  return static_cast< CGraphicsTextureBufferToken_NVN& >(to).CopyTextureToBuffer(
      *self.mDevice, self.CommandBuffer(), static_cast< const CGraphicsTextureToken_NVN& >(from),
      level, layer);
}

bool CGraphicsDeviceContext::CopyBufferToBuffer(const CGraphicsStorageBufferToken& from,
                                                ulong fromOffset,
                                                const CGraphicsStorageBufferToken& to,
                                                ulong toOffset, ulong size) {
  pfnc_nvnCommandBufferCopyBufferToBuffer(&ToNVN(*this).Commands(), AddressOf(from) + fromOffset,
                                          AddressOf(to) + toOffset, size, 0);
  return true;
}

void CGraphicsDeviceContext::SetViewport(int x, int y, int width, int height) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  mViewport = CAABox2i(x, y, width + x, height + y);
  self.mViewports.clear();
  self.mViewports.push_back(CGraphicsMath::ConvertBox2iTo2f(mViewport));
  self.BindNvnViewports(self.Commands(), self.mViewports.data(), self.mViewports.size());
}

void CGraphicsDeviceContext::SetViewports(const CAABox2f* viewports, uint count) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  if (viewports == nullptr || count == 0 || count > 16) {
    return;
  }
  mViewport = CGraphicsMath::ConvertBox2fTo2i(viewports[0]);
  rstl::reserved_vector< CAABox2f, 16 > boxes;
  for (uint i = 0; i < count; ++i) {
    boxes.push_back(viewports[i]);
  }
  self.mViewports = rstl::move(boxes);
  self.BindNvnViewports(self.Commands(), self.mViewports.data(), self.mViewports.size());
}

uint CGraphicsDeviceContext::GetViewportCount() const { return ToNVN(*this).mViewports.size(); }

const CAABox2f* CGraphicsDeviceContext::GetViewports() const {
  return ToNVN(*this).mViewports.data();
}

void CGraphicsDeviceContext::SetDepthRanges(const CVector2f* ranges, uint count) {
  rstl::reserved_vector< CVector2f, 16 > all;
  for (uint i = 0; i < count; ++i) {
    all.push_back(ranges[i]);
  }
  ToNVN(*this).mStateCache.BindDepthRanges(all);
}

uint CGraphicsDeviceContext::GetDepthRangesCount() const {
  return ToNVN(*this).mStateCache.GetDepthRanges().size();
}

const CVector2f* CGraphicsDeviceContext::GetDepthRanges() const {
  return ToNVN(*this).mStateCache.GetDepthRanges().data();
}

void CGraphicsDeviceContext::BindState(const CGraphicsState& state) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  self.mStateCache.BindState(state, self.GetRenderTargetBounds());
}

void CGraphicsDeviceContext::BindExplicitState(const CGraphicsState& state) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  self.mStateCache.BindExplicitState(state, self.GetRenderTargetBounds());
}

void CGraphicsDeviceContext::BindDefaultState() {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  self.mStateCache.BindDefaultState(self.GetRenderTargetBounds());
}

void CGraphicsDeviceContext::EnableRasterizerDiscard(bool enable) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  self.mRasterizerDiscard = enable;
  pfnc_nvnCommandBufferSetRasterizerDiscard(&self.Commands(), enable);
}

static inline int ToNvnPrimitive(EPrimitive primitive) {
  static const int skPrimitives[] = {0, 1, 3, 4, 5, 10, 11, 12, 13};
  return primitive < 9 ? skPrimitives[primitive] : 4;
}

// How big an index is, as a power of two; NVN's types are the same.
static inline int ToNvnIndexType(uint type) { return type < 2 ? type : 2; }

static inline ulong IndexAddress(const CGraphicsIndexBufferToken_NVN& buffer, uint firstIndex) {
  return buffer.GetBuffer().GetAddress() + (firstIndex << buffer.GetDataType());
}

void CGraphicsDeviceContext::DrawIndexedPrimitives(EPrimitive primitive, uint firstIndex,
                                                   uint indexCount) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  if (self.mIndexBuffer.mToken == nullptr || self.mShader.mToken == nullptr ||
      self.mVertexBuffers.mToken == nullptr) {
    return;
  }
  NVNcommandBuffer& commands = self.Commands();
  self.FlushDelayedState();
  self.BindFetchData(commands);
  self.mShader.mToken->PreDrawCallback(self);
  const CGraphicsIndexBufferToken_NVN& indices = *self.mIndexBuffer.mToken;
  pfnc_nvnCommandBufferDrawElements(&commands, ToNvnPrimitive(primitive),
                                    ToNvnIndexType(indices.GetDataType()), indexCount,
                                    IndexAddress(indices, firstIndex));
  self.mShader.mToken->PostDrawCallback(self);
}

void CGraphicsDeviceContext_NVN::FlushDelayedState() { mStateCache.Flush(*this); }

void CGraphicsDeviceContext_NVN::BindFetchData(NVNcommandBuffer& commands) {
  const TShaderInputMappingID shader = mShader.mToken->GetInputMapId();
  CShaderInputMap_NVN& inputMap = mDevice->InputMap();
  const SFetchDataDesc* desc;
  rstl::reserved_vector< NVNbufferRange, 16 > buffers;
  if (mInstanceBuffers.mToken == nullptr) {
    desc = mInputMap.FindOrBuildShaderFetchData(inputMap, shader, mVertexBuffers.mInputMapId);
    if (desc == nullptr) {
      return;
    }
    buffers.resize_uninitialized(desc->mStreamBuffers.size());
    for (int i = 0; i < buffers.size(); ++i) {
      buffers[i] = mVertexBuffers.mRanges[desc->mStreamBuffers[i]];
    }
  } else {
    const TVertexInputMappingID merged = mInputMap.MapIdForMergedVertexBuffers(
        inputMap, mVertexBuffers.mInputMapId, mInstanceBuffers.mInputMapId);
    desc = mInputMap.FindOrBuildShaderFetchData(inputMap, shader, merged);
    if (desc == nullptr) {
      return;
    }
    buffers.resize_uninitialized(desc->mStreamBuffers.size());
    for (int i = 0; i < buffers.size(); ++i) {
      const uint buffer = desc->mStreamBuffers[i];
      if (desc->mStreamKinds[i] == kVBK_Vertices) {
        buffers[i] = mVertexBuffers.mRanges[buffer];
      } else {
        buffers[i] = RangeFrom(mInstanceBuffers.mRanges[buffer], mInstanceOffsets[buffer]);
      }
    }
  }

  bool same = buffers.size() == mFetchBuffers.size();
  for (int i = 0; same && i < buffers.size(); ++i) {
    same = buffers[i] == mFetchBuffers[i];
  }
  if (!same) {
    mFetchBuffers = buffers;
    pfnc_nvnCommandBufferBindVertexBuffers(&commands, 0, buffers.size(), buffers.data());
  }
  if (mFetchData != desc) {
    pfnc_nvnCommandBufferBindVertexAttribState(&commands, desc->mAttribs.size(),
                                               desc->mAttribs.data());
    pfnc_nvnCommandBufferBindVertexStreamState(&commands, desc->mStreams.size(),
                                               desc->mStreams.data());
    mFetchData = desc;
  }
}

void CGraphicsDeviceContext::DrawIndexedPrimitives(EPrimitive primitive, uint firstVertex,
                                                   uint firstIndex, uint indexCount) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  if (self.mIndexBuffer.mToken == nullptr || self.mShader.mToken == nullptr ||
      self.mVertexBuffers.mToken == nullptr) {
    return;
  }
  NVNcommandBuffer& commands = self.Commands();
  self.FlushDelayedState();
  self.BindFetchData(commands);
  self.mShader.mToken->PreDrawCallback(self);
  const CGraphicsIndexBufferToken_NVN& indices = *self.mIndexBuffer.mToken;
  pfnc_nvnCommandBufferDrawElementsBaseVertex(
      &commands, ToNvnPrimitive(primitive), ToNvnIndexType(indices.GetDataType()), indexCount,
      IndexAddress(indices, firstIndex), firstVertex);
  self.mShader.mToken->PostDrawCallback(self);
}

void CGraphicsDeviceContext::DrawPrimitives(EPrimitive primitive, uint firstVertex,
                                            uint vertexCount) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  if (self.mShader.mToken == nullptr) {
    return;
  }
  NVNcommandBuffer& commands = self.Commands();
  self.FlushDelayedState();
  if (self.mVertexBuffers.mToken != nullptr) {
    self.BindFetchData(commands);
  }
  self.mShader.mToken->PreDrawCallback(self);
  pfnc_nvnCommandBufferDrawArrays(&commands, ToNvnPrimitive(primitive), firstVertex, vertexCount);
  self.mShader.mToken->PostDrawCallback(self);
}

void CGraphicsDeviceContext::DrawInstancedPrimitives(EPrimitive primitive, uint firstVertex,
                                                     uint vertexCount, uint instanceCount) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  if (self.mShader.mToken == nullptr) {
    return;
  }
  NVNcommandBuffer& commands = self.Commands();
  self.FlushDelayedState();
  if (self.mVertexBuffers.mToken != nullptr) {
    self.BindFetchData(commands);
  }
  self.mShader.mToken->PreDrawCallback(self);
  pfnc_nvnCommandBufferDrawArraysInstanced(&commands, ToNvnPrimitive(primitive), firstVertex,
                                           vertexCount, self.mFirstInstance, instanceCount);
  self.mShader.mToken->PostDrawCallback(self);
}

void CGraphicsDeviceContext::DrawInstancedIndexedPrimitives(EPrimitive primitive, uint firstIndex,
                                                            uint indexCount, uint instanceCount) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  if (self.mIndexBuffer.mToken == nullptr || self.mShader.mToken == nullptr ||
      self.mVertexBuffers.mToken == nullptr) {
    return;
  }
  NVNcommandBuffer& commands = self.Commands();
  self.FlushDelayedState();
  self.BindFetchData(commands);
  self.mShader.mToken->PreDrawCallback(self);
  const CGraphicsIndexBufferToken_NVN& indices = *self.mIndexBuffer.mToken;
  pfnc_nvnCommandBufferDrawElementsInstanced(
      &commands, ToNvnPrimitive(primitive), ToNvnIndexType(indices.GetDataType()), indexCount,
      IndexAddress(indices, firstIndex), 0, self.mFirstInstance, instanceCount);
  self.mShader.mToken->PostDrawCallback(self);
}

void CGraphicsDeviceContext::DrawInstancedPrimitivesIndirect(
    EPrimitive primitive, const CGraphicsStorageBufferToken& arguments, uint offset,
    uint drawCount, uint stride) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  if (self.mShader.mToken == nullptr) {
    return;
  }
  NVNcommandBuffer& commands = self.Commands();
  self.FlushDelayedState();
  if (self.mVertexBuffers.mToken != nullptr) {
    self.BindFetchData(commands);
  }
  self.mShader.mToken->PreDrawCallback(self);
  ulong address = AddressOf(arguments) + offset;
  const int primitiveNVN = ToNvnPrimitive(primitive);
  for (uint i = 0; i < drawCount; ++i) {
    pfnc_nvnCommandBufferDrawArraysIndirect(&commands, primitiveNVN, address);
    address += stride;
  }
  self.mShader.mToken->PostDrawCallback(self);
}

void CGraphicsDeviceContext::DrawInstancedIndexedPrimitivesIndirect(
    EPrimitive primitive, const CGraphicsStorageBufferToken& arguments, uint offset,
    uint drawCount, uint stride) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  if (self.mIndexBuffer.mToken == nullptr || self.mShader.mToken == nullptr ||
      self.mVertexBuffers.mToken == nullptr) {
    return;
  }
  NVNcommandBuffer& commands = self.Commands();
  self.FlushDelayedState();
  self.BindFetchData(commands);
  self.mShader.mToken->PreDrawCallback(self);
  ulong address = AddressOf(arguments) + offset;
  const int primitiveNVN = ToNvnPrimitive(primitive);
  const CGraphicsIndexBufferToken_NVN& indices = *self.mIndexBuffer.mToken;
  const int indexType = ToNvnIndexType(indices.GetDataType());
  const ulong indexAddress = indices.GetBuffer().GetAddress();
  for (uint i = 0; i < drawCount; ++i) {
    pfnc_nvnCommandBufferDrawElementsIndirect(&commands, primitiveNVN, indexType, indexAddress,
                                              address);
    address += stride;
  }
  self.mShader.mToken->PostDrawCallback(self);
}

void CGraphicsDeviceContext::DrawInstancedIndexedPrimitivesMulti(
    EPrimitive primitive,
    const rstl::memory_array< const SDrawInstancedIndexedIndirectData >& draws) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  if (self.mIndexBuffer.mToken == nullptr || self.mShader.mToken == nullptr ||
      self.mVertexBuffers.mToken == nullptr) {
    return;
  }
  NVNcommandBuffer& commands = self.Commands();
  self.FlushDelayedState();
  self.BindFetchData(commands);
  self.mShader.mToken->PreDrawCallback(self);
  const int primitiveNVN = ToNvnPrimitive(primitive);
  const CGraphicsIndexBufferToken_NVN& indices = *self.mIndexBuffer.mToken;
  const uint shift = indices.GetDataType();
  const int indexType = ToNvnIndexType(shift);
  const ulong indexAddress = indices.GetBuffer().GetAddress();
  for (const SDrawInstancedIndexedIndirectData* draw = draws.begin(); draw != draws.end();
       ++draw) {
    pfnc_nvnCommandBufferDrawElementsInstanced(
        &commands, primitiveNVN, indexType, draw->mIndexCount,
        indexAddress + (draw->mFirstIndex << shift), draw->mFirstVertex, draw->mFirstInstance,
        draw->mInstanceCount);
  }
  self.mShader.mToken->PostDrawCallback(self);
}

void CGraphicsDeviceContext::DrawInstancedPrimitivesMulti(
    EPrimitive primitive, const rstl::memory_array< const SDrawInstancedIndirectData >& draws) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  if (self.mIndexBuffer.mToken == nullptr || self.mShader.mToken == nullptr ||
      self.mVertexBuffers.mToken == nullptr) {
    return;
  }
  NVNcommandBuffer& commands = self.Commands();
  self.FlushDelayedState();
  self.BindFetchData(commands);
  self.mShader.mToken->PreDrawCallback(self);
  const int primitiveNVN = ToNvnPrimitive(primitive);
  for (const SDrawInstancedIndirectData* draw = draws.begin(); draw != draws.end(); ++draw) {
    pfnc_nvnCommandBufferDrawArraysInstanced(&commands, primitiveNVN, draw->mFirstVertex,
                                             draw->mVertexCount, draw->mFirstInstance,
                                             draw->mInstanceCount);
  }
  self.mShader.mToken->PostDrawCallback(self);
}

void CGraphicsDeviceContext::DispatchCompute(uint x, uint y, uint z) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  if (self.mShader.mToken == nullptr) {
    return;
  }
  NVNcommandBuffer& commands = self.Commands();
  self.FlushDelayedState();
  self.mShader.mToken->PreDrawCallback(self);
  pfnc_nvnCommandBufferDispatchCompute(&commands, x, y, z);
  self.mShader.mToken->PostDrawCallback(self);
}

void CGraphicsDeviceContext::DispatchComputeIndirect(const CGraphicsStorageBufferToken& arguments,
                                                     uint offset) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  if (self.mShader.mToken == nullptr) {
    return;
  }
  NVNcommandBuffer& commands = self.Commands();
  self.FlushDelayedState();
  self.mShader.mToken->PreDrawCallback(self);
  pfnc_nvnCommandBufferDispatchComputeIndirect(&commands, AddressOf(arguments) + offset);
  self.mShader.mToken->PostDrawCallback(self);
}

void CGraphicsDeviceContext::ClearTarget(
    rstl::enum_bit_field< EClearTarget, uchar, EClearTarget(3) > targets) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  NVNcommandBuffer& commands = self.Commands();
  self.FlushDelayedState();
  if (targets.Has(kCT_Color)) {
    for (uint i = 0; i < self.mColorTargetCount; ++i) {
      pfnc_nvnCommandBufferClearColor(&commands, i,
                                      reinterpret_cast< const float* >(
                                          &self.mStateCache.GetPendingState().mClearColor), 0xf);
    }
  }
  if (targets.Has(kCT_Depth) || targets.Has(kCT_Stencil)) {
    pfnc_nvnCommandBufferClearDepthStencil(&commands, self.mStateCache.GetPendingState().mClearDepth,
                                           targets.Has(kCT_Depth),
                                           self.mStateCache.GetPendingState().mClearStencil,
                                           targets.Has(kCT_Stencil) ? -1 : 0);
  }
}

void CGraphicsDeviceContext::InsertBarrier(EBarrierType type) {
  NVNcommandBuffer& commands = ToNVN(*this).Commands();
  switch (type) {
  case kBT_WaitFor0:
    pfnc_nvnCommandBufferBarrier(&commands, 0x11);
    break;
  case kBT_WaitFor1:
    pfnc_nvnCommandBufferBarrier(&commands, 0x12);
    break;
  case kBT_WaitFor2:
    pfnc_nvnCommandBufferBarrier(&commands, 0x14);
    break;
  case kBT_WaitFor3:
    pfnc_nvnCommandBufferBarrier(&commands, 0x28);
    break;
  case kBT_WaitFor4:
    pfnc_nvnCommandBufferBarrier(&commands, 0x21);
    break;
  case kBT_WaitFor5:
    pfnc_nvnCommandBufferBarrier(&commands, 0x22);
    break;
  }
}

void CGraphicsDeviceContext::PerformTiledCacheAction(ETiledCacheAction action) {
  if (uint(action) < 6) {
    pfnc_nvnCommandBufferSetTiledCacheAction(&ToNVN(*this).Commands(), action + 1);
  }
}

CGraphicsDeviceContext_NVN::CGraphicsDeviceContext_NVN()
: mFrameBuffer(nullptr)
, mColorTargetCount(0)
, mFirstInstance(0)
, mInstanceOffsets(4, 0)
, mFetchData(nullptr)
, mBindingInstance(nullptr)
, mRasterizerDiscard(false) {
  mGlobalConstantBuffers[0] = 0;
  mGlobalConstantBuffers[1] = 0;
  mGlobalConstantBuffers[2] = 0;
}

CGraphicsDeviceContext_NVN::~CGraphicsDeviceContext_NVN() {
  CFrameDelayedKiller_NVN::AddBuffer(rstl::move(mTransformFeedbackControl));
}

bool CGraphicsDeviceContext_NVN::Initialize(
    CGraphicsDeviceContext::EType type, const rstl::ncrc_ptr< CGraphicsDevice_NVN >& device,
    const rstl::ncrc_ptr< NVNManaged::CQueue >& queue,
    const rstl::rc_ptr< CGraphicsDescriptorTable_NVN >& descriptorTable) {
  if (device.get() == nullptr || queue.get() == nullptr || descriptorTable.get() == nullptr) {
    return false;
  }
  mDevice = device;
  mDescriptorTable = descriptorTable;
  InitializeBase(type);
  mStateCache.Init();
  mCommands = SetupCommandBuffer(mDevice, queue, EGraphicsCommandBufferType(type == kT_Deferred));
  if (mCommands.get() == nullptr) {
    return false;
  }
  mScratch.reserve(0x100);
  if (!mFrameAllocator.Initialize(mDevice, mCommands, 0x100000, 0x20)) {
    return false;
  }
  return SetupTransformFeedbackControlBuffer();
}

rstl::ncrc_ptr< CGraphicsQueueCommandBuffer_NVN > CGraphicsDeviceContext_NVN::SetupCommandBuffer(
    const rstl::ncrc_ptr< CGraphicsDevice_NVN >& device,
    const rstl::ncrc_ptr< NVNManaged::CQueue >& queue, EGraphicsCommandBufferType type) {
  const int minCommandSize = rstl::max_val(device->GetInfo(NVNdeviceInfo(0x15)), 0x1000);
  const int minControlSize = rstl::max_val(device->GetInfo(NVNdeviceInfo(0x16)), 0x400);
  const int commandAlign = device->GetInfo(NVNdeviceInfo(0x13));
  const int controlAlign = device->GetInfo(NVNdeviceInfo(0x14));
  rstl::ncrc_ptr< CGraphicsQueueCommandBuffer_NVN > commands =
      rstl::make_ncrc_ptr< CGraphicsQueueCommandBuffer_NVN >(
          *device, queue, device->GetMemoryCache(), minCommandSize, commandAlign, minControlSize,
          controlAlign, type);
  if (!commands->Init(device)) {
    rs_nvn_error("Failed to initialize queue cb\n");
    return rstl::ncrc_ptr< CGraphicsQueueCommandBuffer_NVN >();
  }
  return commands;
}

bool CGraphicsDeviceContext_NVN::SetupTransformFeedbackControlBuffer() {
  if (mTransformFeedbackControl.get() != nullptr) {
    return true;
  }
  const uint size = 0x40;
  const int align = NVNUtil::get_buffer_alignment(NVNUtil::TAccess(0x800));
  const uint flags = NVNUtil::get_mem_flags_for_no_cpu_access(size);
  const rstl::ncrc_ptr< IGraphicsPoolAlloc > memory = CGraphicsPoolAllocator::Alloc(
      size, align, SGraphicsAllocCtx(kGMC_5, rstl::string_l("TransformFeedbackControlBuffer")),
      SGraphicsPoolAttrs(kGMT_0, flags));
  if (memory.get() == nullptr) {
    return false;
  }
  NVNbufferBuilder builder;
  pfnc_nvnBufferBuilderSetDefaults(&builder);
  rstl::single_ptr< NVNManaged::CBuffer > buffer(
      new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6)) NVNManaged::CBuffer);
  if (!buffer->Init(*mDevice, builder, memory, size)) {
    return false;
  }
  mTransformFeedbackControl = rstl::move(buffer);
  return true;
}

void CGraphicsDeviceContext::Sync(const CGraphicsDeviceContext& other) {
  ToNVN(*this).SyncInternal(ToNVN(other));
}

void CGraphicsDeviceContext_NVN::SyncInternal(const CGraphicsDeviceContext_NVN& other) {
  NVNcommandBuffer& commands = Commands();
  mMainFrameBuffer = other.mMainFrameBuffer;
  mBindingInstance = nullptr;
  mSampleShading = other.mSampleShading;
  mShader.mToken = nullptr;
  mShader.mId = -1;
  ResetToSaneState(CResetToSaneStateFlags(0xfd));
  mStateCache.Sync(other.mStateCache, GetRenderTargetBounds());
  SyncGlobalConstantBufferCaches(other);
  mViewport = other.mViewport;
  mViewports = other.mViewports;
  BindNvnViewports(commands, mViewports.data(), mViewports.size());
  if (other.mFrameBuffer != nullptr) {
    mFrameBuffer = nullptr;
    BindNvnFrameBuffer(commands, *other.mFrameBuffer);
    mStateCache.BindScissorState(mStateCache.GetBoundState().mScissorTest,
                                 GetRenderTargetBounds());
  }
}

void CGraphicsDeviceContext::BeginDeferredRendering() {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  self.CheckGpuFences();
  self.mCommands->StartRecording();
  self.mDescriptorTable->Bind(self.Commands());
}

void CGraphicsDeviceContext_NVN::CheckGpuFences() { mFrameAllocator.CheckGpuFences(); }

uint CGraphicsDeviceContext::EndDeferredRendering() {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  self.mCommands->StopRecording();
  const SDeferredExecution execution = self.mDevice->AllocFrameDeferredExecutionHandle();
  execution.mToken->mCommands = self.mCommands;
  execution.mToken->mRecording = self.mCommands->GetRecording();
  ValidateForEndDeferredRendering();
  return execution.mHandle;
}

void CGraphicsDeviceContext::ExecuteDeferredToken(uint handle) {
  CGraphicsDeviceContext_NVN& self = ToNVN(*this);
  CGraphicsDeferredExecutionToken_NVN* token = self.mDevice->FindDeferredExecutionToken(handle);
  if (token == nullptr) {
    return;
  }
  self.mDevice->HandlePreDeferredCommandBufferSubmissionRequests(self);
  token->mCommands->SubmitRecordingToBuffer(*self.mCommands, token->mRecording);
  self.mDevice->FreeFrameDeferredExecutionHandle(handle);
}

void CGraphicsDeviceContext_NVN::BeginTargetFrame() {
  if (mCommands.get() == nullptr) {
    return;
  }
  mCommands->BeginTargetFrame();
  if (mCommands->IsRecording()) {
    ResetToSaneState(CResetToSaneStateFlags(0xff));
  }
  mTransformCache.MarkChanged();
  mSystemValues.MarkChanged();
  mLightProbes.mChanged = true;
  CheckGpuFences();
  if (mCommands->IsRecording()) {
    InvalidateShaderCodeAndUniformBufferCache();
  }
}

void CGraphicsDeviceContext_NVN::InvalidateShaderCodeAndUniformBufferCache() {
  if (mType == kT_Deferred) {
    if (mDevice.get() != nullptr) {
      mDevice->RequestShaderCodeAndUniformBufferCacheInvalidation(this);
    }
  } else if (mType == kT_Immediate) {
    pfnc_nvnCommandBufferBarrier(&Commands(), 0x20);
  }
}

void CGraphicsDeviceContext_NVN::EndTargetFrame() {
  ResetToSaneState(CResetToSaneStateFlags(0xff));
}

void CGraphicsDeviceContext_NVN::PresentTargetFrame() {}

void CGraphicsDeviceContext_NVN::SetMainFrameBuffer(
    const rstl::ncrc_ptr< CGraphicsFrameBufferToken_NVN >& frameBuffer) {
  mMainFrameBuffer = frameBuffer;
}

void CGraphicsDeviceContext_NVN::RebindMainFrameBuffer() {
  if (mMainFrameBuffer.get() != nullptr) {
    mFrameBuffer = nullptr;
    BindFrameBuffer(*mMainFrameBuffer);
  }
}

bool CGraphicsDeviceContext_NVN::IsCommandBufferRecording() const {
  return mCommands.get() != nullptr && mCommands->IsRecording();
}

uchar* CGraphicsDeviceContext_NVN::AllocContextScratchMemory(ulong size) {
  mScratch.resize_uninitialized(size);
  return mScratch.data();
}

void CGraphicsDeviceContext_NVN::FreeContextScratchMemory() { mScratch.clear(); }

ulong CGraphicsDeviceContext_NVN::FlushGlobalConstantBuffer(
    NGraphics::EGlobalConstantBuffer buffer) {
  switch (buffer) {
  case NGraphics::kGCB_Transforms:
    if (mTransformCache.mChanged) {
      typedef SGraphicsTransformCache_POD SGraphicsTransformCache_POD;
      const SGraphicsTransformCache_POD& from = mTransformCache.mTransforms;
      mTransformCache.mChanged = false;
      const CGraphicsMemoryFrameAllocator_NVN::SAllocation memory =
          mFrameAllocator.Alloc(sizeof(SGraphicsTransformCache_POD), 0x100);
      if (memory.mPointer == nullptr) {
        return 0;
      }
      SGraphicsTransformCache_POD& to = *static_cast< SGraphicsTransformCache_POD* >(memory.mPointer);
      to.mModelToClip = from.mModelToClip.GetTranspose();
      CBasics::FastMemCopy(&to.mModelToViewInverseTranspose, &from.mModelToViewInverseTranspose,
                           sizeof(CTransform4f));
      CBasics::FastMemCopy(&to.mModelToView, &from.mModelToView, sizeof(CTransform4f));
      CBasics::FastMemCopy(&to.mModelToWorld, &from.mModelToWorld, sizeof(CTransform4f));
      CBasics::FastMemCopy(&to.mWorldToModel, &from.mWorldToModel, sizeof(CTransform4f));
      CBasics::FastMemCopy(&to.mWorldToView, &from.mWorldToView, sizeof(CTransform4f));
      CBasics::FastMemCopy(&to.mBakedToView, &from.mBakedToView, sizeof(CTransform4f));
      to.mViewToClip = from.mViewToClip.GetTranspose();
      to.mClipToView = from.mClipToView.GetTranspose();
      to.mCustom0 = from.mCustom0.GetTranspose();
      mGlobalConstantBuffers[NGraphics::kGCB_Transforms] = memory.mAddress;
    }
    break;
  case NGraphics::kGCB_SystemValues:
    if (mSystemValues.mChanged) {
      mSystemValues.mChanged = false;
      const CGraphicsMemoryFrameAllocator_NVN::SAllocation memory =
          mFrameAllocator.Alloc(sizeof(mSystemValues.mValues), 0x100);
      if (memory.mPointer == nullptr) {
        return 0;
      }
      CBasics::FastMemCopy(memory.mPointer, &mSystemValues.mValues, sizeof(mSystemValues.mValues));
      mGlobalConstantBuffers[NGraphics::kGCB_SystemValues] = memory.mAddress;
    }
    break;
  case NGraphics::kGCB_LightProbes:
    if (mLightProbes.mChanged) {
      const ulong size = mLightProbes.mProbes.size() * sizeof(NLightProbe::SProbeNonlinearGPU);
      mLightProbes.mChanged = false;
      const CGraphicsMemoryFrameAllocator_NVN::SAllocation memory =
          mFrameAllocator.Alloc(size, 0x100);
      if (memory.mPointer == nullptr) {
        return 0;
      }
      CBasics::FastMemCopy(memory.mPointer, mLightProbes.mProbes.data(), size);
      mGlobalConstantBuffers[NGraphics::kGCB_LightProbes] = memory.mAddress;
    }
    break;
  default:
    return 0;
  }
  return mGlobalConstantBuffers[buffer];
}

void CGraphicsDeviceContext_NVN::SetShaderVariableBindingInstance(
    CShaderVariableBindingInstance_NVN* instance) {
  mBindingInstance = instance;
}
