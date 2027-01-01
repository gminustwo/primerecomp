#include "Kyoto/CLooseDataObject.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/NAssetTypesList.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"

uint CLooseDataObject::CurrentVersion() { return NAssetTypesList::query_asset_type_info_by_type('LDTA')->mWriterVersion; }

uint CLooseDataObject::ResType() { return 'LDTA'; }

CLooseDataObject::CLooseDataObject(CInputStream& in) : mSize(0) {
  const CChunkDescriptor chunk(in);
  mData = rstl::auto_ptr< uchar >(NEW uchar[chunk.GetSize()]);
  mSize = in.ReadBytes(mData.get(), chunk.GetSize());
}

rstl::auto_ptr< CInputStream > CLooseDataObject::GetInputStream() const {
  return rstl::auto_ptr< CInputStream >(NEW CMemoryInStream(mData.get(), mSize));
}

const CFactoryFnReturn FLooseDataFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                           IObjectStore* store) {
  CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  CLooseDataObject* const object = NEW CLooseDataObject(in);
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CLooseDataObject >(object));
}

extern const SFactoryDefinition FLooseDataFactoryDef;
const SFactoryDefinition FLooseDataFactoryDef = {&FLooseDataFactory, 0, 'LDTA'};
