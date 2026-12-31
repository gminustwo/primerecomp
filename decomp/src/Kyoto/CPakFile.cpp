#include "Kyoto/CPakFile.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CFileBasics.hpp"
#include "Kyoto/CPakFileReader.hpp"
#include "Kyoto/FileSystem/CFileSystemRequest.hpp"
#include "Kyoto/NAssetTypesList.hpp"
#include "Kyoto/NNameTagEntry.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "rstl/algorithm.hpp"

namespace {

struct SIdCompare {
  template < typename T >
  inline bool operator()(const T& entry, const CObjectId& id) const {
    return static_cast< const CGuid& >(entry.mId) < static_cast< const CGuid& >(id);
  }
  template < typename T >
  inline bool operator()(const CObjectId& id, const T& entry) const {
    return static_cast< const CGuid& >(id) < static_cast< const CGuid& >(entry.mId);
  }
};

struct SOffsetCompare {
  inline bool operator()(const CPakFile::SAssetDirectoryEntry& a, const CPakFile::SAssetDirectoryEntry& b) const {
    return a.mOffset < b.mOffset;
  }
};

inline uchar* AllocBuffer(size_t size, const CGameFile& file) {
  return static_cast< uchar* >(CMemory::Alloc(size, IAllocator::EHint(2), IAllocator::EScope(1),
                                              size_t(long(file.GetReadAlignment())), "NA", "uint8"));
}

} // namespace

CPakFile::SAssetDirectoryEntry::SAssetDirectoryEntry(CInputStream& in)
: mType(in)
, mId(CGuid(in))
, mVersion(in.ReadUint32())
, mOtherVersion(in.ReadUint32())
, mOffset(in.ReadUint64())
, mSize(in.ReadUint64())
, mCompressedSize(in.ReadUint64()) {}

CPakFile::SMetaDataOffsetEntry::SMetaDataOffsetEntry(CInputStream& in) : mId(CGuid(in)), mOffset(in.ReadUint32()) {}

void CPakFile::ReadAssetDirectoryEntry(CInputStream& in, SAssetDirectoryEntry& entry, uint version) {
  switch (version) {
  case 1:
    entry.mType = CFourCC(in.ReadUint32());
    entry.mId = CObjectId(CGuid(in));
    entry.mOffset = in.ReadUint64();
    entry.mSize = in.ReadUint64();
    entry.mVersion = 0;
    entry.mOtherVersion = 0;
    entry.mCompressedSize = entry.mSize;
    break;
  case 2:
    entry.mType = CFourCC(in.ReadUint32());
    entry.mId = CObjectId(CGuid(in));
    entry.mVersion = in.ReadUint32();
    entry.mOffset = in.ReadUint64();
    entry.mSize = in.ReadUint64();
    entry.mOtherVersion = entry.mVersion;
    entry.mCompressedSize = entry.mSize;
    break;
  case 3:
    entry = SAssetDirectoryEntry(in);
    break;
  }
}

CPakFile::CPakFile(const rstl::string& path)
: mPath(path)
, mFile(CFileBasics::GetInputFile(path, IAllocator::EHint(0)))
, mState(kS_None)
, mTableOfContentsSize(0)
, mVersion(0)
, mMetaDataTable(nullptr)
, mMetaData(nullptr)
, mOutOfDate(false) {
  StartPreload();
}

void CPakFile::StartPreload() {
  mState = kS_Header;
  mHeader.reset(AllocBuffer(kHeaderSize, *mFile));
  mRequest = mFile->AsyncRead(mHeader.get(), kHeaderSize, IFileBase::kSO_Set, 0, IFileBase::EPriority(1));
}

CPakFile::~CPakFile() { mRequest = rstl::ncrc_ptr< CFileSystemRequest >(); }

const CObjectTag* CPakFile::GetResIdByName(const char* name) const {
  return NNameTagEntry::get_res_id_by_name(mNameTags, name);
}

