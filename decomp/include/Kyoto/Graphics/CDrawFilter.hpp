#pragma once

#include "rstl/enum_bit_field.hpp"
#include "types.h"

// What a node or model says about itself, for whoever draws only some of them.
enum EDrawFlag : int { kDF_Last = 8 };
typedef rstl::enum_bit_field< EDrawFlag, uchar, kDF_Last > TDrawFlags; // the name is a guess

// Lets through what has one of some flags and none of some others.
class CDrawFilter {
public:
  static CDrawFilter MakeIncludeExclude(const TDrawFlags& include, const TDrawFlags& exclude);
  static CDrawFilter MakeInclude(const TDrawFlags& include);
  static CDrawFilter MakeExclude(const TDrawFlags& exclude);
  static CDrawFilter MakePassAll();

  bool Passes(const TDrawFlags& flags) const;

private:
  CDrawFilter(const TDrawFlags& include, const TDrawFlags& exclude);

  TDrawFlags mInclude;
  TDrawFlags mExclude;
};
CHECK_SIZEOF(CDrawFilter, 0x2);
