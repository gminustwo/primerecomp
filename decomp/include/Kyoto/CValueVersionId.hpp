#pragma once

#include "types.h"

// An index and a version in one number, so that an id left over from something deleted isn't
// taken for whatever has its place now.
template < typename T, typename TValue, typename TVersion, uint ValueBits, uint VersionBits >
class CValueVersionId {
public:
  CValueVersionId() = default;
  inline explicit CValueVersionId(T value) : mValue(value) {}

  inline T GetRaw() const { return mValue; }
  inline CValueVersionId(TValue value, TVersion version)
  : mValue(T(version) << ValueBits | T(value)) {}
  inline TValue Value() const { return TValue(mValue & ((1u << ValueBits) - 1)); }
  inline TVersion Version() const { return TVersion(mValue >> ValueBits); }
  inline bool operator==(const CValueVersionId& other) const { return mValue == other.mValue; }
  inline bool operator!=(const CValueVersionId& other) const { return mValue != other.mValue; }
  inline bool operator<(const CValueVersionId& other) const { return mValue < other.mValue; }

private:
  T mValue;
};

typedef CValueVersionId< uint, uint, ushort, 16, 16 > TUniqueId;
typedef CValueVersionId< uint, ushort, ushort, 16, 16 > TAreaId;
CHECK_SIZEOF(TUniqueId, 4);
CHECK_SIZEOF(TAreaId, 4);
