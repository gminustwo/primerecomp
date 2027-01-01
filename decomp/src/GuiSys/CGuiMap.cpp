#include "GuiSys/CGuiMap.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/NAssetTypesList.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "rstl/ncrc_ptr.hpp"

CGuiMap::SAreaMapData::SAreaMapData(CInputStream& in)
: mAreaAssetId(in)
, mName(in)
, mAreaIndex(in.Get< int >())
, mVisibilityMode(in.Get< int >())
, mTransform(in)
, x60_(in)
, mCollisionSize(long(in.ReadUint64())) {
  if (mCollisionSize > 0) {
    mCollision = rstl::make_ncrc_ptr< CAABoxCollisionTree >(in, mCollisionSize);
  }
}

CGuiMap::CGuiMap(CInputStream& in) : mName(in) {
  const int count = in.Get< int >();
  mAreas.reserve(count);
  for (int i = 0; i < count; ++i) {
    const SAreaMapData area(in);
    mAreas.insert_sorted(area.mAreaAssetId, area);
  }
  mResourceData.reset(NEW NGuiMapFormat::CGuiMapResourceData(in));
}

CGuiMap::~CGuiMap() {}

uint CGuiMap::CurrentVersion() { return NAssetTypesList::query_asset_type_info_by_type('CMAP')->mVersion; }

void CGuiMap::CopyRenderResourceData(rstl::single_ptr< NGuiMapFormat::CGuiMapResourceData >& out) const {
  rstl::single_ptr< NGuiMapFormat::CGuiMapResourceData > copy;
  {
    NGuiMapFormat::CGuiMapResourceData data(*mResourceData);
    copy.reset(NEW NGuiMapFormat::CGuiMapResourceData(rstl::move(data)));
  }
  out = rstl::move(copy);
}

const CFactoryFnReturn FGuiMapFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                        IObjectStore* store) {
  CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  CGuiMap* const object = NEW CGuiMap(in);
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CGuiMap >(object));
}

extern const SFactoryDefinition FGuiMapFactoryDef;
const SFactoryDefinition FGuiMapFactoryDef = {&FGuiMapFactory, 0, 'CMAP'};
