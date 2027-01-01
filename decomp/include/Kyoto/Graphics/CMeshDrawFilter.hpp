#pragma once

#include "rstl/enum_bit_field.hpp"
#include "types.h"

// What a mesh of a model says about itself.
enum EMeshFlag : int { kMF_VertexBlend = 0, kMF_AllowsVertexBlend = 6, kMF_Last = 32 };
typedef rstl::enum_bit_field< EMeshFlag, uint, kMF_Last > TMeshFlags; // the name is a guess

// Lets meshes through that have all of some flags and none of some others.
class CMeshDrawFilter {
public:
  CMeshDrawFilter(TMeshFlags include, TMeshFlags exclude);

  static CMeshDrawFilter MakeIncludeExclude(const TMeshFlags& include, const TMeshFlags& exclude);
  static CMeshDrawFilter MakeInclude(const TMeshFlags& include);
  static CMeshDrawFilter MakeExclude(const TMeshFlags& exclude);
  static CMeshDrawFilter MakePassAll();

  bool Passes(TMeshFlags flags) const;
  const TMeshFlags& GetInclusions() const;
  const TMeshFlags& GetExclusions() const;
  void AppendInclusion(EMeshFlag flag);
  void AppendExclusion(EMeshFlag flag);
  void RemoveInclusion(EMeshFlag flag);
  void RemoveExclusion(EMeshFlag flag);

private:
  TMeshFlags mInclude;
  TMeshFlags mExclude;
  bool mIncludesAll : 1;
  bool mExcludesNone : 1;
};
CHECK_SIZEOF(CMeshDrawFilter, 0xc);
