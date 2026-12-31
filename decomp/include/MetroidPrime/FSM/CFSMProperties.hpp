#pragma once

#include "Kyoto/Streams/CInputStream.hpp"
#include "rstl/owned_memory.hpp"
#include "types.h"

typedef rstl::shared_owned_memory_allocator< rstl::rmemory_allocator > SLdrAllocator;

// What the state machine editor attached to a state, a trigger or a function: one of the SLdrFSMEditor... structures.
struct SLdrFSMEditorData {
  inline explicit SLdrFSMEditorData(uint type) : mType(type) {}
  virtual ~SLdrFSMEditorData() {}

  uint mType;
};

// Passed to every function of a state machine, which asks for the structure it expects.
class CFSMProperties {
public:
  CFSMProperties(SLdrFSMEditorData* data);

  uint GetDataTypeCRC32() const;
  bool IsDataType(uint type) const;
  const SLdrFSMEditorData* GetData(uint type) const;

  // What GetData does; always inlined. The name is a guess.
  inline const SLdrFSMEditorData* Find(uint type) const {
    return mData != nullptr && mData->mType == type ? mData : nullptr;
  }

private:
  SLdrFSMEditorData* mData;
};
CHECK_SIZEOF(CFSMProperties, 0x8);
