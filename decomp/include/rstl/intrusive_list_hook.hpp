#pragma once

#include "types.h"

namespace rstl {

// What an object needs to be in a list without a node of its own. An object that can be in several lists has several.
template < typename T, int Tag, bool B >
struct intrusive_list_hook {
  typedef T value_type;

  inline intrusive_list_hook() : mPrev(nullptr), mNext(nullptr) {}

  T* mPrev; // the names are guesses
  T* mNext;
};

// Tells a list which of its objects' hooks is the list's.
template < typename T, typename Hook, Hook T::*Member >
struct intrusive_member_hook_accessor {
  typedef T value_type;
  static inline Hook& get(T& item) { return item.*Member; }
  static inline const Hook& get(const T& item) { return item.*Member; }
};

// For objects that derive from their hook.
template < typename Hook >
struct intrusive_inheritance_hook_accessor {
  typedef typename Hook::value_type value_type;
  static inline Hook& get(value_type& item) { return item; }
  static inline const Hook& get(const value_type& item) { return item; }
};

} // namespace rstl
