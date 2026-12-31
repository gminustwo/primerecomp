#include "MetroidPrime/NCollisionFilterUtils.hpp"

#include "Collision/CIncludeExcludeCollisionFilter.hpp"
#include "Collision/COrientationCollisionFilter.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionBehaviors.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionFilters.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionMaterial.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionOrientations.hpp"

namespace NCollisionFilterUtils {

// A bit and whether it is set.
struct SBit {
  uint mBit;
  bool mSet;
};

template < size_t N >
static inline uint CombineBits(const SBit (&bits)[N]) {
  uint result = 0;
  for (const SBit& bit : bits) {
    result |= bit.mSet ? bit.mBit : 0;
  }
  return result;
}

CCollisionFilterList build_collision_filter_list(const SLdrCollisionFilters& data) {
  const SBit bits[] = {
      {0x1, data.x0_},       {0x2, data.x1_},       {0x4, data.x2_},       {0x8, data.x3_},
      {0x10, data.x4_},      {0x20, data.x5_},      {0x40, data.x6_},      {0x80, data.x7_},
      {0x100, data.x8_},     {0x200, data.x9_},     {0x400, data.xa_},     {0x800, data.xb_},
      {0x1000, data.xc_},    {0x2000, data.xd_},    {0x4000, data.xe_},    {0x8000, data.xf_},
      {0x10000, data.x10_},  {0x20000, data.x11_},  {0x40000, data.x12_},  {0x80000, data.x13_},
      {0x100000, data.x14_}, {0x200000, data.x15_},
  };
  return CCollisionFilterList(CombineBits(bits));
}

CCollisionBehaviorList build_collision_behavior_list(const SLdrCollisionBehaviors& data) {
  const SBit bits[] = {
      {0x1, data.x0_},   {0x2, data.x1_},   {0x4, data.x2_},   {0x8, data.x3_},   {0x10, data.x4_},
      {0x20, data.x5_},  {0x40, data.x6_},  {0x80, data.x7_},  {0x100, data.x8_}, {0x200, data.x9_},
      {0x400, data.xa_}, {0x800, data.xb_}, {0x1000, data.xc_}, {0x2000, data.xd_},
  };
  return CCollisionBehaviorList(CombineBits(bits));
}

CCollisionMaterial build_collision_material(const SLdrCollisionFilters& data) {
  return CCollisionMaterial::BuildFromLists(CCollisionBehaviorList(0), build_collision_filter_list(data));
}

CCollisionMaterial build_collision_material(const SLdrCollisionMaterial& data) {
  const CCollisionFilterList filters = build_collision_filter_list(data.mCollisionFilters);
  const CCollisionBehaviorList behaviors = build_collision_behavior_list(data.mCollisionBehaviors);
  CCollisionMaterial material = CCollisionMaterial::BuildFromLists(behaviors, filters);
  material.SetMaterialType(NCollisionMaterial::EMaterialType(data.mMaterialTypeEnum));
  material.SetWorldType(NCollisionMaterial::EWorldType(data.mWorldTypeEnum));
  return material;
}

rstl::rc_ptr< ICollisionFilter > build_collision_filter(const SLdrCollisionOrientations& data) {
  uint orientations = data.x0_ ? COrientationCollisionFilter::kO_Floor : 0;
  if (data.x1_) {
    orientations |= COrientationCollisionFilter::kO_Wall;
  }
  if (data.x2_) {
    orientations |= COrientationCollisionFilter::kO_Ceiling;
  }
  return rstl::make_ncrc_ptr< COrientationCollisionFilter >(orientations);
}

rstl::rc_ptr< ICollisionFilter > build_collision_filter(const SLdrCollisionFilters& include,
                                                        const SLdrCollisionFilters& exclude) {
  const rstl::ncrc_ptr< CIncludeExcludeCollisionFilter > filter =
      build_include_exclude_collision_filter(include, exclude);
  return filter;
}

rstl::ncrc_ptr< CIncludeExcludeCollisionFilter >
build_include_exclude_collision_filter(const SLdrCollisionFilters& include, const SLdrCollisionFilters& exclude) {
  const CCollisionFilterList includeFilters = build_collision_filter_list(include);
  const CCollisionFilterList excludeFilters = build_collision_filter_list(exclude);
  return rstl::make_ncrc_ptr< CIncludeExcludeCollisionFilter >(CIncludeCollisionFilter(includeFilters),
                                                         CExcludeCollisionFilter(excludeFilters));
}

rstl::rc_ptr< ICollisionFilter > build_collision_filter(const uint& include, const uint& exclude) {
  const rstl::ncrc_ptr< CIncludeExcludeCollisionFilter > filter =
      build_include_exclude_collision_filter(include, exclude);
  return filter;
}

rstl::ncrc_ptr< CIncludeExcludeCollisionFilter > build_include_exclude_collision_filter(const uint& include,
                                                                                      const uint& exclude) {
  const CCollisionFilterList includeFilters(include);
  const CCollisionFilterList excludeFilters(exclude);
  return rstl::make_ncrc_ptr< CIncludeExcludeCollisionFilter >(CIncludeCollisionFilter(includeFilters),
                                                         CExcludeCollisionFilter(excludeFilters));
}

rstl::rc_ptr< ICollisionFilter > build_collision_filter(const SLdrCollisionBehaviors& includeBehaviors,
                                                        const SLdrCollisionFilters& includeFilters,
                                                        const SLdrCollisionBehaviors& excludeBehaviors,
                                                        const SLdrCollisionFilters& excludeFilters) {
  const rstl::ncrc_ptr< CIncludeExcludeCollisionFilter > filter =
      build_include_exclude_collision_filter(includeBehaviors, includeFilters, excludeBehaviors, excludeFilters);
  return filter;
}

rstl::ncrc_ptr< CIncludeExcludeCollisionFilter >
build_include_exclude_collision_filter(const SLdrCollisionBehaviors& includeBehaviors,
                                       const SLdrCollisionFilters& includeFilters,
                                       const SLdrCollisionBehaviors& excludeBehaviors,
                                       const SLdrCollisionFilters& excludeFilters) {
  const CCollisionBehaviorList behaviors = build_collision_behavior_list(includeBehaviors);
  const CCollisionBehaviorList behaviorsOut = build_collision_behavior_list(excludeBehaviors);
  const CCollisionFilterList filters = build_collision_filter_list(includeFilters);
  const CCollisionFilterList filtersOut = build_collision_filter_list(excludeFilters);
  return build_include_exclude_collision_filter(behaviors, filters, behaviorsOut, filtersOut);
}

rstl::rc_ptr< ICollisionFilter > build_collision_filter(const CCollisionBehaviorList& includeBehaviors,
                                                        const CCollisionFilterList& includeFilters,
                                                        const CCollisionBehaviorList& excludeBehaviors,
                                                        const CCollisionFilterList& excludeFilters) {
  const rstl::ncrc_ptr< CIncludeExcludeCollisionFilter > filter =
      build_include_exclude_collision_filter(includeBehaviors, includeFilters, excludeBehaviors, excludeFilters);
  return filter;
}

rstl::ncrc_ptr< CIncludeExcludeCollisionFilter >
build_include_exclude_collision_filter(const CCollisionBehaviorList& includeBehaviors,
                                       const CCollisionFilterList& includeFilters,
                                       const CCollisionBehaviorList& excludeBehaviors,
                                       const CCollisionFilterList& excludeFilters) {
  return rstl::make_ncrc_ptr< CIncludeExcludeCollisionFilter >(CIncludeCollisionFilter(includeBehaviors, includeFilters),
                                                         CExcludeCollisionFilter(excludeBehaviors, excludeFilters));
}

} // namespace NCollisionFilterUtils
