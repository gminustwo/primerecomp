#pragma once

#include "rstl/construct.hpp"
#include "rstl/new.hpp"
#include "types.h"

namespace rstl {

// A T or nothing. Those of numbers and enums can be passed in registers.
template < typename T, bool Scalar = __is_scalar(T) >
class optional_object {
public:
  inline optional_object() : mValid(false) {}
  inline optional_object(const T& item) : mValid(true) {
    ::new (static_cast< void* >(mData)) T(item);
  }
  inline optional_object(T&& item) : mValid(true) {
    ::new (static_cast< void* >(mData)) T(static_cast< T&& >(item));
  }
  inline optional_object(const optional_object& other) : mValid(other.mValid) {
    if (mValid) {
      ::new (static_cast< void* >(mData)) T(*other);
    }
  }
  inline optional_object(optional_object&& other) : mValid(other.mValid) {
    if (other.mValid) {
      ::new (static_cast< void* >(mData)) T(static_cast< T&& >(*other));
    }
  }
  inline ~optional_object() {
    if (mValid) {
      (**this).~T();
    }
  }

  inline optional_object& operator=(const optional_object& other) {
    if (this != &other) {
      if (other.mValid) {
        *this = *other;
      } else {
        clear();
      }
    }
    return *this;
  }
  inline optional_object& operator=(const T& item) {
    if (mValid) {
      **this = item;
    } else {
      ::new (static_cast< void* >(mData)) T(item);
      mValid = true;
    }
    return *this;
  }

  inline optional_object& operator=(T&& item) {
    clear();
    mValid = true;
    ::new (static_cast< void* >(mData)) T(static_cast< T&& >(item));
    return *this;
  }

  // As the game has them for a few types.
  inline void assign(const T& item) {
    if (mValid) {
      **this = item;
    } else {
      ::new (static_cast< void* >(mData)) T(item);
      mValid = true;
    }
  }
  inline void assign(T&& item) {
    if (mValid) {
      **this = static_cast< T&& >(item);
    } else {
      ::new (static_cast< void* >(mData)) T(static_cast< T&& >(item));
      mValid = true;
    }
  }

  template < typename... Args >
  void emplace(Args&&... args) {
    if (mValid) {
      (**this).~T();
    }
    mValid = true;
    construct(&**this, static_cast< Args&& >(args)...);
  }

  inline bool valid() const { return mValid; }
  inline T& operator*() { return *reinterpret_cast< T* >(mData); }
  inline const T& operator*() const { return *reinterpret_cast< const T* >(mData); }
  inline T* operator->() { return &**this; }
  inline const T* operator->() const { return &**this; }
  inline void clear() {
    if (mValid) {
      mValid = false; // before the object goes, as in control_emplace's destroy_data
      (**this).~T();
    }
  }

private:
  // Aligned to 4 whatever it holds (the game has tokens at such places), and its size is a multiple of 4 as well: a
  // scene's query has the flag of its two bytes of CDrawFilter 4 bytes after them.
  alignas(4) char mData[(sizeof(T) + 3) & ~3ul];
  bool mValid;
};

template < typename T >
class optional_object< T, true > {
public:
  inline optional_object() : mValid(false) {}
  inline optional_object(const T& item) : mItem(item), mValid(true) {}

  inline bool valid() const { return mValid; }
  inline T& operator*() { return mItem; }
  inline const T& operator*() const { return mItem; }
  inline void clear() { mValid = false; }

private:
  T mItem;
  bool mValid;
};

} // namespace rstl
