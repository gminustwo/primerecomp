#include "MetroidPrime/CAreaPakManager.hpp"

#include "Kyoto/Basics/CFileBasics.hpp"
#include "Kyoto/Basics/CStringExtras.hpp"
#include "Kyoto/CMD5.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/FileSystem/CFileSystemCache.hpp"
#include "Kyoto/FileSystem/NGameFile.hpp"
#include "Kyoto/NAssetTypesList.hpp"
#include "Kyoto/Streams/CDiskInStream.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "MetroidPrime/CGameAreaMemoryManager.hpp"
#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/NGameArea.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_more.hpp"

// The names are guesses.
static const rstl::string skWorldsPath = rstl::string_l("Worlds");
static const rstl::string skUiPath = rstl::string_l("UI");
static const rstl::string skKernelPath = rstl::string_l("Kernel");
static const rstl::string skPakExtension = rstl::string_l(".pak");
static const char* const skPromotedContent = "Promoted_DGRP";

CAreaPakManager::SWorldPakFileEntry::SWorldPakFileEntry(const CObjectId& id, const rstl::string& name,
                                                        const rstl::string& path, NGameArea::ERoomType roomType)
: mId(id)
, mName(name)
, mPath(path)
, mCollection(nullptr)
, mRoomType(roomType)
, mOutOfDate(false)
, mHasPromotedContent(false) {}

CAreaPakManager::SWorldPakFileEntry::SWorldPakFileEntry(CInputStream& in)
: mId(in)
, mName(in)
, mPath(in)
, mCollection(nullptr)
, mRoomType(NGameArea::ERoomType(in.ReadUint16()))
, mOutOfDate(false)
, mHasPromotedContent(in.ReadBool()) {
  in.ReadUint64();
}

CAreaPakManager::SWorldPakLoadRequest::SWorldPakLoadRequest(const rstl::string&) : mCount(1) {}

void CAreaPakManager::SWorldPakLoadRequest::DecrementLoadRequestCount() { --mCount; }

CAreaPakManager::CAreaPakManager() : mCurrentFile(nullptr), mState(kS_FindFiles) {
  mEntries.reserve(50);
  mLoadRequests.reserve(50);
}

CAreaPakManager::~CAreaPakManager() {}

bool CAreaPakManager::DiscoverAreaPaks() {
  const CFileSystemCache* cache = NGameFile::get_file_system_cache();
  switch (mState) {
  case kS_FindFiles: {
    mDirectories.clear();
    mFiles.clear();
    const rstl::vector< rstl::string >& directories = cache->GetDirectories();
    mDirectories.reserve(ulong(directories.size()));
    for (rstl::vector< rstl::string >::const_iterator it = directories.begin(); it != directories.end(); ++it) {
      if (CStringExtras::BeginsWithCaseInsensitive(*it, skWorldsPath)) {
        mDirectories.push_back(*it);
      }
    }
    const rstl::vector< rstl::string >& files = cache->GetFiles();
    mFiles.reserve(ulong(files.size()));
    for (rstl::vector< rstl::string >::const_iterator it = files.begin(); it != files.end(); ++it) {
      if (CStringExtras::EndsWithCaseInsensitive(*it, skPakExtension) &&
          (CStringExtras::BeginsWithCaseInsensitive(*it, skWorldsPath) ||
           CStringExtras::BeginsWithCaseInsensitive(*it, skUiPath) ||
           CStringExtras::BeginsWithCaseInsensitive(*it, skKernelPath))) {
        mFiles.push_back(*it);
      }
    }
    mState = kS_ReadCache;
  }
  // fallthrough
  case kS_ReadCache: {
    if (mEntries.empty()) {
      ReadAreaPakManagerDataCache();
    }
    // Without the entries of files that aren't there, and then without the files that have entries.
    const rstl::vector< SWorldPakFileEntry >::iterator end =
        rstl::remove_if(mEntries.begin(), mEntries.end(), [this](const SWorldPakFileEntry& entry) {
          return rstl::find(mFiles.begin(), mFiles.end(), entry.mPath) == mFiles.end();
        });
    if (end != mEntries.end()) {
      mEntries.erase(end, mEntries.end());
    }
    for (rstl::vector< rstl::string >::iterator it = mFiles.begin(); it != mFiles.end();) {
      bool known = false;
      for (rstl::vector< SWorldPakFileEntry >::const_iterator entry = mEntries.begin(); entry != mEntries.end();
           ++entry) {
        if ((*entry).mPath == *it) {
          known = true;
          break;
        }
      }
      if (known) {
        it = mFiles.erase(it);
      } else {
        ++it;
      }
    }
    mCurrentFile = mFiles.begin();
    mState = kS_LoadNext;
    break;
  }
  case kS_LoadNext:
    if (mCurrentFile != mFiles.end()) {
      mState = kS_Loading;
      gpResourceFactoryImpl->LoadPakFile(*mCurrentFile, CResourceCollectionManager::kRCP_Default);
    } else {
      mState = kS_ReadLists;
    }
    break;
  case kS_Loading:
    if (gpResourceFactoryImpl->CheckAllCollectionsLoaded()) {
      mState = kS_LoadNext;
      ++mCurrentFile;
    }
    break;
  case kS_ReadLists:
    DiscoverWorldPakFileList();
    for (rstl::vector< rstl::string >::const_iterator it = mFiles.begin(); it != mFiles.end(); ++it) {
      gpResourceFactoryImpl->UnloadResourceCollectionByName((*it).data());
    }
    mState = kS_Done;
    break;
  default:
    break;
  }
  return mState == kS_Done;
}

