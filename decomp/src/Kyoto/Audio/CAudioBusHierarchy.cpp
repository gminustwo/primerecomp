#include "Kyoto/Audio/CAudioBusHierarchy.hpp"

#include "Kyoto/CToken.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "rstl/algorithm.hpp"

static inline bool IsIdLower(const CAudioBus& bus, uchar id) { return bus.GetId() < id; }

uint CAudioBusHierarchy::ResType() { return 'CABH'; }

const CFactoryFnReturn FAudioBusHierarchyFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                                 IObjectStore* store) {
  CMemoryInStream in(data.get(), size);
  CFormDescriptor form(in);
  CAudioBusHierarchy* hierarchy = NEW CAudioBusHierarchy(form, in, tag);
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CAudioBusHierarchy >(hierarchy));
}

extern const SFactoryDefinition FAudioBusHierarchyFactoryDef;
const SFactoryDefinition FAudioBusHierarchyFactoryDef = {&FAudioBusHierarchyFactory, 0, 'CABH'};

CAudioBusHierarchy::CAudioBusHierarchy(const CFormDescriptor& form, CInputStream& in, const CObjectTag& tag) {
  const int count = in.ReadInt32();
  mBusses.reserve(count);
  for (int i = 0; i < count; ++i) {
    mBusses.emplace_back(in);
  }
  PatchUpParentPointers();
}

CAudioBusHierarchy::CAudioBusHierarchy(const CAudioBusHierarchy& other) : mBusses(other.mBusses) {
  PatchUpParentPointers();
}

CAudioBusHierarchy& CAudioBusHierarchy::operator=(const CAudioBusHierarchy& other) {
  if (this != &other) {
    rstl::vector< CAudioBus >().swap(mBusses);
    mBusses = other.mBusses;
    PatchUpParentPointers();
  }
  return *this;
}

void CAudioBusHierarchy::PatchUpParentPointers() {
  for (CAudioBus& bus : mBusses) {
    if (bus.GetParentId() != 0) {
      if (const CAudioBus* parent = GetBusById(bus.GetParentId())) {
        bus.SetParent(parent);
      }
    }
  }
}

void CAudioBusHierarchy::BuildPathNames() {}

const CAudioBus* CAudioBusHierarchy::GetBusById(uchar id) const {
  auto it = rstl::lower_bound(mBusses.begin(), mBusses.end(), id, IsIdLower);
  if (it == mBusses.end() || id < (*it).GetId()) {
    it = mBusses.end();
  }
  return it != mBusses.end() ? &*it : nullptr;
}
