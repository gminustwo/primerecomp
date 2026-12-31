#include "Kyoto/DataBag/CDataBagManagerRef.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Threads/CSpinLock.hpp"
#include "rstl/new.hpp"

static CSpinLock sLock(32);
static rstl::weak_ptr< CDataBagManager > sManager;

rstl::strong_ptr< CDataBagManager > CDataBagManagerRef::AcquireRef() {
  rstl::strong_ptr< CDataBagManager > ref = sManager.lock();
  if (!ref.get()) {
    return AcquireNewRef();
  }
  return ref;
}

rstl::strong_ptr< CDataBagManager > CDataBagManagerRef::AcquireNewRef() {
  sLock.Lock();
  rstl::strong_ptr< CDataBagManager > ref = sManager.lock();
  if (!ref.get()) {
    CMemory::COverrideAllocationHintPusher hint(IAllocator::kHI_Object);
    // The game moves this one.
    ref.operator=< CDataBagManager >(rstl::strong_ptr< CDataBagManager >(NEW CDataBagManager));
    sManager = ref;
  }
  sLock.Unlock();
  return ref;
}

CDataBagManagerRef::CDataBagManagerRef() : mManager(AcquireRef()) {}

CDataBagManagerRef::~CDataBagManagerRef() {}