static inline rstl::string GetCacheName() { return rstl::string_l("AreaPakManagerCache") + "NX" + ".bin"; } // a guess

void CAreaPakManager::ReadAreaPakManagerDataCache() {
  ForgetAll();
  const rstl::string path = CFileBasics::GetGameFSPath(GetCacheName());
  if (!CFileBasics::FileExists(path)) {
    return;
  }
  {
    CDiskInStream in(path, 0x1000);
    if (in.ReadUint32() != 5) {
      return;
    }
    const ulong digest = in.ReadUint64();
    if (digest != CBuildMD5(in, -1, CBuildMD5::ICallBack()).digest_u64()) {
      return;
    }
  }
  CDiskInStream in(path, 0x1000);
  in.ReadUint32();
  in.ReadUint64();
  // Files that this game's tools wrote.
  const uint versions = in.ReadUint32();
  const uint types = NAssetTypesList::query_num_asset_type_info_count();
  uint known = 0;
  for (uint i = 0; i < types; ++i) {
    known = known * 0x1000193 + NAssetTypesList::query_asset_type_info_by_index(i)->mVersion;
  }
  if (known != versions) {
    return;
  }
  const int count = in.ReadInt32();
  mEntries.reserve(ulong(long(count)));
  mMetaData.reserve(ulong(long(count)));
  for (int i = 0; i < count; ++i) {
    SWorldPakFileEntry entry(in);
    const rstl::optional_object< NGameArea::SMetaData > metaData = NGameArea::get_meta_data_from_stream(in);
    if (!metaData.valid()) {
      ForgetAll();
      break;
    }
    mEntries.push_back(rstl::move(entry));
    mMetaData.insert_sorted(mEntries.back().mId, *metaData);
  }
}

void CAreaPakManager::DiscoverWorldPakFileList() {
  for (rstl::vector< rstl::string >::const_iterator file = mFiles.begin(); file != mFiles.end(); ++file) {
    const IResourceCollection& collection = *gpResourceFactoryImpl->GetResourceCollectionByName(*file);
    const rstl::vector< IResourceCollection::CNameTagEntry >& names = *collection.GetNameTagTable();
    for (rstl::vector< IResourceCollection::CNameTagEntry >::const_iterator it = names.begin(); it != names.end();
         ++it) {
      if ((*it).GetTag().GetType() != 'ROOM') {
        continue;
      }
      const CObjectId& id = (*it).GetTag().GetId();
      NGameArea::ERoomType roomType = NGameArea::kRT_Room;
      const rstl::optional_object< IResourceCollection::SMetaData > data = collection.GetResourceMetaData(id);
      if (data.valid()) {
        CMemoryInStream in(data->mData, data->mSize);
        const rstl::optional_object< NGameArea::SMetaData > metaData = NGameArea::get_meta_data_from_stream(in);
        if (metaData.valid()) {
          NGameArea::SMetaData* known = mMetaData.find_sorted(id);
          if (known == nullptr) {
            mMetaData.insert_sorted(id, *metaData);
          } else {
            *known = *metaData;
          }
          roomType = metaData->mRoomType;
        }
      }
      rstl::reserve_more(mEntries, 1);
      SWorldPakFileEntry entry(id, (*it).GetName(), *file, roomType);
      entry.mOutOfDate = collection.IsOutOfDate();
      entry.mHasPromotedContent = collection.GetResIdByName(skPromotedContent) != nullptr;
      if (CGameGlobalObjects::HasGameAreaMemoryManager()) {
        CGameGlobalObjects::GameAreaMemoryManager().ClearCachedDataForRoom(entry.mId);
      }
      mEntries.push_back(entry);
    }
  }
}

