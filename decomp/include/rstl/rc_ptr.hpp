#pragma once

#include "rstl/construct.hpp"
#include "rstl/new.hpp"
#include "types.h"

namespace rstl {
namespace rc_ptr_private {

// The counter behind an rc_ptr. The functions' names are the game's, those of the fields guesses.
class rc_ptr_control_block_base {
public:
  // Gives the object up, if it doesn't live inside the block: whether it did.
  virtual bool release() = 0;
  // When nobody is left: the object and the block go.
  virtual void destroy() = 0;
  virtual ~rc_ptr_control_block_base() {}

  inline void AddRef() { __atomic_fetch_add(&mRefCount, 1, __ATOMIC_ACQ_REL); }
  inline int GetRefCount() const { return mRefCount; }
  inline int DropRef() { return __atomic_sub_fetch(&mRefCount, 1, __ATOMIC_ACQ_REL); }

protected:
  inline constexpr explicit rc_ptr_control_block_base(int count) : mRefCount(count) {}

private:
  int mRefCount;
};
CHECK_SIZEOF(rc_ptr_control_block_base, 0x10);

// What every empty rc_ptr counts on.
class rc_ptr_control_block_null : public rc_ptr_control_block_base {
public:
  inline constexpr rc_ptr_control_block_null() : rc_ptr_control_block_base(0xffffff) {}

  bool release() override;
  void destroy() override;
};
extern rc_ptr_control_block_null sNull;

// For an object that came from new.
template < typename T >
class rc_ptr_default_control_block : public rc_ptr_control_block_base {
public:
  inline rc_ptr_default_control_block(int count, T* ptr)
  : rc_ptr_control_block_base(count), mPtr(ptr) {}
  ~rc_ptr_default_control_block() override { delete mPtr; }

  bool release() override {
    mPtr = nullptr;
    return true;
  }
  void destroy() override { delete this; }

private:
  T* mPtr;
};

// With the object inside. It is destroyed through a pointer: when T has a virtual destructor the
// call goes through its table, except for classes the game marks final.
template < typename T >
class rc_ptr_emplace_control_block : public rc_ptr_control_block_base {
public:
  template < typename... Args >
  inline rc_ptr_emplace_control_block(int count, Args&&... args)
  : rc_ptr_control_block_base(count), mObject(rstl::forward< Args >(args)...) {}
  ~rc_ptr_emplace_control_block() override { get_object()->~T(); }

  bool release() override { return false; }
  void destroy() override { delete this; }

  inline T* get_object() { return &mObject; }

private:
  union {
    T mObject;
  };
};

// With the object inside, in memory from an allocator the block keeps. Destroyed as above.
template < typename T, typename Alloc >
class rc_ptr_allocator_control_block : public rc_ptr_control_block_base {
public:
  template < typename... Args >
  rc_ptr_allocator_control_block(int count, Alloc&& alloc, Args&&... args)
  : rc_ptr_control_block_base(count)
  , mAlloc(rstl::move(alloc))
  , mObject(rstl::forward< Args >(args)...) {}
  ~rc_ptr_allocator_control_block() override { get_object()->~T(); }

  bool release() override { return false; }
  void destroy() override {
    Alloc alloc(rstl::move(mAlloc));
    this->~rc_ptr_allocator_control_block();
    alloc.deallocate(this);
  }

  inline T* get_object() { return &mObject; }

private:
  Alloc mAlloc; // not a base: the object starts at 0x10 also when it only needs to be at a multiple of 4
  union {
    T mObject;
  };
};

// With an array of plain values after it, in memory from an allocator.
template < typename T, typename Alloc >
class rc_ptr_allocator_array_pod_control_block : public rc_ptr_control_block_base, private Alloc {
public:
  inline rc_ptr_allocator_array_pod_control_block(int count, Alloc&& alloc)
  : rc_ptr_control_block_base(count), Alloc(rstl::move(alloc)) {}

  bool release() override { return false; }
  void destroy() override {
    Alloc alloc(rstl::move(static_cast< Alloc& >(*this)));
    this->~rc_ptr_allocator_array_pod_control_block();
    alloc.deallocate(this);
  }

  inline T* get_array() { return reinterpret_cast< T* >(this + 1); }
};

// For an object that a function takes back, with the block in memory from an allocator.
template < typename T, typename Alloc, typename Delete, Delete Function >
class rc_ptr_custom_delete_control_block : public rc_ptr_control_block_base, private Alloc {
public:
  inline rc_ptr_custom_delete_control_block(int count, Alloc&& alloc, T* ptr)
  : rc_ptr_control_block_base(count), Alloc(rstl::move(alloc)), mPtr(ptr) {}
  ~rc_ptr_custom_delete_control_block() override {
    if (mPtr != nullptr) {
      Function(mPtr);
      mPtr = nullptr;
    }
  }

