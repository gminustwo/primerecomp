#pragma once

#include "Kyoto/Graphics/CGraphicsPoolAllocator.hpp"
#include "nvn/nvn.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsDevice_NVN;

// NVN's objects, finalized with the one that has them.
namespace NVNManaged {

class CMemPool {
public:
  CMemPool();
  ~CMemPool();

  // The memory comes back when it is to be kept.
  uchar* Destroy(bool keepMemory);
  bool Init(CGraphicsDevice_NVN& device, rstl::single_ptr< uchar >&& memory, ulong offset,
            ulong size, const SGraphicsPoolAttrs& attrs);

  inline NVNmemoryPool& Pool() { return mPool; }
  inline const NVNmemoryPool& GetPool() const { return mPool; }
  inline const SGraphicsPoolAttrs& GetAttrs() const { return mAttrs; }
  inline const uchar* GetMemory() const { return mMemory.get(); }
  inline ulong GetOffset() const { return mOffset; }
  inline ulong GetSize() const { return mSize; }

private:
  NVNmemoryPool mPool;
  rstl::single_ptr< uchar > mMemory;
  SGraphicsPoolAttrs mAttrs;
  ulong mOffset; // where it begins in the memory
  ulong mSize;
  bool mValid;
};
CHECK_SIZEOF(CMemPool, 0x128);

class CDevice {
public:
  CDevice();
  ~CDevice();

  void Destroy();
  bool Init();

  inline NVNdevice& Device() { return mDevice; }
  inline const NVNdevice& GetDevice() const { return mDevice; }

private:
  NVNdevice mDevice;
  bool mValid;
};
CHECK_SIZEOF(CDevice, 0x3008);

class CQueue {
public:
  CQueue();
  ~CQueue();

  void Destroy();
  bool Init(CGraphicsDevice_NVN& device);

  inline NVNqueue& Queue() { return mQueue; }

private:
  NVNqueue mQueue;
  bool mValid;
};
CHECK_SIZEOF(CQueue, 0x2008);

class CBuffer {
public:
  CBuffer();
  ~CBuffer();

  void Destroy();
  bool Init(CGraphicsDevice_NVN& device, NVNbufferBuilder& builder,
            const rstl::ncrc_ptr< IGraphicsPoolAlloc >& memory, ulong size);

  inline const rstl::ncrc_ptr< IGraphicsPoolAlloc >& GetMemory() const { return mMemory; }
  inline ulong GetAddress() const { return mAddress; }
  inline void* GetPointer() const { return mPointer; }
  inline ulong GetSize() const { return mSize; }
  inline bool IsValid() const { return mValid; }

private:
  NVNbuffer mBuffer;
  rstl::ncrc_ptr< IGraphicsPoolAlloc > mMemory;
  ulong mAddress; // the graphics card's
  void* mPointer; // ours
  ulong mSize;
  bool mValid;
};
CHECK_SIZEOF(CBuffer, 0x60);

class CTexture {
public:
  CTexture();
  ~CTexture();

  void Destroy();
  bool Init(CGraphicsDevice_NVN& device, NVNtextureBuilder& builder,
            const rstl::ncrc_ptr< IGraphicsPoolAlloc >& memory);

  inline NVNtexture& Texture() { return mTexture; }
  inline const NVNtexture& GetTexture() const { return mTexture; }
  inline const rstl::ncrc_ptr< IGraphicsPoolAlloc >& GetMemory() const { return mMemory; }

private:
  NVNtexture mTexture;
  rstl::ncrc_ptr< IGraphicsPoolAlloc > mMemory;
  bool mValid;
};
CHECK_SIZEOF(CTexture, 0x98);

class CSampler {
public:
  CSampler();
  ~CSampler();

  void Destroy();
  bool Init(CGraphicsDevice_NVN& device, NVNsamplerBuilder& builder);

  inline const NVNsampler& GetSampler() const { return mSampler; }

private:
  NVNsampler mSampler;
  bool mValid;
};
CHECK_SIZEOF(CSampler, 0x48);

class CProgram {
public:
  CProgram();
  ~CProgram();

  void Destroy();
  bool Init(CGraphicsDevice_NVN& device);

  inline NVNprogram& Program() { return mProgram; }
  inline const NVNprogram& GetProgram() const { return mProgram; }

private:
  NVNprogram mProgram;
  bool mValid;
};
CHECK_SIZEOF(CProgram, 0x88);

class CWindow {
public:
  CWindow();
  ~CWindow();

  void Destroy();
  bool Init(CGraphicsDevice_NVN& device, NVNwindowBuilder& builder);
  void SetPresentationInterval(int interval);

  inline NVNwindow& Window() { return mWindow; }

private:
  NVNwindow mWindow;
  bool mValid;
};
CHECK_SIZEOF(CWindow, 0x188);

} // namespace NVNManaged
