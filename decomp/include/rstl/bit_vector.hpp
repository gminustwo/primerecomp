#pragma once

#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/construct.hpp"
#include "types.h"

namespace rstl {

// Bits in the words of another container, which has to begin where the bits are counted.
template < typename Container >
class bit_vector {
  typedef typename Container::value_type word;
  static const ulong kBits = sizeof(word) * 8;

public:
  struct const_iterator {
    inline const_iterator(const word* words, ulong index) : mWords(words), mIndex(index) {}

    const word* mWords;
    ulong mIndex;
  };
  struct iterator : public const_iterator {
    inline iterator(word* words, ulong index) : const_iterator(words, index), mNcWords(words) {}

    word* mNcWords;
  };

  inline bit_vector() : mSize(0) {}
  template < typename Alloc >
  inline explicit bit_vector(const Alloc& alloc) : mSize(0), mWords(alloc) {}
  inline bit_vector(ulong count, bool value) : mSize(0) {
    const ulong words = (count + kBits - 1) / kBits;
    mWords.resize_uninitialized(int(words));
    CBasics::FastMemSet(mWords.data(), value ? 0xff : 0, words * sizeof(word));
    mSize = int(count);
  }

  inline explicit bit_vector(CInputStream& in) : mSize(in.ReadInt32()), mWords(in) {}
  bit_vector(const bit_vector&) = default;
  inline bit_vector(bit_vector&& other) : mSize(other.mSize), mWords(rstl::move(other.mWords)) {
    other.mSize = 0;
  }
  bit_vector& operator=(const bit_vector&) = default;
  inline bit_vector& operator=(bit_vector&& other) {
    mSize = other.mSize;
    mWords = rstl::move(other.mWords);
    other.mSize = 0;
    return *this;
  }

  inline void PutTo(COutputStream& out) const {
    out.WriteInt32(mSize);
    mWords.PutTo(out);
  }

  inline ulong size() const { return ulong(long(mSize)); }
  inline iterator begin() { return iterator(mWords.data(), 0); }
  inline iterator end() { return iterator(mWords.data(), size()); }
  inline bool operator[](ulong i) const { return ((mWords.data()[i / kBits] >> (i % kBits)) & 1) != 0; }
  inline bool operator==(const bit_vector& other) const {
    if (mSize != other.mSize || mWords.size() != other.mWords.size()) {
      return false;
    }
    const word* at = mWords.data();
    const word* const end = at + mWords.size();
    for (const word* it = other.mWords.data(); at != end && *at == *it; ++at) {
      ++it;
    }
    return at == end;
  }

  inline void set(ulong i, bool value) {
    const word bit = word(1u << (i % kBits));
    if (value) {
      mWords.data()[i / kBits] |= bit;
    } else {
      mWords.data()[i / kBits] &= ~bit;
    }
  }
  inline void resize(ulong count, bool value) {
    if (count != size()) {
      if (size() < count) {
        insert(end(), count - size(), value);
      } else {
        mSize = int(count);
        mWords.data()[count / kBits] &= ~(~0u << (count % kBits));
      }
    }
  }
  // Of all words, whatever bits of the last one count. The name is a guess.
  inline void fill(bool value) {
    for (auto it = mWords.begin(); it != mWords.end(); ++it) {
      *it = value ? word(~0u) : word(0);
    }
  }
  inline void clear() {
    mSize = 0;
    mWords.clear();
  }
  inline void reserve(ulong count) { mWords.reserve((count + kBits - 1) / kBits); }
  inline void push_back(bool value) {
    if (ulong(long(mSize)) % kBits == 0) {
      mWords.push_back(0);
    }
    set(ulong(long(mSize++)), value);
  }
  void insert(iterator at, ulong count, bool value);
  void make_room(ulong pos, ulong count);

  // Whether a word has any bit at all. The name is a guess.
  inline bool any() const {
    for (auto it = mWords.begin(); it != mWords.end(); ++it) {
      if (*it != 0) {
        return true;
      }
    }
    return false;
  }
  inline const Container& words() const { return mWords; } // the name is a guess
  inline Container& words() { return mWords; }

private:
  int mSize; // in bits
  Container mWords;
};

template < typename Container >
void bit_vector< Container >::make_room(ulong pos, ulong count) {
  mWords.resize_uninitialized(int((size() + count + kBits - 1) / kBits));
  if (mSize > 0) {
    for (ulong i = size(); i >= pos + 1; --i) {
      set(i - 1 + count, (*this)[i - 1]);
    }
  }
  mSize += int(count);
}

template < typename Container >
void bit_vector< Container >::insert(iterator at, ulong count, bool value) {
  ulong index = at.mIndex;
  make_room(index, count);
  if (index + count == size()) {
    // At the end: the rest of the word it begins in, then whole words.
    const ulong shift = index % kBits;
    if (shift != 0) {
      const ulong first = kBits - shift < count ? kBits - shift : count;
      const uint mask = ~(~0u << first) << shift;
      if (value) {
        mWords.data()[index / kBits] |= mask;
      } else {
        mWords.data()[index / kBits] &= ~mask;
      }
      index += first;
      count -= first;
    }
    CBasics::FastMemSet(mWords.data() + index / kBits, value ? 0xff : 0,
                        (count + kBits - 1) / kBits * sizeof(word));
  } else {
    for (; count != 0; --count, ++index) {
      set(index, value);
    }
  }
}

} // namespace rstl