  bool release() override {
    mPtr = nullptr;
    return true;
  }
  void destroy() override {
    Alloc alloc(rstl::move(static_cast< Alloc& >(*this)));
    this->~rc_ptr_custom_delete_control_block();
    alloc.deallocate(this);
  }

private:
  T* mPtr;
};

} // namespace rc_ptr_private

// The game's shared pointer: the object and its counter, both always set together.
template < typename T >
class rc_ptr {
public:
  inline rc_ptr() : mPtr(nullptr), mControl(&rc_ptr_private::sNull) { mControl->AddRef(); }
  inline explicit rc_ptr(T* ptr) : mPtr(ptr) {
    if (ptr != nullptr) {
      mControl = NEW rc_ptr_private::rc_ptr_default_control_block< T >(1, ptr);
    } else {
      mControl = &rc_ptr_private::sNull;
      mControl->AddRef();
    }
  }
  // Takes over a count the block already has.
  inline rc_ptr(T* ptr, rc_ptr_private::rc_ptr_control_block_base* control)
  : mPtr(ptr), mControl(control) {}
  inline rc_ptr(const rc_ptr& other) : mPtr(other.mPtr), mControl(other.mControl) {
    mControl->AddRef();
  }
  inline rc_ptr(rc_ptr&& other) : mPtr(other.mPtr), mControl(other.mControl) { other.set_null(); }
  template < typename U >
  inline rc_ptr(const rc_ptr< U >& other) : mPtr(other.mPtr), mControl(other.mControl) {
    mControl->AddRef();
  }
  template < typename U >
  inline rc_ptr(rc_ptr< U >&& other) : mPtr(other.mPtr), mControl(other.mControl) {
    other.set_null();
  }
  // Another view of what other points to, on the same count.
  template < typename U >
  inline rc_ptr(const rc_ptr< U >& other, T* ptr) : mPtr(ptr), mControl(other.mControl) {
    mControl->AddRef();
  }
  inline ~rc_ptr() { drop(); }

  inline rc_ptr& operator=(const rc_ptr& other) {
    if (mPtr != other.mPtr) {
      drop();
      mPtr = other.mPtr;
      mControl = other.mControl;
      mControl->AddRef();
    }
    return *this;
  }
  inline rc_ptr& operator=(rc_ptr&& other) {
    if (mPtr != other.mPtr) {
      drop();
      mPtr = other.mPtr;
      mControl = other.mControl;
      other.set_null();
    }
    return *this;
  }

  template < typename U >
  inline rc_ptr& operator=(rc_ptr< U >&& other) {
    if (mPtr != other.mPtr) {
      drop();
      mPtr = other.mPtr;
      mControl = other.mControl;
      other.set_null();
    }
    return *this;
  }
  inline int GetRefCount() const { return mControl->GetRefCount(); }
  inline T* get() const { return mPtr; }
  inline T* operator->() const { return mPtr; }
  inline T& operator*() const { return *mPtr; }
  inline explicit operator bool() const { return mPtr != nullptr; }
  void MakeNull() {
    drop();
    set_null();
  }
  inline void reset() { MakeNull(); }
  inline void reset(T* ptr) {
    if (mPtr != ptr) {
      drop();
      mPtr = ptr;
      if (ptr != nullptr) {
        mControl = NEW rc_ptr_private::rc_ptr_default_control_block< T >(1, ptr);
      } else {
        mControl = &rc_ptr_private::sNull;
        mControl->AddRef();
      }
    }
  }
  // The object, when nobody else has it and it can be without its count; null otherwise.
  inline T* release() {
    if (mControl->GetRefCount() > 1 || !mControl->release()) {
      return nullptr;
    }
    T* const ptr = mPtr;
    mControl->destroy();
    set_null();
    return ptr;
  }
  inline bool unique() const { return mControl->GetRefCount() == 1; }
  inline bool operator==(const rc_ptr& other) const { return mPtr == other.mPtr; }
  inline bool operator!=(const rc_ptr& other) const { return mPtr != other.mPtr; }

protected:
  inline void drop() {
    if (mControl->DropRef() <= 0) {
      mControl->destroy();
    }
  }
  inline void set_null() {
    mPtr = nullptr;
    mControl = &rc_ptr_private::sNull;
    mControl->AddRef();
  }

  T* mPtr;
  rc_ptr_private::rc_ptr_control_block_base* mControl;

  template < typename U >
  friend class rc_ptr;
};

template < typename T, typename U >
inline rc_ptr< T > static_pointer_cast(const rc_ptr< U >& other) {
  return rc_ptr< T >(other, static_cast< T* >(other.get()));
}

// The name is a guess.
template < typename T, typename Alloc >
inline rc_ptr< T > allocate_rc_pod_array(Alloc&& alloc, ulong count) {
  typedef rc_ptr_private::rc_ptr_allocator_array_pod_control_block< T, Alloc > TBlock;
  uchar* memory;
  alloc.allocate(memory, count * sizeof(T) + sizeof(TBlock));
  TBlock* const block = ::new (static_cast< void* >(memory)) TBlock(1, rstl::move(alloc));
  return rc_ptr< T >(block->get_array(), block);
}

} // namespace rstl

#include "rstl/ncrc_ptr.hpp"
