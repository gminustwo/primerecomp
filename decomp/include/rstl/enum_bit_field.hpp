#pragma once

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "types.h"

namespace rstl {

// A set of an enum's values, one bit each. All is the mask of every bit in use, or the last bit.
template < typename E, typename T, E Last >
class enum_bit_field {
public:
  inline enum_bit_field() : mBits(0) {}
  inline enum_bit_field(E bit) : mBits(T(1 << int(bit))) {}
  inline explicit enum_bit_field(T bits) : mBits(bits) {}
  inline explicit enum_bit_field(CInputStream& in) : mBits(in.Get< T >()) {}
  inline void PutTo(COutputStream& out) const { coutput_stream_helper(mBits, out); }
  inline T GetBits() const { return mBits; }
  inline bool Has(E bit) const { return (mBits >> static_cast< int >(bit)) & 1; }
  inline void Set(E bit, bool on) { mBits = T((mBits & ~(T(1) << int(bit))) | (T(on) << int(bit))); }

private:
  T mBits;
};

// The same for more values than one number has bits. Its words are looked up by the value's lower six
// bits for the bit and the rest for the word.
template < typename E, typename T, E Last >
class enum_bit_field< E, T[], Last > {
public:
  static const int kWords = (int(Last) + 8 * int(sizeof(T)) - 1) / (8 * int(sizeof(T)));

  inline enum_bit_field() : mBits() {}
  inline explicit enum_bit_field(E bit) : mBits() { Set(bit); }
  inline explicit enum_bit_field(CInputStream& in) : mBits() {
    for (int i = 0; i < kWords; ++i) {
      mBits[i] = in.Get< T >();
    }
  }
  inline void PutTo(COutputStream& out) const {
    for (int i = 0; i < kWords; ++i) {
      coutput_stream_helper(mBits[i], out);
    }
  }

  inline T GetWord(int i) const { return mBits[i]; }
  inline bool Has(E bit) const { return (mBits[Word(bit)] >> (int(bit) % kBits)) & 1; }
  inline void Add(const enum_bit_field& other) {
    for (int i = 0; i < kWords; ++i) {
      mBits[i] |= other.mBits[i];
    }
  }
  inline void Keep(const enum_bit_field& other) {
    for (int i = 0; i < kWords; ++i) {
      mBits[i] &= other.mBits[i];
    }
  }
  inline void Remove(const enum_bit_field& other) {
    for (int i = 0; i < kWords; ++i) {
      mBits[i] &= ~other.mBits[i];
    }
  }
  inline void Set(E bit) { mBits[Word(bit)] |= T(1) << (int(bit) % kBits); }
  inline void SetAll() { // even bits that aren't in use
    for (int i = 0; i < kWords; ++i) {
      mBits[i] = ~T(0);
    }
  }
  inline bool IsEmpty() const {
    for (int i = 0; i < kWords; ++i) {
      if (mBits[i] != 0) {
        return false;
      }
    }
    return true;
  }
  inline bool HasAny(const enum_bit_field& other) const {
    for (int i = 0; i < kWords; ++i) {
      if ((mBits[i] & other.mBits[i]) != 0) {
        return true;
      }
    }
    return false;
  }
  inline bool operator==(const enum_bit_field& other) const {
    for (int i = 0; i < kWords; ++i) {
      if (mBits[i] != other.mBits[i]) {
        return false;
      }
    }
    return true;
  }
  // Whether all of other's are in it.
  inline bool HasAll(const enum_bit_field& other) const {
    for (int i = 0; i < kWords; ++i) {
      if ((mBits[i] & other.mBits[i]) != other.mBits[i]) {
        return false;
      }
    }
    return true;
  }

private:
  static const int kBits = 8 * sizeof(T);
  static inline ulong Word(E bit) { return ulong(long(bit)) / kBits; }

  T mBits[kWords];
};

} // namespace rstl
