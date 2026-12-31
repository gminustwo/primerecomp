#include "Kyoto/COcclusionResourceData.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"

const CFactoryFnReturn FOcclusionFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                         IObjectStore* store) {
  CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  COcclusionResourceData* const resource = NEW COcclusionResourceData(in);
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< COcclusionResourceData >(resource));
}

COcclusionResourceData::COcclusionResourceData(CInputStream& in) : mData(in) {}

COcclusionResourceData::~COcclusionResourceData() {}

uint COcclusionResourceData::ResType() { return 'OCCL'; }

const NOcclusion::COcclusionData& COcclusionResourceData::GetOcclusionData() const { return mData; }

extern const SFactoryDefinition FOcclusionFactoryDef;
const SFactoryDefinition FOcclusionFactoryDef = {&FOcclusionFactory, 0, 'OCCL'};