void CAreaPakManager::RequestLoadWorldPakByResourceId(const CObjectId& id, EIncludeParents parents) {
  if (parents == kIP_No) {
    LoadWorldPakByResourceId_Internal(id);
    return;
  }
  CObjectId room = id;
  while (room != gkInvalidAssetId) {
    LoadWorldPakByResourceId_Internal(room);
    NGameArea::SMetaData metaData;
    room = gpAreaPakManager->GetMetaDataByAreaId(room, metaData) ? metaData.mParentAssetId : gkInvalidAssetId;
  }
}

void CAreaPakManager::LoadWorldPakByResourceId_Internal(const CObjectId& id) {
  for (rstl::vector< SWorldPakFileEntry >::iterator it = mEntries.begin(); it != mEntries.end(); ++it) {
    if ((*it).mId == id) {
      LoadOrReferenceWorldPak(*it);
      return;
    }
  }
}

bool CAreaPakManager::GetMetaDataByAreaId(const CGuid& area, NGameArea::SMetaData& out) const {
  const NGameArea::SMetaData* metaData = mMetaData.find_sorted(area);
  if (metaData == nullptr) {
    return false;
  }
  out = *metaData;
  return true;
}

void CAreaPakManager::RequestUnloadWorldPakByResourceId(const CObjectId& id) {
  for (rstl::vector< SWorldPakFileEntry >::iterator it = mEntries.begin(); it != mEntries.end(); ++it) {
    if ((*it).mId == id) {
      UnloadOrDereferenceWorldPak(*it);
      return;
    }
  }
}

void CAreaPakManager::UnloadOrDereferenceWorldPak(SWorldPakFileEntry& entry) {
  const CStringHashedCase path(entry.mPath);
  SWorldPakLoadRequest* request = mLoadRequests.find_sorted(path);
  if (request != nullptr) {
    request->DecrementLoadRequestCount();
    if (request->mCount == 0) {
      UnloadWorldPak_Internal(entry);
      mLoadRequests.remove_sorted(path);
    } else {
      entry.mCollection = nullptr;
    }
  }
}

bool CAreaPakManager::HasValidWorldPakResourceId(const CObjectId& id) {
  if (id != CObjectId::Invalid()) {
    for (rstl::vector< SWorldPakFileEntry >::const_iterator it = mEntries.begin(); it != mEntries.end(); ++it) {
      if ((*it).mId == id) {
        return !(*it).mOutOfDate;
      }
    }
  }
  return false;
}

void CAreaPakManager::LoadOrReferenceWorldPak(SWorldPakFileEntry& entry) {
  const CStringHashedCase path(entry.mPath);
  SWorldPakLoadRequest* request = mLoadRequests.find_sorted(path);
  if (request == nullptr) {
    mLoadRequests.insert_sorted(path, SWorldPakLoadRequest(entry.mPath));
  } else {
    request->IncrementLoadRequestCount();
  }
  if (entry.mCollection == nullptr) {
    entry.mCollection = gpResourceFactoryImpl->LoadPakFile(entry.mPath, CResourceCollectionManager::kRCP_Default);
  }
}

bool CAreaPakManager::CheckWorldPakFullyLoaded(const CObjectId& id, EIncludeParents parents) {
  if (parents == kIP_No) {
    return CheckWorldPakFullyLoaded_Internal(id);
  }
  CObjectId room = id;
  while (room != gkInvalidAssetId) {
    if (!CheckWorldPakFullyLoaded_Internal(room)) {
      return false;
    }
    NGameArea::SMetaData metaData;
    room = gpAreaPakManager->GetMetaDataByAreaId(room, metaData) ? metaData.mParentAssetId : gkInvalidAssetId;
  }
  return true;
}

bool CAreaPakManager::CheckWorldPakFullyLoaded_Internal(const CObjectId& id) {
  bool found = false;
  for (rstl::vector< SWorldPakFileEntry >::iterator it = mEntries.begin(); it != mEntries.end(); ++it) {
    if ((*it).mId == id) {
      if ((*it).mCollection != nullptr) {
        return (*it).mCollection->CheckLoaded();
      }
      found = true;
    }
  }
  return found;
}

bool CAreaPakManager::HasPromotedContent() const {
  for (rstl::vector< SWorldPakFileEntry >::const_iterator it = mEntries.begin(); it != mEntries.end(); ++it) {
    if ((*it).mHasPromotedContent) {
      return true;
    }
  }
  return false;
}

