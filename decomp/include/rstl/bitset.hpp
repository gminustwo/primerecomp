#pragma once

#include "Kyoto/Basics/CBasics.hpp"
#include "types.h"

namespace rstl {

// N bits in words of 32.
template < int N >
class bitset {
public:
  static const int skWords = (N + 31) / 32;

  inline bitset() : mWords() {}

  static inline int size() { return N; }
  inline bool test(uint i) const { return ((mWords[i / 32] >> (i % 32)) & 1) != 0; }
  inline bool operator[](uint i) const { return test(i); }
  inline void set(uint i) { mWords[i / 32] |= 1u << (i % 32); }
  inline void reset(uint i) { mWords[i / 32] &= ~(1u << (i % 32)); }
  inline void set(uint i, bool value) {
    if (value) {
      set(i);
    } else {
      reset(i);
    }
  }
  inline void set_all() {
    for (int i = 0; i < N / 32; ++i) {
      mWords[i] = 0xffffffff;
    }
    if (N % 32 != 0) {
      mWords[N / 32] = (1u << (N % 32)) - 1;
    }
  }
  inline void clear() {
    for (int i = 0; i < skWords; ++i) {
      mWords[i] = 0;
    }
  }
  inline uint count() const {
    uint sum = 0;
    for (int i = 0; i < skWords; ++i) {
      sum += CountWord(mWords[i]);
    }
    return sum;
  }
  inline bool any() const {
    for (int i = 0; i < skWords; ++i) {
      if (mWords[i] != 0) {
        return true;
      }
    }
    return false;
  }

  inline bitset& operator|=(const bitset& other) {
    for (int i = 0; i < skWords; ++i) {
      mWords[i] |= other.mWords[i];
    }
    return *this;
  }
  inline bitset& operator&=(const bitset& other) {
    for (int i = 0; i < skWords; ++i) {
      mWords[i] &= other.mWords[i];
    }
    return *this;
  }
  inline bitset operator~() const {
    bitset result;
    for (int i = 0; i < skWords; ++i) {
      result.mWords[i] = ~mWords[i];
    }
    if (N % 32 != 0) {
      result.mWords[N / 32] &= (1u << (N % 32)) - 1;
    }
    return result;
  }
  inline bool operator==(const bitset& other) const {
    for (int i = 0; i < skWords; ++i) {
      if (mWords[i] != other.mWords[i]) {
        return false;
      }
    }
    return true;
  }

  inline uint* words() { return mWords; }
  inline const uint* words() const { return mWords; }

private:
  static inline uint CountWord(uint v) {
    v -= (v >> 1) & 0x55555555;
    v = (v & 0x33333333) + ((v >> 2) & 0x33333333);
    return (((v + (v >> 4)) & 0x0f0f0f0f) * 0x01010101) >> 24;
  }

  uint mWords[skWords];
};
CHECK_SIZEOF(bitset<255>, 0x20);

} // namespace rstl
