#include "MetroidPrime/CGamePreloadIOWin.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Basics/CFilePath.hpp"
#include "Kyoto/Basics/CStringExtras.hpp"
#include "Kyoto/CDependencyGroup.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/FileSystem/CFileSystemCache.hpp"
#include "Kyoto/FileSystem/NGameFile.hpp"
#include "Kyoto/Graphics/CGraphicsThreadProxy.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/IResourceCollection.hpp"
#include "MetroidPrime/CArchitectureMessage.hpp"
#include "MetroidPrime/CDependencyGroupManager.hpp"
#include "MetroidPrime/CGameAreaMemoryManager.hpp"
#include "MetroidPrime/CGameAssetAllocator.hpp"
#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/CGameMemoryManager.hpp"
#include "MetroidPrime/NArchMsg.hpp"
#include "rstl/growable_reserved_vector.hpp"

// The names of the constants are guesses.
static const CFourCC skNoGame('----');
static const rstl::string skGroupName = rstl::string_l("PreloadResources_DGRP");
static const rstl::string skDirectory = rstl::string_l("Preload/");
static const rstl::string skExtension = rstl::string_l(".pak");

CGamePreloadIOWin* CGamePreloadIOWin::spInstance;

CGamePreloadIOWin::CGamePreloadIOWin()
: CIOWin(rstl::string_l("GamePreloadIOWin"))
, mGameType(skNoGame)
, mState(kS_FindFiles)
, mGameTypeChanged(false)
, mShutdown(false) {
  spInstance = this;
  DiscoverPreloadPakFiles();
}

rstl::string CGamePreloadIOWin::GetIOWinName() { return rstl::string_l("GamePreloadIOWin"); }

// "Preload/NAME.pak" is for every game, "Preload/GAME/NAME.pak" for one.
void CGamePreloadIOWin::DiscoverPreloadPakFiles() {
  rstl::growable_reserved_vector< rstl::string, 10 > paths;
  if (const CFileSystemCache* const cache = NGameFile::get_file_system_cache()) {
    const rstl::string game = mGameType == skNoGame ? rstl::string()
                                                    : rstl::string(reinterpret_cast< const char* >(&mGameType), 4);
    for (const rstl::string& file : cache->GetFiles()) {
      if (!CStringExtras::BeginsWithCaseInsensitive(file, skDirectory) || !CStringExtras::EndsWith(file, skExtension)) {
        continue;
      }
      const CFilePath path(file.data(), CFilePath::EPathFlags(0));
      if (path.GetSegments().size() < 3 || path.GetSegments()[1] == game) {
        paths.reserve(paths.size() + 1);
        paths.push_back(file);
      }
    }
  }
  mFiles.clear();
  mFiles.reserve(paths.size());
  for (const rstl::string& path : paths) {
    mFiles.push_back(
        gpResourceFactoryImpl->LoadPakFile(path, CResourceCollectionManager::EResourceCollectionPriority(3)));
  }
  mState = kS_LoadFiles;
}

CGamePreloadIOWin::~CGamePreloadIOWin() { spInstance = nullptr; }

CGamePreloadIOWin* CGamePreloadIOWin::Instance() { return spInstance; }

bool CGamePreloadIOWin::ArePreloadsLoaded() { return spInstance == nullptr || spInstance->UpdateLoading(); }

bool CGamePreloadIOWin::UpdateLoading() {
  switch (mState) {
  case kS_Unload:
    mGameTypeChanged = false;
    mGroups.clear();
    for (const IResourceCollection* const file : mFiles) {
      gpResourceFactoryImpl->UnloadResourceCollection(*file);
    }
    mFiles.clear();
    mState = kS_ReleaseAreas;
    break;
  case kS_ReleaseAreas:
    CAudioManager::ForceStopAllSoundsForShutdown();
    CGraphicsThreadProxy::TickMainThreadMaintenance();
    if (CGameGlobalObjects::GameAreaMemoryManager().ClearCachedDataAndReleaseAllocators()) {
      mState = kS_WaitForMemory;
    }
    break;
  case kS_WaitForMemory: {
    CGameAssetAllocator* const allocator =
        CGameGlobalObjects::GameMemoryManager().GlobalAssetAllocator(NGameMemoryManager::kMT_Preload);
    if (allocator != nullptr) {
      allocator->Think(0.f);
      if (allocator->HasAllocations()) {
        break;
      }
    }
    mState = kS_FindFiles;
    break;
  }
  case kS_FindFiles:
    DiscoverPreloadPakFiles();
    break;
  case kS_LoadFiles: {
    bool loaded = true;
    for (IResourceCollection* const file : mFiles) {
      loaded &= file->CheckLoaded();
    }
    if (loaded) {
      DiscoverDepGroups();
    }
    break;
  }
  case kS_LoadResources: {
    bool loaded = true;
    for (const rstl::ncrc_ptr< CDependencyGroupManager >& group : mGroups.values()) {
      loaded &= group->ResourceLimitedLockAndLoadAll(*gpResourceStore, 20);
    }
    if (loaded) {
      mState = kS_Loaded;
    }
    break;
  }
  default:
    break;
  }
  return mState == kS_Loaded;
}

CIOWin::EMessageResult CGamePreloadIOWin::OnMessage(const CArchitectureMessage& message, CArchitectureQueue&,
                                                    CIOWinUtils&) {
  switch (message.GetType()) {
  case kAM_PrepareForShutdown:
    mShutdown = true;
    mGroups.clear();
    return kMR_Normal;
  case kAM_GameTypeSelected: {
    const CFourCC type = NArchMsg::GetParm_GameTypeSelected(message);
    mGameTypeChanged = mGameType != type;
    mState = mGameTypeChanged ? kS_Unload : kS_FindFiles;
    mGameType = type;
    break;
  }
  case kAM_FrameBegin:
    if (mShutdown) {
      return kMR_RemoveIOWin;
    }
    UpdateLoading();
    break;
  default:
    break;
  }
  return kMR_Normal;
}

void CGamePreloadIOWin::DiscoverDepGroups() {
  rstl::key_value_vector< CObjectId, rstl::ncrc_ptr< CDependencyGroupManager > > groups;
  groups.reserve(mFiles.size());
  for (const IResourceCollection* const file : mFiles) {
    for (const IResourceCollection::CNameTagEntry& entry : *file->GetNameTagTable()) {
      if (entry.GetTag().GetType() != CDependencyGroup::ResType() || entry.GetName() != skGroupName) {
        continue;
      }
      const CObjectId& id = entry.GetTag().GetId();
      // What is there already stays loaded.
      if (const rstl::ncrc_ptr< CDependencyGroupManager >* const group = mGroups.find_sorted(id)) {
        groups.reserve(groups.size() + 1);
        groups.insert_sorted(id, *group);
      } else {
        const CObjectTag tag(entry.GetTag().GetType(), id, CObjectId::Invalid(),
                             CGameGlobalObjects::GameMemoryManager().GlobalAssetAllocator(
                                 NGameMemoryManager::kMT_Preload));
        const rstl::ncrc_ptr< CDependencyGroupManager > made =
            rstl::make_ncrc_ptr< CDependencyGroupManager >(gpResourceStore->GetObj(tag));
        groups.reserve(groups.size() + 1);
        groups.insert_sorted(id, made);
      }
    }
  }
  rstl::swap(groups, mGroups);
  mState = kS_LoadResources;
}