const CObjectTag* CAreaPakManager::GetPromotedAssetsDependencyGroup(const CObjectId& area) const {
  for (rstl::vector< SWorldPakFileEntry >::const_iterator it = mEntries.begin(); it != mEntries.end(); ++it) {
    if ((*it).mId == area) {
      return (*it).mHasPromotedContent && (*it).mCollection != nullptr
                 ? (*it).mCollection->GetResIdByName(skPromotedContent)
                 : nullptr;
    }
  }
  return nullptr;
}

CObjectId CAreaPakManager::GetResourceIdByNameAndGameType(const char* name, CFourCC gameType) const {
  for (rstl::vector< SWorldPakFileEntry >::const_iterator it = mEntries.begin(); it != mEntries.end(); ++it) {
    if ((*it).mName.compare(name) == 0 && GetGameTypeByRoom((*it).mId) == gameType) {
      return (*it).mId;
    }
  }
  return CObjectId::Invalid();
}

CFourCC CAreaPakManager::GetGameTypeByRoom(const CObjectId& id) const {
  const NGameArea::SMetaData* metaData = mMetaData.find_sorted(id);
  return metaData != nullptr ? CFourCC(metaData->mGameType) : CFourCC('I', 'N', 'V', 'L');
}

CObjectId CAreaPakManager::GetResourceIdByName(const char* name) const {
  for (rstl::vector< SWorldPakFileEntry >::const_iterator it = mEntries.begin(); it != mEntries.end(); ++it) {
    if ((*it).mName.compare(name) == 0) {
      return (*it).mId;
    }
  }
  return CObjectId::Invalid();
}

rstl::string CAreaPakManager::GetWorldNameByResourceId(const CObjectId& id) const {
  for (rstl::vector< SWorldPakFileEntry >::const_iterator it = mEntries.begin(); it != mEntries.end(); ++it) {
    if ((*it).mId == id) {
      return (*it).mName;
    }
  }
  return rstl::string_l("<UNKNOWN>");
}

NGameArea::ERoomType CAreaPakManager::GetRoomTypeByResourceId(const CObjectId& id) const {
  const NGameArea::SMetaData* metaData = mMetaData.find_sorted(id);
  return metaData != nullptr ? metaData->mRoomType : NGameArea::ERoomType(-1);
}

CObjectId CAreaPakManager::GetCommonParentRoomResourceId(const CObjectId& a, const CObjectId& b) const {
  NGameArea::SMetaData metaDataA;
  NGameArea::SMetaData metaDataB;
  if (GetMetaDataByAreaId(a, metaDataA) && GetMetaDataByAreaId(b, metaDataB)) {
    CObjectId room = metaDataA.mParentAssetId;
    while (room != CObjectId::Invalid()) {
      if (IsRoomDescendantOf(b, room)) {
        return room;
      }
      NGameArea::SMetaData metaData;
      room = GetMetaDataByAreaId(room, metaData) ? metaData.mParentAssetId : CObjectId::Invalid();
    }
  }
  return CObjectId::Invalid();
}

bool CAreaPakManager::IsRoomDescendantOf(const CObjectId& id, const CObjectId& ancestor) const {
  NGameArea::SMetaData metaData;
  if (!GetMetaDataByAreaId(id, metaData)) {
    return false;
  }
  return metaData.mParentAssetId == ancestor || IsRoomDescendantOf(metaData.mParentAssetId, ancestor);
}

bool CAreaPakManager::IsRoomImmediateDescendantOf(const CObjectId& id, const CObjectId& parent) const {
  NGameArea::SMetaData metaData;
  return GetMetaDataByAreaId(id, metaData) && metaData.mParentAssetId == parent;
}

void CAreaPakManager::ForceUnloadWorldPaks() {
  for (rstl::vector< SWorldPakFileEntry >::iterator it = mEntries.begin(); it != mEntries.end(); ++it) {
    UnloadWorldPak_Internal(*it);
  }
  mLoadRequests.keys().clear();
  mLoadRequests.values().clear();
}

void CAreaPakManager::UnloadWorldPak_Internal(SWorldPakFileEntry& entry) {
  if (entry.mCollection != nullptr) {
    gpResourceFactoryImpl->UnloadResourceCollection(*entry.mCollection);
    entry.mCollection = nullptr;
  } else {
    gpResourceFactoryImpl->UnloadResourceCollectionByName(entry.mPath.data());
  }
}

void CAreaPakManager::GetAllPakFilesStartingWith(rstl::vector< rstl::string >& paths,
                                                 const rstl::string& start) const {
  paths.clear();
  for (rstl::vector< rstl::string >::const_iterator it = mFiles.begin(); it != mFiles.end(); ++it) {
    if (CStringExtras::BeginsWith(*it, start)) {
      rstl::reserve_more(paths, 1);
      paths.push_back(*it);
    }
  }
}
