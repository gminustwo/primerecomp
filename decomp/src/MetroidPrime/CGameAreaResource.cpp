#include "MetroidPrime/CGameAreaResource.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/NAssetTypesList.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"

uint CGameAreaResource::CurrentVersion() {
  return NAssetTypesList::query_asset_type_info_by_type(ResType())->mWriterVersion;
}

uint CGameAreaResource::ResType() { return 'ROOM'; }

static inline NGameArea::ERoomType ReadRoomType(CInputStream& in) {
  const ushort type = in.ReadUint16();
  return NGameArea::ERoomType(type == 0xffff ? -1 : type);
}

CGameAreaResource::CGameAreaResource(const CFormDescriptor& form, CMemoryInStream& in)
: mVersion(form.GetVersion())
, mBakedLightingTexture(CObjectId::Invalid())
, mBakedLightingProbes(CObjectId::Invalid()) {
  const CFormDescriptor head(in);
  {
    const CChunkDescriptor chunk(in);
    mHeader = NGameArea::SGameAreaHeader(in);
  }
  {
    const CChunkDescriptor chunk(in);
    mPerformanceGroups.InitializeFromStream(in);
  }
  {
    const CChunkDescriptor chunk(in);
    const ushort count = in.ReadUint16();
    mGeneratedObjects.reserve(count);
    for (uint i = 0; i < count; ++i) {
      const CGuid object(in);
      const CGuid layer(in);
      mGeneratedObjects.push_back(CLayerManager::SGeneratedObjectToLayerPair{object, layer});
    }
  }
  {
    const CChunkDescriptor chunk(in);
    const ushort count = in.ReadUint16();
    mDocks.reserve(count);
    for (ushort i = 0; i < count; ++i) {
      const CGuid dockA(in);
      const CGuid roomA(in);
      const CGuid dockB(in);
      const CGuid roomB(in);
      const NGameArea::ERoomType typeA = ReadRoomType(in);
      const NGameArea::ERoomType typeB = ReadRoomType(in);
      mDocks.emplace_back(dockA, roomA, dockB, roomB, typeA, typeB);
    }
  }
  {
    const CChunkDescriptor chunk(in);
    const uint has = in.ReadUint32();
    if ((has & 1) != 0) {
      mBakedLightingTexture = CObjectId(in);
      mAtlasLookups = TAtlasLookups(in, rstl::rmemory_allocator());
    }
    if ((has & 2) != 0) {
      mBakedLightingProbes = CObjectId(in);
    }
  }
  {
    const CChunkDescriptor chunk(in);
    const ushort count = in.ReadUint16();
    mLoadUnits.reserve(count);
    for (ushort i = 0; i < count; ++i) {
      mLoadUnits.push_back(CScriptLoadUnitResourceData(in));
    }
  }
  mScriptData.InitializeFromStream(in, CScriptDataCache::kUAA_Yes);
  mScriptData.ReadLayerDataFromStream(in);
}

CGameAreaResource::~CGameAreaResource() {}

const CFactoryFnReturn FGameAreaFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                          IObjectStore* store) {
  CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  NAssetTypesList::query_asset_type_info_by_type('ROOM');
  CGameAreaResource* const object = NEW CGameAreaResource(form, in);
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CGameAreaResource >(object));
}

extern const SFactoryDefinition FGameAreaFactoryDef;
const SFactoryDefinition FGameAreaFactoryDef = {&FGameAreaFactory, 0, 'ROOM'};
