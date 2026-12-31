#pragma once

#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/CObjectId.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// What an object is, which one, who asked for it, and where its memory comes from.
class CObjectTag {
public:
  inline CObjectTag()
  : mType(uint(-1)), mId(gkInvalidAssetId), mRequester(CObjectId::Invalid()), mAllocator(nullptr) {}
  inline CObjectTag(uint type, const CObjectId& id, const CObjectId& requester,
                    IAllocator* allocator)
  : mType(type), mId(id), mRequester(requester), mAllocator(allocator) {}
  CObjectTag(CInputStream& in);

  static const CObjectTag& Invalid();
  static const char* Type2Text(uint type);
  static uint Text2Type(const char* text);
  static uint NormType(uint type);
  static bool ValidateType(uint type);
  static const char* Id2Text(void* buf, size_t len, const CObjectId& id);

  // The tag an allocation was made for, kept in its debug info.
  static const uint& GetType(const IAllocator::SDebugInfo& info);
  static uint& Type(IAllocator::SDebugInfo& info);
  static const CObjectId& GetId(const IAllocator::SDebugInfo& info);
  static CObjectId& Id(IAllocator::SDebugInfo& info);

  void PutTo(COutputStream& out) const;

  inline uint GetType() const { return mType; }
  inline const uint& GetTypeRef() const { return mType; } // a guess
  inline const CObjectId& GetId() const { return mId; }
  inline const CObjectId& GetRequester() const { return mRequester; }
  inline IAllocator* GetAllocator() const { return mAllocator; }
  // Where its memory comes from doesn't matter.
  inline bool operator==(const CObjectTag& other) const {
    return mType == other.mType && mId == other.mId && mRequester == other.mRequester;
  }

private:
  friend class CMemory;

  uint mType;
  CObjectId mId;
  CObjectId mRequester; // the object that loads this one
  IAllocator* mAllocator;
};
CHECK_SIZEOF(CObjectTag, 0x30);

extern const CObjectTag gkInvalidCObjectTag; // what Invalid returns
