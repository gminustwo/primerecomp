#pragma once

#include "Kyoto/Alloc/CAllocatorBase.hpp"
#include "Kyoto/Alloc/CAllocatorHelper.hpp"
#include "Kyoto/Alloc/CFrameAllocator.hpp"
#include "Kyoto/Alloc/IAllocatorInterfaces.hpp"
#include "types.h"

// Two stacks that grow toward each other in one block.
class CAllocatorStack : public CAllocatorBase, public IAllocatorFrame, public IAllocatorEnumerate {
public:
  CAllocatorStack(void* memory, size_t len);
  ~CAllocatorStack() override;

  bool HasAllocations() const;
  size_t GetUsableSize() const;

  void* Alloc(size_t len, size_t align, EHint hint, EScope scope, SDebugInfo* info) override;
  bool Free(void* ptr) override;
  bool Contains(const void* ptr) const override;
  size_t GetSize(const void* ptr) const override;
  void* Resize(const void* ptr, size_t len, EPosition position) override;
  bool ReleaseAll() override;
  bool QueryInterface(EInterfaceId id, void** out) override;

  bool ContainsLower(const void* ptr) const override;
  void* GetTopLower() const override;
  void* GetBottomLower() const override;
  size_t GetCountLower() const override;
  bool ContainsUpper(const void* ptr) const override;
  void* GetTopUpper() const override;
  void* GetBottomUpper() const override;
  size_t GetCountUpper() const override;

  void SetNoLeak(const void* ptr) const override;
  void ClrNoLeak(const void* ptr) const override;
  bool GetNoLeak(const void* ptr) const override;
  SAllocInfo GetAllocInfo(const void* ptr) const override;
  int EnumAllocations(FEnumCallback callback, const void* context, bool) const override;

private:
  // In front of each allocation.
  struct SBlock {
    enum EFlag {
      kFree = 1, // but an allocation after it is still there
      kEnd = 2,  // no block that way
      kFlags = kFree | kEnd,
    };

    inline void* GetMemory() { return this + 1; }
    inline const void* GetMemory() const { return this + 1; }
    inline bool IsFree() const { return (mLink & kFree) != 0; }
    inline bool IsEnd() const { return (mLink & kEnd) != 0; }
    inline uint GetDistance() const { return mLink & ~uint(kFlags); }
    // The block allocated before this one, null for the first one.
    inline SBlock* PreviousLower() const {
      return IsEnd() ? nullptr
                     : reinterpret_cast< SBlock* >(reinterpret_cast< size_t >(this) - GetDistance());
    }
    inline SBlock* PreviousUpper() const { return IsEnd() ? nullptr : After(); }
    inline SBlock* After() const {
      return reinterpret_cast< SBlock* >(reinterpret_cast< size_t >(this) + mSize + sizeof(SBlock));
    }
    // The one allocated after this one; what the alignment left free between them says where it is.
    inline const SBlock* NextLower() const {
      const SBlock* after = After();
      return after->IsEnd() ? reinterpret_cast< const SBlock* >(reinterpret_cast< size_t >(this) +
                                                                after->GetDistance())
                            : after;
    }

    uint mLink; // flags, and how far from here to the block before (at the upper end: after) this one
    uint mSize; // at the upper end up to the block before it
  };

  static inline SBlock* GetBlock(void* ptr) { return static_cast< SBlock* >(ptr) - 1; }
  static inline const SBlock* GetBlock(const void* ptr) {
    return static_cast< const SBlock* >(ptr) - 1;
  }
  static inline SBlock* LinkLower(void* ptr, size_t len, SBlock* before);
  static inline SBlock* LinkUpper(void* ptr, size_t len, SBlock* before);

  void* AllocUpper(size_t len, size_t align, SDebugInfo* info);
  void* AllocLower(size_t len, size_t align, SDebugInfo* info);
  bool FreeLower(void* ptr);
  bool FreeUpper(void* ptr);
  bool IsHeadLower(const void* ptr) const;
  void* ResizeHeadLower(size_t len);
  bool IsHeadUpper(const void* ptr) const;
  void* ResizeHeadUpper(size_t len);

  CFrameAllocator mFrame;
  SBlock* mHeadLower; // the newest block at each end
  SBlock* mHeadUpper;
  ulong mCountLower;
  ulong mCountUpper;
};
CHECK_SIZEOF(CAllocatorStack, 0x60);

class CAllocatorStackHelper : public CAllocatorHelper {
public:
  CAllocatorStackHelper();

  void Alloc(size_t len, size_t align, uint hint, uint type) override;
};
CHECK_SIZEOF(CAllocatorStackHelper, 0x18);
