#pragma once

#include "Kyoto/CObjectTag.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class IResourceReader;

// Where resources come from. The table is that of CPakFile, the only one there is.
class IResourceCollection {
public:
  // The name of one resource. The fields' names are guesses.
  class CNameTagEntry {
  public:
    inline CNameTagEntry(CInputStream& in) : mTag(in), mName(in) {}

    inline const CObjectTag& GetTag() const { return mTag; }
    inline const rstl::string& GetName() const { return mName; }

  private:
    CObjectTag mTag;
    rstl::string mName;
  };
  CHECK_SIZEOF(CNameTagEntry, 0x48);

  // What the loader of a resource wants to know before it reads any of it; the name is a guess.
  struct SMetaData {
    const uchar* mData;
    uint mSize;
  };

  virtual ~IResourceCollection() {}
  // Null when there is nothing of that name.
  virtual const CObjectTag* GetResIdByName(const char* name) const = 0;
  virtual const char* GetResNameById(const CObjectId& id) const = 0;
  // Belongs to who asks; null when it isn't here.
  virtual IResourceReader* GetReaderForResource(const CObjectId& id) const = 0;
  virtual bool HasResource(const CObjectId& id) const = 0;
  virtual ulong GetResourceSize(const CObjectId& id) const = 0;
  virtual rstl::optional_object< SMetaData > GetResourceMetaData(const CObjectId& id) const = 0;
  // Goes on with loading what tells what is in it; whether that is done.
  virtual bool CheckLoaded() = 0;
  virtual bool IsLoaded() const = 0;
  virtual bool IsOutOfDate() const = 0;
  virtual const rstl::vector< CNameTagEntry >* GetNameTagTable() const = 0;
  virtual const rstl::string& GetCollectionName() const = 0;
  // Four letters as a number, "----" when it isn't here.
  virtual uint GetTypeById(const CObjectId& id) const = 0;
};
