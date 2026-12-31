#pragma once

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/construct.hpp"
#include "rstl/new.hpp"
#include "types.h"

namespace rstl {

enum ERV_DefaultConstructAll { kRV_DefaultConstructAll };

// A vector with room for N built in. The size comes first.
template < typename T, int N >
class reserved_vector {
public:
  typedef T value_type;
  typedef T* iterator;
  typedef const T* const_iterator;

  // What needs no destructor is left as it is.
  template < typename U, int M, bool Trivial >
  struct helper {
    static void destroy_all(reserved_vector& items) {
      for (int i = 0; i < items.mSize; ++i) {
        items.data()[i].~U();
      }
    }
  };
  template < typename U, int M >
  struct helper< U, M, true > {
    static inline void destroy_all(reserved_vector&) {}
  };

  inline reserved_vector() : mSize(0) {}
  explicit reserved_vector(ERV_DefaultConstructAll) : mSize(N) {
    for (int i = 0; i < N; ++i) {
      ::new (static_cast< void* >(data() + i)) T();
    }
  }
  inline explicit reserved_vector(int count) : mSize(count) {
    for (int i = 0; i < count; ++i) {
      ::new (static_cast< void* >(data() + i)) T();
    }
  }
  inline reserved_vector(int count, const T& value) : mSize(count) {
    for (int i = 0; i < count; ++i) {
      ::new (static_cast< void* >(data() + i)) T(value);
    }
  }
  inline reserved_vector(const T* first, const T* last) : mSize(int(last - first)) {
    T* to = data();
    for (; first != last; ++first, ++to) {
      ::new (static_cast< void* >(to)) T(*first);
    }
  }
  explicit reserved_vector(CInputStream& in) : mSize(in.ReadInt32()) {
    for (int i = 0; i < mSize; ++i) {
      T item = in.Get< T >();
      ::new (static_cast< void* >(data() + i)) T(static_cast< T&& >(item));
    }
  }
  inline reserved_vector(const reserved_vector& other) : mSize(other.mSize) {
    for (int i = 0; i < mSize; ++i) {
      ::new (static_cast< void* >(data() + i)) T(other[i]);
    }
  }
  // Empties the other one, as the game's does.
  inline reserved_vector(reserved_vector&& other) : mSize(other.mSize) {
    uninitialized_move_n(other.data(), ulong(long(mSize)), data());
    other.clear();
  }
  inline ~reserved_vector() { helper< T, N, __is_trivially_destructible(T) >::destroy_all(*this); }
  inline reserved_vector& operator=(const reserved_vector& other) {
    if (this != &other) {
      clear();
      for (int i = 0; i < other.mSize; ++i) {
        ::new (static_cast< void* >(data() + i)) T(other[i]);
      }
      mSize = other.mSize;
    }
    return *this;
  }
  inline reserved_vector& operator=(reserved_vector&& other) {
    if (this != &other) {
      for (int i = 0; i < mSize; ++i) {
        data()[i].~T();
      }
      mSize = other.mSize;
      uninitialized_move_n(other.data(), ulong(long(mSize)), data());
      other.clear();
    }
    return *this;
  }

  inline int size() const { return mSize; }
  inline bool empty() const { return mSize == 0; }
  static inline int capacity() { return N; }
  inline T* data() { return reinterpret_cast< T* >(mData); }
  inline const T* data() const { return reinterpret_cast< const T* >(mData); }
  inline T& operator[](ulong i) { return data()[i]; }
  inline const T& operator[](ulong i) const { return data()[i]; }
  inline T& back() { return data()[mSize - 1]; }
  inline iterator begin() { return data(); }
  inline iterator end() { return data() + mSize; }
  inline const_iterator begin() const { return data(); }
  inline const_iterator end() const { return data() + mSize; }

  inline void push_back(const T& item) {
    ::new (static_cast< void* >(data() + mSize)) T(item);
    ++mSize;
  }
  // Adds what a stream holds: a count, then the items.
  void push_back(CInputStream& in) {
    for (int count = in.ReadInt32(); count > 0; --count) {
      push_back(in.Get< T >());
    }
  }
  template < typename... Args >
  inline void emplace_back(Args&&... args) {
    ::new (static_cast< void* >(data() + mSize)) T(static_cast< Args&& >(args)...);
    ++mSize;
  }
  inline void pop_back() {
    --mSize;
    data()[mSize].~T();
  }
  iterator insert(iterator at, const T& item) {
    iterator last = end();
    if (at < data() || at > last) {
      return last;
    }
    for (; last != at; --last) {
      ::new (static_cast< void* >(last)) T(last[-1]);
      last[-1].~T();
    }
    ::new (static_cast< void* >(at)) T(item);
    ++mSize;
    return at;
  }
  template < typename It >
  inline void insert(iterator at, It first, It last) {
    const long index = at - data();
    if (at < data() || first == last || index > mSize) {
      return;
    }
    const long count = last - first;
    for (long i = mSize - 1; i >= index; --i) {
      ::new (static_cast< void* >(data() + i + count)) T(data()[i]);
      data()[i].~T();
    }
    for (T* out = data() + index; first != last; ++first, ++out) {
      ::new (static_cast< void* >(out)) T(*first);
    }
    mSize += int(count);
  }
  inline iterator erase(iterator first, iterator last) {
    for (iterator it = first; it != last; ++it) {
      it->~T();
    }
    int index = int(first - data());
    for (iterator it = last; it != end(); ++it, ++index) {
      ::new (static_cast< void* >(data() + index)) T(rstl::move(*it));
      it->~T();
    }
    mSize = index;
    return first;
  }
  inline void clear() {
    helper< T, N, __is_trivially_destructible(T) >::destroy_all(*this);
    mSize = 0;
  }
  inline void resize(ulong count) {
    const ulong had = ulong(long(mSize));
    if (had == count) {
      return;
    }
    for (ulong i = count; i < had; ++i) {
      data()[i].~T();
    }
    for (ulong i = had; i < count; ++i) {
      ::new (static_cast< void* >(data() + i)) T();
    }
    mSize = int(count);
  }
  void resize(ulong count, const T& value) {
    const ulong had = ulong(long(mSize));
    if (had == count) {
      return;
    }
    if (had > count) {
      for (ulong i = count; i != had; ++i) {
        data()[i].~T();
      }
    } else {
      T* out = data() + had;
      for (ulong i = 0, more = count - had; i != more; ++i, ++out) {
        ::new (static_cast< void* >(out)) T(value);
      }
    }
    mSize = int(count);
  }
  // The room is built in: the game still works out how much it needs.
  inline void reserve(ulong) {}
  // Leaves new items as they are.
  inline void resize_pod_uninitialized(ulong count) { mSize = int(count); }
  inline void resize_uninitialized(int count) { mSize = count; } // the same; the name is a guess

  void PutTo(COutputStream& out) const {
    out.WriteInt32(mSize);
    for (const T& item : *this) {
      coutput_stream_helper(item, out);
    }
  }

private:
  int mSize;
  alignas(T) char mData[N * sizeof(T)];
};

} // namespace rstl
