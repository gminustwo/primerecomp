#pragma once

#include "Kyoto/CObjectId.hpp"
#include "types.h"

struct CWeaponAssetInfoMP1 {
  int mCount;
  CObjectId mData[8];

  inline CWeaponAssetInfoMP1(const CObjectId& a, const CObjectId& b, const CObjectId& c,
                             const CObjectId& d, const CObjectId& e, const CObjectId& f,
                             const CObjectId& g, const CObjectId& h)
  : mCount(8), mData{a, b, c, d, e, f, g, h} {}
};
CHECK_SIZEOF(CWeaponAssetInfoMP1, 0x84);
