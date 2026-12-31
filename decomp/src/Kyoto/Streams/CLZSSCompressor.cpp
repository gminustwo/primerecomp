#include "Kyoto/Streams/CLZSSCompressor.hpp"

extern "C" void* memset(void* dest, int value, size_t len);

namespace {

// Where the units of the window are, listed by what they hold: the newest first.
template < int kNodes >
class CDictionary {
public:
  inline CDictionary() {
    mFree = 0;
    for (int i = 0; i < kNodes; ++i) {
      mNodes[i].mNext = i + 1;
      mNodes[i].mPrevious = -1;
    }
    mNodes[kNodes - 1].mNext = -1;
    memset(mNewest, 0xff, sizeof(mNewest) + sizeof(mOldest));
  }

  inline int GetNewest(uint hash) const { return mNewest[hash]; }
  inline int GetNext(int node) const { return mNodes[node].mNext; }
  inline uint GetPosition(int node) const { return mNodes[node].mPosition; }

  inline void RemoveOldest(uint hash) {
    const int node = mOldest[hash];
    if (node == -1) {
      return;
    }
    const int previous = mNodes[node].mPrevious;
    if (previous == -1) {
      mNewest[hash] = -1;
    } else {
      mNodes[previous].mNext = -1;
    }
    mOldest[hash] = previous;
    mNodes[node].mNext = mFree;
    mFree = node;
  }

  inline void Add(uint hash, uint position) {
    const int node = mFree;
    mFree = mNodes[node].mNext;
    // The game doesn't ask, and without a newest one writes before the first node, where nothing of use is.
    if (mNewest[hash] != -1) {
      mNodes[mNewest[hash]].mPrevious = node;
    }
    mNodes[node].mNext = mNewest[hash];
    mNodes[node].mPrevious = -1;
    mNodes[node].mPosition = position;
    mNewest[hash] = node;
    if (mOldest[hash] == -1) {
      mOldest[hash] = node;
    }
  }

private:
  struct SNode {
    int mNext;
    int mPrevious;
    uint mPosition;
  };

