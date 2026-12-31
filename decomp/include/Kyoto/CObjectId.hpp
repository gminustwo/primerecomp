#pragma once

#include "Kyoto/CGuid.hpp"
#include "types.h"

// The name of an asset: 128 bits, aligned to 4 bytes.
class CObjectId : public CGuid {
public:
  CObjectId() = default;
  CObjectId(CInputStream& in);
  constexpr explicit CObjectId(const CGuid& guid) : CGuid(guid) {}

#ifdef MPR_GUID_TEXT
  static CObjectId FromString(const string& str);
#endif
  static const CObjectId& Invalid();
  void PutTo(COutputStream& out) const;
  size_t GetPutToSize() const;
  bool operator<(const CObjectId& other) const;
};
CHECK_SIZEOF(CObjectId, 0x10);

extern const CObjectId gkInvalidAssetId; // what Invalid returns
