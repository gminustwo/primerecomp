#include "Kyoto/Graphics/CGraphicsMemoryPool.hpp"

#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Graphics/CGraphicsDevice_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsPoolAllocator.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "nvn/nvn.hpp"
#include "rstl/single_ptr.hpp"

CGraphicsMemoryPool::CGraphicsMemoryPool(void* memory, ulong size, uint flags) {
  const ulong first = ulong(memory);
  const ulong begin = (first + 0xffff) & ~0xfffful;
  const ulong lost = begin - first;
  const ulong usable = size < lost ? 0 : (size - lost) & ~0xfffful;
  mPool.Init(*CGraphicsServerDevice::NVN_Device(),
             rstl::single_ptr< uchar >(reinterpret_cast< uchar* >(begin)), 0, usable,
             SGraphicsPoolAttrs(kGMT_None, flags));
}

CGraphicsMemoryPool::~CGraphicsMemoryPool() { mPool.Destroy(true); }

ulong CGraphicsMemoryPool::GetAlignment() { return 0x10000; }

ulong CGraphicsMemoryPool::GetGranularity() { return 0x10000; }

ulong CGraphicsMemoryPool::GetMemorySize() const {
  return pfnc_nvnMemoryPoolGetSize(&mPool.GetPool());
}

const void* CGraphicsMemoryPool::GetMemoryBegin() const {
  return pfnc_nvnMemoryPoolMap(&mPool.GetPool());
}

const void* CGraphicsMemoryPool::GetMemoryEnd() const {
  const uchar* begin = static_cast< const uchar* >(pfnc_nvnMemoryPoolMap(&mPool.GetPool()));
  return begin + pfnc_nvnMemoryPoolGetSize(&mPool.GetPool());
}

void* CGraphicsMemoryPool::Memory() { return pfnc_nvnMemoryPoolMap(&mPool.Pool()); }

void* CGraphicsMemoryPool::Write(ulong offset, const void* data, ulong size) {
  uchar* to = static_cast< uchar* >(pfnc_nvnMemoryPoolMap(&mPool.Pool())) + offset;
  CBasics::FastMemCopy(to, data, size);
  return to;
}

void CGraphicsMemoryPool::Flush(ulong offset, ulong size) {
  if ((mPool.GetAttrs().mFlags & SGraphicsPoolAttrs::kF_CpuCached) != 0) {
    pfnc_nvnMemoryPoolFlushMappedRange(&mPool.Pool(), offset, size);
  }
}

void CGraphicsMemoryPool::Invalidate(ulong offset, ulong size) {
  pfnc_nvnMemoryPoolInvalidateMappedRange(&mPool.Pool(), offset, size);
}
