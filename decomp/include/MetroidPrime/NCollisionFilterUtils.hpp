#pragma once

#include "Collision/CCollisionMaterial.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"

class CIncludeExcludeCollisionFilter;
class ICollisionFilter;
struct SLdrCollisionBehaviors;
struct SLdrCollisionFilters;
struct SLdrCollisionMaterial;
struct SLdrCollisionOrientations;

// Collision's sets of bits from the properties that say them one by one.
namespace NCollisionFilterUtils {
CCollisionBehaviorList build_collision_behavior_list(const SLdrCollisionBehaviors& data);
CCollisionFilterList build_collision_filter_list(const SLdrCollisionFilters& data);
CCollisionMaterial build_collision_material(const SLdrCollisionFilters& data);
CCollisionMaterial build_collision_material(const SLdrCollisionMaterial& data);
rstl::rc_ptr< ICollisionFilter > build_collision_filter(const SLdrCollisionOrientations& data);
rstl::rc_ptr< ICollisionFilter > build_collision_filter(const SLdrCollisionFilters& include,
                                                        const SLdrCollisionFilters& exclude);
rstl::ncrc_ptr< CIncludeExcludeCollisionFilter >
build_include_exclude_collision_filter(const SLdrCollisionFilters& include, const SLdrCollisionFilters& exclude);
rstl::rc_ptr< ICollisionFilter > build_collision_filter(const uint& include, const uint& exclude);
rstl::ncrc_ptr< CIncludeExcludeCollisionFilter > build_include_exclude_collision_filter(const uint& include,
                                                                                       const uint& exclude);
rstl::rc_ptr< ICollisionFilter > build_collision_filter(const SLdrCollisionBehaviors& includeBehaviors,
                                                        const SLdrCollisionFilters& includeFilters,
                                                        const SLdrCollisionBehaviors& excludeBehaviors,
                                                        const SLdrCollisionFilters& excludeFilters);
rstl::ncrc_ptr< CIncludeExcludeCollisionFilter >
build_include_exclude_collision_filter(const SLdrCollisionBehaviors& includeBehaviors,
                                       const SLdrCollisionFilters& includeFilters,
                                       const SLdrCollisionBehaviors& excludeBehaviors,
                                       const SLdrCollisionFilters& excludeFilters);
rstl::rc_ptr< ICollisionFilter > build_collision_filter(const CCollisionBehaviorList& includeBehaviors,
                                                        const CCollisionFilterList& includeFilters,
                                                        const CCollisionBehaviorList& excludeBehaviors,
                                                        const CCollisionFilterList& excludeFilters);
rstl::ncrc_ptr< CIncludeExcludeCollisionFilter >
build_include_exclude_collision_filter(const CCollisionBehaviorList& includeBehaviors,
                                       const CCollisionFilterList& includeFilters,
                                       const CCollisionBehaviorList& excludeBehaviors,
                                       const CCollisionFilterList& excludeFilters);
} // namespace NCollisionFilterUtils
