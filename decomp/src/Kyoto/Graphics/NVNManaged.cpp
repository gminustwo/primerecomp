#include "Kyoto/Graphics/NVNManaged.hpp"

#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Graphics/CGraphicsDevice_NVN.hpp"
#include "Kyoto/Graphics/NVNUtil.hpp"

namespace NVNManaged {

CMemPool::CMemPool() : mOffset(0), mSize(0), mValid(false) {}

CMemPool::~CMemPool() { Destroy(false); }

uchar* CMemPool::Destroy(bool keepMemory) {
  if (!mValid) {
    return nullptr;
  }
  pfnc_nvnMemoryPoolFinalize(&mPool);
  uchar* memory = nullptr;
  if (keepMemory) {
    memory = mMemory.release();
  } else {
    mMemory.reset();
  }
  mSize = 0;
  mValid = false;
  return memory;
}

bool CMemPool::Init(CGraphicsDevice_NVN& device, rstl::single_ptr< uchar >&& memory, ulong offset,
                    ulong size, const SGraphicsPoolAttrs& attrs) {
  NVNmemoryPoolBuilder builder;
  pfnc_nvnMemoryPoolBuilderSetDefaults(&builder);
  pfnc_nvnMemoryPoolBuilderSetStorage(&builder, memory.get() + offset, size);
  pfnc_nvnMemoryPoolBuilderSetFlags(&builder, int(attrs.mFlags));
  mValid = device.InitializeMemoryPool(mPool, builder);
  if (!mValid) {
    return false;
  }
  mMemory = rstl::move(memory);
  mAttrs = attrs;
  mOffset = offset;
  mSize = size;
  return true;
}

CDevice::CDevice() : mValid(false) {}

CDevice::~CDevice() { Destroy(); }

void CDevice::Destroy() {
  if (mValid) {
    pfnc_nvnDeviceFinalize(&mDevice);
    mValid = false;
  }
}

bool CDevice::Init() {
  // The version of the library that the game was made for.
  const int kMajorVersion = 0x37;
  const int kMinorVersion = 8;

  GetProcAddress getProcAddress;
  CBasics::FastZeroMemory(&getProcAddress, sizeof(getProcAddress));
  getProcAddress =
      reinterpret_cast< GetProcAddress >(nvnBootstrapLoader("nvnDeviceGetProcAddress"));
  if (getProcAddress == nullptr) {
    return false;
  }
  nvnLoadCProcs(nullptr, getProcAddress);

  NVNdeviceBuilder builder;
  pfnc_nvnDeviceBuilderSetDefaults(&builder);
  pfnc_nvnDeviceBuilderSetFlags(&builder, 0);
  if (pfnc_nvnDeviceInitialize(&mDevice, &builder) != 1) {
    rs_nvn_error("Failed to create nvnDevice\n");
    return false;
  }
  nvnLoadCProcs(&mDevice, getProcAddress);

  // These two don't need a device, and the game gives them none.
  NVNdevice* const none = nullptr;
  const int major = NVNUtil::get_device_integer(*none, NVNdeviceInfo(0));
  const int minor = NVNUtil::get_device_integer(*none, NVNdeviceInfo(1));
  if (major != kMajorVersion || minor < kMinorVersion) {
    rs_nvn_error("NVN API version does not match driver version!\n\tApplication: "
                 "%d.%d\n\tDriver: %d.%d\n",
                 kMajorVersion, kMinorVersion, major, minor);
    return false;
  }

  static const float kClearColor[4] = {0.f, 0.f, 0.f, 1.f};
  if (pfnc_nvnDeviceRegisterFastClearColor(&mDevice, kClearColor, 0x25) != 1) {
    rs_nvn_warning("Failed to register fast clear color.\n");
  }
  if (pfnc_nvnDeviceRegisterFastClearDepth(&mDevice, 1.f) != 1) {
    rs_nvn_warning("Failed to register fast clear depth.\n");
  }
  mValid = true;
  return true;
}

CQueue::CQueue() : mValid(false) {}

CQueue::~CQueue() { Destroy(); }

void CQueue::Destroy() {
  if (mValid) {
    pfnc_nvnQueueFinalize(&mQueue);
    mValid = false;
  }
}

bool CQueue::Init(CGraphicsDevice_NVN& device) {
  NVNqueueBuilder builder;
  pfnc_nvnQueueBuilderSetDefaults(&builder);
  pfnc_nvnQueueBuilderSetControlMemorySize(&builder,
                                           ulong(long(device.GetInfo(NVNdeviceInfo(0x5c)) << 2)));
  mValid = device.InitializeQueue(mQueue, builder);
  return mValid;
}

CBuffer::CBuffer() : mAddress(0), mPointer(nullptr), mSize(0), mValid(false) {}

CBuffer::~CBuffer() { Destroy(); }

void CBuffer::Destroy() {
  if (mValid) {
    pfnc_nvnBufferFinalize(&mBuffer);
    mAddress = 0;
    mPointer = nullptr;
    mMemory = rstl::ncrc_ptr< IGraphicsPoolAlloc >();
    mSize = 0;
    mValid = false;
  }
}

bool CBuffer::Init(CGraphicsDevice_NVN& device, NVNbufferBuilder& builder,
                   const rstl::ncrc_ptr< IGraphicsPoolAlloc >& memory, ulong size) {
  if (memory.get() == nullptr) {
    return false;
  }
  NVNmemoryPool& pool = memory->GetMemoryPool();
  const uint offset = uint(memory->GetOffset());
  const uint poolSize = uint(memory->GetSize());
  pfnc_nvnBufferBuilderSetStorage(&builder, &pool, offset, poolSize);
  mValid = device.InitializeBuffer(mBuffer, builder);
  if (!mValid) {
    return false;
  }
  mMemory = memory;
  mAddress = pfnc_nvnBufferGetAddress(&mBuffer);
  mPointer = pfnc_nvnBufferMap(&mBuffer);
  mSize = size;
  return mValid;
}

CTexture::CTexture() : mValid(false) {}

CTexture::~CTexture() { Destroy(); }

void CTexture::Destroy() {
  if (mValid) {
    pfnc_nvnTextureFinalize(&mTexture);
    mMemory = rstl::ncrc_ptr< IGraphicsPoolAlloc >();
    mValid = false;
  }
}

bool CTexture::Init(CGraphicsDevice_NVN& device, NVNtextureBuilder& builder,
                    const rstl::ncrc_ptr< IGraphicsPoolAlloc >& memory) {
  NVNmemoryPool& pool = memory->GetMemoryPool();
  pfnc_nvnTextureBuilderSetStorage(&builder, &pool, long(memory->GetOffset()));
  mValid = device.InitializeTexture(mTexture, builder);
  if (!mValid) {
    return false;
  }
  mMemory = memory;
  return mValid;
}

CSampler::CSampler() : mValid(false) {}

CSampler::~CSampler() { Destroy(); }

void CSampler::Destroy() {
  if (mValid) {
    pfnc_nvnSamplerFinalize(&mSampler);
    mValid = false;
  }
}

bool CSampler::Init(CGraphicsDevice_NVN& device, NVNsamplerBuilder& builder) {
  mValid = device.InitializeTextureSampler(mSampler, builder);
  return mValid;
}

CProgram::CProgram() : mValid(false) {}

CProgram::~CProgram() { Destroy(); }

void CProgram::Destroy() {
  if (mValid) {
    pfnc_nvnProgramFinalize(&mProgram);
    mValid = false;
  }
}

bool CProgram::Init(CGraphicsDevice_NVN& device) {
  mValid = device.InitializeProgram(mProgram);
  return mValid;
}

CWindow::CWindow() : mValid(false) {}

CWindow::~CWindow() { Destroy(); }

void CWindow::Destroy() {
  if (mValid) {
    pfnc_nvnWindowFinalize(&mWindow);
    mValid = false;
  }
}

bool CWindow::Init(CGraphicsDevice_NVN& device, NVNwindowBuilder& builder) {
  mValid = device.InitializeWindow(mWindow, builder);
  return mValid;
}

void CWindow::SetPresentationInterval(int interval) {
  if (mValid && pfnc_nvnWindowGetPresentInterval(&mWindow) != interval) {
    pfnc_nvnWindowSetPresentInterval(&mWindow, interval);
  }
}

} // namespace NVNManaged
