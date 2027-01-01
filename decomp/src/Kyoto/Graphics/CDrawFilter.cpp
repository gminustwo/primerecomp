#include "Kyoto/Graphics/CDrawFilter.hpp"

CDrawFilter CDrawFilter::MakeIncludeExclude(const TDrawFlags& include, const TDrawFlags& exclude) {
  return CDrawFilter(include, exclude);
}

CDrawFilter CDrawFilter::MakeInclude(const TDrawFlags& include) { return CDrawFilter(include, TDrawFlags()); }

CDrawFilter CDrawFilter::MakeExclude(const TDrawFlags& exclude) { return CDrawFilter(TDrawFlags(0xff), exclude); }

CDrawFilter CDrawFilter::MakePassAll() { return CDrawFilter(TDrawFlags(0xff), TDrawFlags()); }

// Everything counts as having the first flag.
bool CDrawFilter::Passes(const TDrawFlags& flags) const {
  if (((flags.GetBits() | 1) & mInclude.GetBits()) == 0) {
    return false;
  }
  return (mExclude.GetBits() & flags.GetBits()) == 0;
}

CDrawFilter::CDrawFilter(const TDrawFlags& include, const TDrawFlags& exclude)
: mInclude(include), mExclude(exclude) {}
