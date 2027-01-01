#include "Kyoto/CDataEnumObject.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/NAssetTypesList.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/reserve_by_doubling.hpp"

template class TObjOwnerDerivedFromIObj< CDataEnumObject >;

rstl::optional_object< TLockedToken< CDataEnumObject > > CDataEnumObject::GetFromStore(CObjectId type,
                                                                                       CObjectId area) {
  if (type != CObjectId::Invalid()) {
    const CObjectTag tag('ENUM', type, area, nullptr);
    if (gpResourceStore->ObjectIsLive(tag)) {
      return TLockedToken< CDataEnumObject >(gpResourceStore->GetObj(tag));
    }
  }
  return rstl::optional_object< TLockedToken< CDataEnumObject > >();
}

uint CDataEnumObject::CurrentVersion() {
  return NAssetTypesList::query_asset_type_info_by_type('ENUM')->mWriterVersion;
}

uint CDataEnumObject::ResType() { return 'ENUM'; }

CDataEnumObject::CDataEnumObject(CInputStream& in, CObjectId id) : mId(id) {
  const uint count = in.ReadUint32();
  mValues.reserve(count);
  for (uint i = 0; i < count; ++i) {
    mValues.push_back(in.ReadUint32());
    in.SkipAhead(in.ReadInt32()); // its name
  }
  mOthers = rstl::vector< CObjectId >(in);
}

void CDataEnumObject::GetAllValues(rstl::vector< CDataEnumValue >& values) const {
  rstl::reserve_by_doubling_for_push_back(values, mValues.size());
  for (int i = 0; i < mValues.size(); ++i) {
    values.emplace_back(mValues[i]);
  }
  for (const CObjectId& other : mOthers) {
    const rstl::optional_object< TLockedToken< CDataEnumObject > > object = GetFromStore(other, mId);
    if (object.valid()) {
      (*object)->GetAllValues(values);
    }
  }
}

const CFactoryFnReturn DataEnumObjectFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                             IObjectStore* store) {
  CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  CDataEnumObject* const object = NEW CDataEnumObject(in, tag.GetRequester());
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CDataEnumObject >(object));
}

extern const SFactoryDefinition DataEnumObjectFactoryDef;
const SFactoryDefinition DataEnumObjectFactoryDef = {&DataEnumObjectFactory, 0, 'ENUM'};
