#include "Kyoto/Graphics/CMeshDrawFilter.hpp"

CMeshDrawFilter::CMeshDrawFilter(TMeshFlags include, TMeshFlags exclude)
: mInclude(include)
, mExclude(exclude)
, mIncludesAll(include.GetBits() == 0)
, mExcludesNone(exclude.GetBits() == 0) {}

CMeshDrawFilter CMeshDrawFilter::MakeIncludeExclude(const TMeshFlags& include, const TMeshFlags& exclude) {
  return CMeshDrawFilter(include, exclude);
}

CMeshDrawFilter CMeshDrawFilter::MakeInclude(const TMeshFlags& include) {
  return CMeshDrawFilter(include, TMeshFlags());
}

CMeshDrawFilter CMeshDrawFilter::MakeExclude(const TMeshFlags& exclude) {
  return CMeshDrawFilter(TMeshFlags(), exclude);
}

CMeshDrawFilter CMeshDrawFilter::MakePassAll() { return CMeshDrawFilter(TMeshFlags(), TMeshFlags()); }

bool CMeshDrawFilter::Passes(TMeshFlags flags) const {
  if (!mIncludesAll && (mInclude.GetBits() & ~flags.GetBits()) != 0) {
    return false;
  }
  return mExcludesNone || (mExclude.GetBits() & flags.GetBits()) == 0;
}

const TMeshFlags& CMeshDrawFilter::GetInclusions() const { return mInclude; }

const TMeshFlags& CMeshDrawFilter::GetExclusions() const { return mExclude; }

void CMeshDrawFilter::AppendInclusion(EMeshFlag flag) {
  mInclude.Set(flag, true);
  mIncludesAll = false;
}

void CMeshDrawFilter::AppendExclusion(EMeshFlag flag) {
  mExclude.Set(flag, true);
  mExcludesNone = false;
}

void CMeshDrawFilter::RemoveInclusion(EMeshFlag flag) {
  mInclude.Set(flag, false);
  mIncludesAll = mInclude.GetBits() == 0;
}

void CMeshDrawFilter::RemoveExclusion(EMeshFlag flag) {
  mExclude.Set(flag, false);
  mExcludesNone = mExclude.GetBits() == 0;
}
