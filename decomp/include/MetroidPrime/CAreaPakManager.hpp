#pragma once

#include "Kyoto/CFourCC.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "MetroidPrime/SGameAreaHeader.hpp"
#include "MetroidPrime/SMetaData.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class IResourceCollection;

struct SStringHashedCaseCompareByHash {
  inline bool operator()(const CStringHashedCase& a, const CStringHashedCase& b) const {
    return a.GetHash() < b.GetHash();
  }
};

// The files of the worlds, and what they say of each room. The names of the fields are guesses.
class CAreaPakManager {
public:
  enum EIncludeParents { kIP_No, kIP_Yes }; // a guess

  // One room and the file it is in.
  struct SWorldPakFileEntry {
    SWorldPakFileEntry(const CObjectId& id, const rstl::string& name, const rstl::string& path,
                       NGameArea::ERoomType roomType);
    SWorldPakFileEntry(CInputStream& in);

    CObjectId mId;
    rstl::string mName;
    rstl::string mPath;
    IResourceCollection* mCollection; // while it is loaded
    NGameArea::ERoomType mRoomType;
    bool mOutOfDate;
    bool mHasPromotedContent;
  };
  CHECK_SIZEOF(SWorldPakFileEntry, 0x50);

  // How many want a file to be loaded.
  struct SWorldPakLoadRequest {
    SWorldPakLoadRequest(const rstl::string& path);
    inline void IncrementLoadRequestCount() { ++mCount; } // the name is a guess
    void DecrementLoadRequestCount();

    int mCount;
  };
  CHECK_SIZEOF(SWorldPakLoadRequest, 0x4);

  CAreaPakManager();
  ~CAreaPakManager();

  // Goes on with looking at all files; whether that is done.
  bool DiscoverAreaPaks();
  void RequestLoadWorldPakByResourceId(const CObjectId& id, EIncludeParents parents);
  bool GetMetaDataByAreaId(const CGuid& area, NGameArea::SMetaData& out) const; // false when it isn't known
  void RequestUnloadWorldPakByResourceId(const CObjectId& id);
  bool HasValidWorldPakResourceId(const CObjectId& id);
  bool CheckWorldPakFullyLoaded(const CObjectId& id, EIncludeParents parents);
  bool HasPromotedContent() const;
  // The list of what the area's promoted content is; null when it has none.
  const CObjectTag* GetPromotedAssetsDependencyGroup(const CObjectId& area) const;
  CObjectId GetResourceIdByNameAndGameType(const char* name, CFourCC gameType) const;
  CFourCC GetGameTypeByRoom(const CObjectId& id) const;
  CObjectId GetResourceIdByName(const char* name) const;
  rstl::string GetWorldNameByResourceId(const CObjectId& id) const;
  NGameArea::ERoomType GetRoomTypeByResourceId(const CObjectId& id) const;
  CObjectId GetCommonParentRoomResourceId(const CObjectId& a, const CObjectId& b) const;
  bool IsRoomDescendantOf(const CObjectId& id, const CObjectId& ancestor) const;
  bool IsRoomImmediateDescendantOf(const CObjectId& id, const CObjectId& parent) const;
  void ForceUnloadWorldPaks();
  void GetAllPakFilesStartingWith(rstl::vector< rstl::string >& paths, const rstl::string& start) const;

private:
  enum EState { kS_FindFiles, kS_ReadCache, kS_LoadNext, kS_Loading, kS_ReadLists, kS_Done };

  void ReadAreaPakManagerDataCache();
  void DiscoverWorldPakFileList();
  void LoadWorldPakByResourceId_Internal(const CObjectId& id);
  void UnloadOrDereferenceWorldPak(SWorldPakFileEntry& entry);
  void LoadOrReferenceWorldPak(SWorldPakFileEntry& entry);
  bool CheckWorldPakFullyLoaded_Internal(const CObjectId& id);
  void UnloadWorldPak_Internal(SWorldPakFileEntry& entry);
  inline void ForgetAll() {
    mEntries.clear();
    mMetaData.keys().clear();
    mMetaData.values().clear();
  }

  rstl::vector< SWorldPakFileEntry > mEntries;
  rstl::vector< rstl::string > mDirectories;
  rstl::vector< rstl::string > mFiles; // later only those that no entry is of yet
  rstl::vector< rstl::string >::iterator mCurrentFile;
  rstl::key_value_vector< CGuid, NGameArea::SMetaData > mMetaData;
  EState mState;
  rstl::key_value_vector< CStringHashedCase, SWorldPakLoadRequest, SStringHashedCaseCompareByHash > mLoadRequests;
};
CHECK_SIZEOF(CAreaPakManager, 0x90);

extern CAreaPakManager* gpAreaPakManager;
