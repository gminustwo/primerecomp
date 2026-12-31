#include "Kyoto/CDependencyGroup.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

CDependencyGroup::CDependencyGroup(CInputStream& in, const CObjectId& requester, IAllocator* allocator) {
  ReadFromStream(in, requester, allocator);
}

void CDependencyGroup::ReadFromStream(CInputStream& in, const CObjectId& requester, IAllocator* allocator) {
  const int count = in.ReadInt32();
  mObjects.reserve(uint(count));
  for (int i = 0; i < count; ++i) {
    const uint type = in.ReadUint32();
    const CObjectId id(in);
    mObjects.push_back(CObjectTag(type, id, requester, allocator));
  }
}

CDependencyGroup::CDependencyGroup(const rstl::vector< CObjectTag >& objects) : mObjects(objects) {}

uint CDependencyGroup::ResType() { return 'DGRP'; }

void CDependencyGroup::PutTo(COutputStream& out) const { WriteToStream(out); }

void CDependencyGroup::WriteToStream(COutputStream& out) const {
  out.WriteInt32(mObjects.size());
  for (rstl::vector< CObjectTag >::const_iterator it = mObjects.begin(); it != mObjects.end(); ++it) {
    out.WriteUint32(it->GetType());
    it->GetId().PutTo(out);
  }
}

int CDependencyGroup::GetNumAssetsOfType(uint type) const {
  int count = 0;
  for (const CObjectTag& object : mObjects) {
    if (object.GetType() == type) {
      ++count;
    }
  }
  return count;
}

const CFactoryFnReturn FDependencyGroupFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                                 IObjectStore* store) {
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  CDependencyGroup* const object = NEW CDependencyGroup(in, tag.GetRequester(), tag.GetAllocator());
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CDependencyGroup >(object));
}

extern const SFactoryDefinition FDependencyGroupFactoryDef;
const SFactoryDefinition FDependencyGroupFactoryDef = {&FDependencyGroupFactory, 0, 'DGRP'};
