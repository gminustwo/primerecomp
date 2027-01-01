#pragma once

#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/CFourCC.hpp"
#include "Kyoto/FileSystem/CGameFile.hpp"
#include "Kyoto/IResourceCollection.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// A file with many resources in it, and a table of them at its start. The names of the fields are guesses.
class CPakFile final : public IResourceCollection {
public:
  // One resource, as the newest files have it: the table is used where it is.
#pragma pack(push, 4)
  struct SAssetDirectoryEntry {
    SAssetDirectoryEntry() = default;
    SAssetDirectoryEntry(CInputStream& in);

    CFourCC mType;
    CObjectId mId;
    uint mVersion;
    uint mOtherVersion;
    ulong mOffset;
    ulong mSize;
    ulong mCompressedSize; // in the file
  };
#pragma pack(pop)
  CHECK_SIZEOF(SAssetDirectoryEntry, 0x34);

  // Where the metadata of one resource is.
  struct SMetaDataOffsetEntry {
    SMetaDataOffsetEntry(CInputStream& in);

    CObjectId mId;
    uint mOffset;
  };
  CHECK_SIZEOF(SMetaDataOffsetEntry, 0x14);

  typedef rstl::vector< SAssetDirectoryEntry, rstl::tracked_allocator< IAllocator::ECategory(22), IAllocator::EHint(0), 8 > >
      TSortedEntries;

  CPakFile(const rstl::string& path);
  ~CPakFile() override;
  const CObjectTag* GetResIdByName(const char* name) const override;
  const char* GetResNameById(const CObjectId& id) const override;
  IResourceReader* GetReaderForResource(const CObjectId& id) const override;
  bool HasResource(const CObjectId& id) const override;
  ulong GetResourceSize(const CObjectId& id) const override;
  rstl::optional_object< SMetaData > GetResourceMetaData(const CObjectId& id) const override;
  bool CheckLoaded() override;
  bool IsLoaded() const override;
  bool IsOutOfDate() const override;
  const rstl::vector< CNameTagEntry >* GetNameTagTable() const override;
  const rstl::string& GetCollectionName() const override;
  uint GetTypeById(const CObjectId& id) const override;

  static void ReadAssetDirectoryEntry(CInputStream& in, SAssetDirectoryEntry& entry, uint version);
  void GetAssetEntriesSortedByOffset(TSortedEntries& entries) const;

private:
  enum EState { kS_None, kS_Header, kS_TableOfContents, kS_Versions, kS_Loaded };
  enum { kHeaderSize = 0x400 };

  // At the start of the metadata; the offsets are from there.
  struct SMetaDataTable {
    uint mCount;

    inline const SMetaDataOffsetEntry* begin() const { return reinterpret_cast< const SMetaDataOffsetEntry* >(this + 1); }
    inline const SMetaDataOffsetEntry* end() const { return begin() + mCount; }
  };

  void StartPreload();
  const SAssetDirectoryEntry* FindAssetDirForId(const CObjectId& id) const;
  const SMetaDataOffsetEntry* FindMetaDataForId(const CObjectId& id) const;
  void SetupTableOfContents();
  void CheckAssetVersions();

  rstl::string mPath;
  rstl::single_ptr< CGameFile > mFile;
  EState mState;
  rstl::single_ptr< uchar > mHeader;
  rstl::single_ptr< uchar > mTableOfContents;
  ulong mTableOfContentsSize;
  uint mVersion;
  rstl::ncrc_ptr< CFileSystemRequest > mRequest;
  rstl::memory_array< const SAssetDirectoryEntry > mEntries;
  rstl::vector< SAssetDirectoryEntry > mOldEntries; // of older files, converted
  const SMetaDataTable* mMetaDataTable;
  const uchar* mMetaData;
  rstl::vector< CNameTagEntry > mNameTags;
  bool mOutOfDate;
};
CHECK_SIZEOF(CPakFile, 0xa8);