  SNode mNodes[kNodes];
  int mFree;
  int mNewest[0x2000];
  int mOldest[0x2000];
};

inline uint Hash(uchar unit) { return unit; }
inline uint Hash(ushort unit) { return (unit & 0x1fff) ^ (unit >> 13); }
inline uint Hash(uint unit) { return ((unit ^ (unit >> 13)) & 0x1fff) ^ (unit >> 20); }

template < typename T, uint kMinLength, bool kThreeBytes >
inline bool Compress(const uchar* src, uint srcLen, uint destLen, uchar* dest, uint& compressedLen) {
  const uint kWindow = kThreeBytes ? 0xffff : 0xfff;
  const uint kMaxLength = kMinLength + (kThreeBytes ? 0xff : 0xf);

  CDictionary< kWindow + 1 > dictionary;
  compressedLen = 1;
  const T* const units = reinterpret_cast< const T* >(src);
  const uchar* const end = src + srcLen;
  uchar* flagsAt = dest++;
  uint window = 0;
  uint flags = 0;
  uint flagCount = 0;

  while (src < end) {
    const T* const here = reinterpret_cast< const T* >(src);
    const uint position = uint((src - reinterpret_cast< const uchar* >(units)) / sizeof(T));
    const uint remaining = uint((srcLen - (src - reinterpret_cast< const uchar* >(units))) / sizeof(T));
    const T* const windowStart = here - window;
    uint bestLength = 0;
    uint bestStart = 0;
    for (int node = dictionary.GetNewest(Hash(*here)); node != -1; node = dictionary.GetNext(node)) {
      const uint start = dictionary.GetPosition(node) + (window - position);
      uint length = 0;
      for (; length < kMaxLength; ++length) {
        const uint at = start + length;
        const T& unit = at > window && at < window + remaining ? here[at - window] : windowStart[at];
        if (unit != here[length]) {
          break;
        }
      }
      if (length > bestLength) {
        bestLength = length;
        bestStart = start;
        if (length == kMaxLength) {
          break;
        }
      }
    }

    if (remaining >= kMinLength && bestLength >= kMinLength) {
      // The game's own mistake: with three bytes a repeat, one too few is asked for.
      if (compressedLen + 2 >= destLen) {
        return false;
      }
      const uint length = remaining < bestLength ? remaining : bestLength;
      for (uint i = 0; i < length; ++i) {
        const uint at = position + i;
        if (at >= kWindow) {
          dictionary.RemoveOldest(Hash(units[at - kWindow]));
        }
        dictionary.Add(Hash(units[at]), at);
      }
      const uint distance = window - bestStart;
      if (kThreeBytes) {
        *dest++ = uchar(length - kMinLength);
        ++compressedLen;
        *dest++ = uchar(distance >> 8);
        ++compressedLen;
        *dest++ = uchar(distance);
        ++compressedLen;
      } else {
        *dest++ = uchar((distance >> 8 & 0xf) | (length - kMinLength) << 4);
        ++compressedLen;
        *dest++ = uchar(distance);
        ++compressedLen;
      }
      src += length * sizeof(T);
      window = window + length < kWindow ? window + length : kWindow;
      flags |= 1;
    } else {
      if (compressedLen + uint(sizeof(T)) >= destLen) {
        return false;
      }
      if (position >= kWindow) {
        dictionary.RemoveOldest(Hash(units[position - kWindow]));
      }
      dictionary.Add(Hash(units[position]), position);
      for (uint i = 0; i < sizeof(T); ++i) {
        dest[i] = src[i];
      }
      src += sizeof(T);
      dest += sizeof(T);
      compressedLen += sizeof(T);
      window = window + 1 < kWindow ? window + 1 : kWindow;
    }

    if (flagCount == 7) {
      *flagsAt = uchar(flags);
      flagCount = 0;
      if (src < end) {
        if (compressedLen + 1 >= destLen) {
          return false;
        }
        flags = 0;
        ++compressedLen;
        flagsAt = dest++;
      }
    } else {
      flags <<= 1;
      ++flagCount;
    }
  }
  if (flagCount != 0) {
    *flagsAt = uchar(uchar(flags) << (7 - flagCount));
  }
  return true;
}

} // namespace

bool CLZSSCompressor::CompressBuffer8(const uchar* src, uint srcLen, uint destLen, uchar* dest, uint& compressedLen) {
  return Compress< uchar, 3, false >(src, srcLen, destLen, dest, compressedLen);
}

bool CLZSSCompressor::CompressBuffer16(const uchar* src, uint srcLen, uint destLen, uchar* dest, uint& compressedLen) {
  return Compress< ushort, 2, false >(src, srcLen, destLen, dest, compressedLen);
}

bool CLZSSCompressor::CompressBuffer32(const uchar* src, uint srcLen, uint destLen, uchar* dest, uint& compressedLen) {
  return Compress< uint, 1, false >(src, srcLen, destLen, dest, compressedLen);
}

bool CLZSSCompressor::CompressBuffer8_3Byte(const uchar* src, uint srcLen, uint destLen, uchar* dest,
                                            uint& compressedLen) {
  return Compress< uchar, 3, true >(src, srcLen, destLen, dest, compressedLen);
}

bool CLZSSCompressor::CompressBuffer16_3Byte(const uchar* src, uint srcLen, uint destLen, uchar* dest,
                                             uint& compressedLen) {
  return Compress< ushort, 2, true >(src, srcLen, destLen, dest, compressedLen);
}

bool CLZSSCompressor::CompressBuffer32_3Byte(const uchar* src, uint srcLen, uint destLen, uchar* dest,
                                             uint& compressedLen) {
  return Compress< uint, 1, true >(src, srcLen, destLen, dest, compressedLen);
}
