#pragma once

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsDevice_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsMemoryFrameAllocator_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsQueueCommandBuffer_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsStateCache_NVN.hpp"
#include "Kyoto/Graphics/CShaderInputMap_NVN.hpp"
#include "Kyoto/Graphics/NVNManaged.hpp"
#include "Kyoto/Materials/CShaderVariable.hpp"
#include "Kyoto/Math/CAABox2f.hpp"
#include "nvn/nvn.hpp"
#include "rstl/array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGraphicsDescriptorTable_NVN;
class CGraphicsFrameBufferToken_NVN;
class CGraphicsIndexBufferToken_NVN;
class CGraphicsVertexBufferToken_NVN;
class CShaderCore_NVN;
class CShaderVariableBindingInstance_NVN;

// Every context there is on this console: the base's functions are written for this class.
class CGraphicsDeviceContext_NVN final : public CGraphicsDeviceContext {
public:
  CGraphicsDeviceContext_NVN();
  ~CGraphicsDeviceContext_NVN() override;

  bool Initialize(CGraphicsDeviceContext::EType type, const rstl::ncrc_ptr< CGraphicsDevice_NVN >& device,
                  const rstl::ncrc_ptr< NVNManaged::CQueue >& queue,
                  const rstl::rc_ptr< CGraphicsDescriptorTable_NVN >& descriptorTable);

  void BeginTargetFrame();
  void EndTargetFrame();
  void PresentTargetFrame();
  void CheckGpuFences();
  void SetMainFrameBuffer(const rstl::ncrc_ptr< CGraphicsFrameBufferToken_NVN >& frameBuffer);
  void RebindMainFrameBuffer();
  void InvalidateShaderCodeAndUniformBufferCache();
  bool IsCommandBufferRecording() const;
  const CAABox2i& GetRenderTargetBounds() const;

  // Memory that is good until the next allocation or until it is freed.
  uchar* AllocContextScratchMemory(ulong size);
  void FreeContextScratchMemory();
  // Copies the values for the shaders if they changed. Returns the address, zero without memory.
  ulong FlushGlobalConstantBuffer(NGraphics::EGlobalConstantBuffer buffer);
  void SetShaderVariableBindingInstance(CShaderVariableBindingInstance_NVN* instance);
  void FlushDelayedState();
  void ClearNvnVertexBuffers();

  const rstl::ncrc_ptr< CGraphicsQueueCommandBuffer_NVN >& CommandBuffer();

  inline CGraphicsDevice_NVN& Device() { return *mDevice; }
  inline const rstl::ncrc_ptr< CGraphicsFrameBufferToken_NVN >& GetMainFrameBuffer() const {
    return mMainFrameBuffer;
  }
  inline NVNcommandBuffer& Commands() { return mCommands->Commands(); }
  inline CGraphicsMemoryFrameAllocator_NVN& FrameAllocator() { return mFrameAllocator; }
  inline CShaderVariableBindingInstance_NVN* GetShaderVariableBindingInstance() const {
    return mBindingInstance;
  }

private:
  friend class CGraphicsDeviceContext;

  // The names of the structures here are guesses.
  struct SBoundVertexBuffers {
    inline SBoundVertexBuffers() : mToken(nullptr), mId(-1), mInputMapId(kVIM_None) {}

    inline void Set(const void* token, int id, TVertexInputMappingID inputMapId) {
      mToken = token;
      mId = id;
      mInputMapId = inputMapId;
      mRanges.clear();
    }

    const void* mToken; // of vertices or of anything
    int mId;
    TVertexInputMappingID mInputMapId;
    rstl::reserved_vector< NVNbufferRange, 4 > mRanges;
  };
  CHECK_SIZEOF(SBoundVertexBuffers, 0x58);

  // A thing and its number, which is another one when the thing was made again.
  template < typename T >
  struct TBound {
    inline TBound() : mToken(nullptr), mId(-1) {}

    T* mToken;
    int mId;
  };

  void BindNvnVertexBuffers(const CGraphicsVertexBufferToken_NVN& buffer,
                            const CGraphicsVertexBufferToken_NVN* instances, uint firstInstance);
  void BindNvnVertexBuffers(const SVertexBufferBindLayout& layout, uint firstInstance);
  void BindNvnFrameBuffer(NVNcommandBuffer& commands, CGraphicsFrameBufferToken_NVN& frameBuffer);
  void BindNvnViewports(NVNcommandBuffer& commands, const CAABox2f* viewports, uint count);
  void BindFetchData(NVNcommandBuffer& commands);
  bool SetupTransformFeedbackControlBuffer();
  static rstl::ncrc_ptr< CGraphicsQueueCommandBuffer_NVN >
  SetupCommandBuffer(const rstl::ncrc_ptr< CGraphicsDevice_NVN >& device,
                     const rstl::ncrc_ptr< NVNManaged::CQueue >& queue,
                     EGraphicsCommandBufferType type);
  void SyncInternal(const CGraphicsDeviceContext_NVN& other);

  rstl::ncrc_ptr< CGraphicsDevice_NVN > mDevice;
  SBoundVertexBuffers mVertexBuffers;
  SBoundVertexBuffers mInstanceBuffers;
  TBound< CShaderCore_NVN > mShader;
  rstl::reserved_vector< NVNbufferRange, 16 > mFetchBuffers; // those that NVN has
  TBound< const CGraphicsIndexBufferToken_NVN > mIndexBuffer;
  CGraphicsFrameBufferToken_NVN* mFrameBuffer;
  uint mColorTargetCount;
  uint mFirstInstance;
  rstl::reserved_vector< uint, 4 > mInstanceOffsets; // of the instances' buffers
  const SFetchDataDesc* mFetchData;                  // what NVN has
  rstl::array< ulong, 3 > mGlobalConstantBuffers;    // their addresses
  rstl::single_ptr< NVNManaged::CBuffer > mTransformFeedbackControl;
  rstl::reserved_vector< CAABox2f, 16 > mViewports;
  rstl::ncrc_ptr< CGraphicsQueueCommandBuffer_NVN > mCommands;
  rstl::ncrc_ptr< CGraphicsFrameBufferToken_NVN > mMainFrameBuffer;
  rstl::rc_ptr< CGraphicsDescriptorTable_NVN > mDescriptorTable;
  CShaderVariableBindingInstance_NVN* mBindingInstance;
  CGraphicsStateCache_NVN mStateCache;
  rstl::vector< uchar, TGraphicsAllocator > mScratch;
  CGraphicsMemoryFrameAllocator_NVN mFrameAllocator;
  rstl::ncrc_ptr< CGraphicsQueueCommandBuffer_NVN > xd40_; // never set here
  CShaderInputMapLocal_NVN mInputMap;
  bool mRasterizerDiscard;
};
CHECK_SIZEOF(CGraphicsDeviceContext_NVN, 0xdc0);