const char* CPakFile::GetResNameById(const CObjectId& id) const {
  return NNameTagEntry::get_res_name_by_id(mNameTags, id);
}

IResourceReader* CPakFile::GetReaderForResource(const CObjectId& id) const {
  if (mState != kS_Loaded) {
    return nullptr;
  }
  const SAssetDirectoryEntry* entry = FindAssetDirForId(id);
  if (entry == nullptr) {
    return nullptr;
  }
  const uchar* metaData = nullptr;
  ulong metaDataSize = 0;
  if (mMetaDataTable != nullptr) {
    const SMetaDataOffsetEntry* offset = FindMetaDataForId(id);
    if (offset != nullptr) {
      const uint* data = reinterpret_cast< const uint* >(mMetaData + offset->mOffset);
      metaDataSize = *data;
      metaData = reinterpret_cast< const uchar* >(data + 1);
    }
  }
  return new CPakFileReader(mFile->GetFileName(), entry->mOffset, entry->mSize, entry->mCompressedSize,
                            IFileBase::EPriority(1), metaData, metaDataSize);
}

const CPakFile::SAssetDirectoryEntry* CPakFile::FindAssetDirForId(const CObjectId& id) const {
  const SAssetDirectoryEntry* const end = mEntries.end();
  const SAssetDirectoryEntry* entry = rstl::binary_find(mEntries.begin(), end, id, SIdCompare());
  return entry != end ? entry : nullptr;
}

rstl::optional_object< IResourceCollection::SMetaData > CPakFile::GetResourceMetaData(const CObjectId& id) const {
  if (mMetaDataTable != nullptr) {
    const SMetaDataOffsetEntry* offset = FindMetaDataForId(id);
    if (offset != nullptr) {
      const uint* data = reinterpret_cast< const uint* >(mMetaData + offset->mOffset);
      SMetaData metaData;
      metaData.mData = reinterpret_cast< const uchar* >(data + 1);
      metaData.mSize = *data;
      return metaData;
    }
  }
  return rstl::optional_object< SMetaData >();
}

bool CPakFile::HasResource(const CObjectId& id) const {
  return mState == kS_Loaded && FindAssetDirForId(id) != nullptr;
}

ulong CPakFile::GetResourceSize(const CObjectId& id) const {
  const SAssetDirectoryEntry* entry = FindAssetDirForId(id);
  return entry != nullptr ? entry->mSize : 0;
}

const CPakFile::SMetaDataOffsetEntry* CPakFile::FindMetaDataForId(const CObjectId& id) const {
  const SMetaDataOffsetEntry* const end = mMetaDataTable->end();
  const SMetaDataOffsetEntry* entry = rstl::binary_find(mMetaDataTable->begin(), end, id, SIdCompare());
  return entry != end ? entry : nullptr;
}

uint CPakFile::GetTypeById(const CObjectId& id) const {
  const SAssetDirectoryEntry* entry = FindAssetDirForId(id);
  return entry != nullptr ? __builtin_bswap32(entry->mType.GetValue()) : '----';
}

bool CPakFile::CheckLoaded() {
  switch (mState) {
  case kS_Header:
    if (mRequest->IsComplete()) {
      mRequest = rstl::ncrc_ptr< CFileSystemRequest >();
      CMemoryInStream in(mHeader.get(), kHeaderSize);
      const CFormDescriptor form(in);
      if (CFourCC::PeekFourCC(in) == CFourCC('R', 'F', 'R', 'M')) {
        const CFormDescriptor contents(in);
        if (contents.GetType() == CFourCC('T', 'O', 'C', 'C')) {
          mTableOfContentsSize = contents.GetSize();
          mVersion = contents.GetVersion();
          mTableOfContents.reset(AllocBuffer(contents.GetSize(), *mFile));
          const size_t position = in.GetReadPosition();
          if (mTableOfContentsSize < kHeaderSize - position) {
            in.Get(mTableOfContents.get(), contents.GetSize(), CInputStream::kRA_Advance);
            SetupTableOfContents();
          } else {
            mRequest = mFile->AsyncRead(mTableOfContents.get(), contents.GetSize(), IFileBase::kSO_Set,
                                        long(position), IFileBase::EPriority(1));
          }
          mState = kS_TableOfContents;
        }
      }
      mHeader.reset();
    }
    break;
  case kS_TableOfContents:
    if (mRequest.get() != nullptr) {
      if (mRequest->IsComplete()) {
        mRequest = rstl::ncrc_ptr< CFileSystemRequest >();
        SetupTableOfContents();
      }
      if (mRequest.get() != nullptr) {
        break;
      }
    }
    mState = kS_Versions;
    return false;
  case kS_Versions:
    CheckAssetVersions();
    mState = kS_Loaded;
    break;
  case kS_Loaded:
    return true;
  default:
    break;
  }
  if (mState == kS_Loaded) {
    mFile->Close();
  }
  return false;
}

