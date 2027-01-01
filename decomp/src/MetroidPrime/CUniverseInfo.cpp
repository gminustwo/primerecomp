#include "MetroidPrime/CUniverseInfo.hpp"

#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/NAssetTypesList.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "Kyoto/Text/CMessageTableManager.hpp"
#include "rstl/reserve_by_doubling.hpp"

uint CUniverseInfo::CurrentVersion() {
  return NAssetTypesList::query_asset_type_info_by_type(ResType())->mWriterVersion;
}

uint CUniverseInfo::ResType() { return 'UINF'; }

CUniverseInfo::CUniverseInfo() : mStartArea(CObjectId::Invalid()) {}

CUniverseInfo::CUniverseInfo(const CFormDescriptor& form, CInputStream& in) : mStartArea(CObjectId::Invalid()) {
  const ulong end = form.GetSize() + in.GetReadPosition();
  const CObjectId unused(in);
  const CObjectId sample(in);
  if (sample != CObjectId::Invalid()) {
    const CObjectTag tag('CAUD', sample, CObjectId::Invalid(), nullptr);
    if (gpResourceStore->HasObject(tag)) {
      mLoadingSample = TCachedToken< CAudioSoundEffect >(gpResourceStore->GetObj(tag));
    }
  }
  const CChunkDescriptor chunk(in);
  mStartArea = CObjectId(in);
  mAreaInfos.clear();
  mAreaInfos.reserve(300);
  while (in.GetReadPosition() < end) {
    const CChunkDescriptor area(in);
    rstl::reserve_by_doubling(mAreaInfos, ulong(long(mAreaInfos.size() + 1)), 1);
    mAreaInfos.push_back(CAreaInfo(in));
  }
}

rstl::single_ptr< CUniverseInfo > CUniverseInfo::BuildFromToken(TToken< CUniverseInfo >& token) {
  return rstl::single_ptr< CUniverseInfo >(NEW CUniverseInfo(*token.GetT()));
}

CUniverseInfo::~CUniverseInfo() {}

const CAreaInfo* CUniverseInfo::GetAreaInfo(const CGuid& id) const {
  for (const CAreaInfo& info : mAreaInfos) {
    if (info.GetId() == id) {
      return &info;
    }
  }
  return nullptr;
}

bool CUniverseInfo::GetAreaInfoPlusChildren(const CGuid& id, rstl::vector< CAreaInfo >& out) const {
  const CAreaInfo* const first = GetAreaInfo(id);
  if (first == nullptr) {
    return false;
  }
  out.reserve(ulong(long(out.size()) + 1));
  out.push_back(*first);
  for (int i = 0; i < out.size(); ++i) {
    out.reserve(ulong(long(out[i].GetChildren().size()) + long(out.size())));
    for (const CGuid& child : out[i].GetChildren()) {
      const CAreaInfo* const info = GetAreaInfo(child);
      if (info == nullptr) {
        return false;
      }
      out.push_back(*info);
    }
  }
  return true;
}

const CAreaInfo* CUniverseInfo::GetParentZone(const CGuid& id) const {
  const CAreaInfo* info = GetAreaInfo(id);
  while (info != nullptr && info->GetType() != CAreaInfo::kT_World) {
    info = GetAreaInfo(info->GetWorldId());
  }
  return info;
}

const CAreaInfo* CUniverseInfo::GetParentHubOrLevel(const CGuid& id) const {
  const CAreaInfo* info = GetAreaInfo(id);
  while (info != nullptr && !info->IsHubOrLevel()) {
    info = GetAreaInfo(info->GetWorldId());
  }
  return info;
}

rstl::u16string CUniverseInfo::GetLocalizedAreaName(const CAreaInfo* info) const {
  rstl::u16string name;
  CMessageTableManager::Instance()->GetString(info->GetName().c_str(),
                                              rstl::reserved_vector< CMessageTableManager::STextParam, 5 >(),
                                              CMessageTableManager::kADS_No, name);
  return name;
}

rstl::optional_object< TCachedToken< CAudioSoundEffect > > CUniverseInfo::GetLoadingSample(const CAreaInfo*,
                                                                                         ELoadDirection,
                                                                                         uint) const {
  return mLoadingSample;
}

void CUniverseInfo::SetAreaInfoList(rstl::vector< CAreaInfo >&& infos) { mAreaInfos = rstl::move(infos); }

const CFactoryFnReturn FUniverseInfoFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                              IObjectStore* store) {
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  CUniverseInfo* const object = NEW CUniverseInfo(form, in);
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CUniverseInfo >(object));
}

extern const SFactoryDefinition FUniverseInfoFactoryDef;
const SFactoryDefinition FUniverseInfoFactoryDef = {&FUniverseInfoFactory, 0, 'UINF'};