void CPakFile::SetupTableOfContents() {
  CMemoryInStream in(mTableOfContents.get(), mTableOfContentsSize);
  while (in.GetReadPosition() < mTableOfContentsSize) {
    const CChunkDescriptor chunk(in);
    const size_t start = in.GetReadPosition();
    switch (__builtin_bswap32(chunk.GetType().GetValue())) {
    case 'ADIR':
      if (mVersion == 3) {
        const uint* table = reinterpret_cast< const uint* >(mTableOfContents.get() + start);
        mEntries = rstl::memory_array< const SAssetDirectoryEntry >(
            reinterpret_cast< const SAssetDirectoryEntry* >(table + 1), long(ulong(*table)));
      } else {
        mOldEntries.clear();
        const uint count = in.ReadUint32();
        mOldEntries.resize_uninitialized(count);
        for (int i = 0; i < mOldEntries.size(); ++i) {
          ReadAssetDirectoryEntry(in, mOldEntries[i], mVersion);
        }
        mEntries = rstl::memory_array< const SAssetDirectoryEntry >(mOldEntries.data(), mOldEntries.size());
      }
      break;
    case 'META':
      mMetaData = mTableOfContents.get() + start;
      mMetaDataTable = reinterpret_cast< const SMetaDataTable* >(mMetaData);
      break;
    case 'STRG':
      NNameTagEntry::load_and_sort_nametags(mNameTags, in);
      break;
    }
    in.SkipAhead(start + chunk.GetSize() - in.GetReadPosition());
  }
}

void CPakFile::CheckAssetVersions() {
  for (const SAssetDirectoryEntry* entry = mEntries.begin(); entry != mEntries.end(); ++entry) {
    uint version;
    if (mVersion < 2) {
      uchar header[sizeof(CFormDescriptor)];
      mFile->Seek(IFileBase::kSO_Set, long(entry->mOffset));
      mFile->Read(header, sizeof(header));
      CMemoryInStream in(header, sizeof(header), CMemoryInStream::kOS_NotOwned);
      version = CFormDescriptor(in).GetVersion();
    } else {
      version = entry->mVersion;
    }
    const uint type = __builtin_bswap32(entry->mType.GetValue());
    if (NAssetTypesList::query_asset_type_info_by_type(type)->mVersion != version) {
      mOutOfDate = true;
      return;
    }
  }
}

bool CPakFile::IsLoaded() const { return mState == kS_Loaded; }
const rstl::vector< IResourceCollection::CNameTagEntry >* CPakFile::GetNameTagTable() const { return &mNameTags; }
const rstl::string& CPakFile::GetCollectionName() const { return mPath; }

void CPakFile::GetAssetEntriesSortedByOffset(TSortedEntries& entries) const {
  entries = TSortedEntries(mEntries.begin(), mEntries.end(), rstl::tracked_allocator< IAllocator::ECategory(22), IAllocator::EHint(0), 8 >());
  rstl::sort(entries.begin(), entries.end(), SOffsetCompare());
}

bool CPakFile::IsOutOfDate() const { return mOutOfDate; }
