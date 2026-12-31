#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTargetingFilters.hpp"

class CEntityGOC;
class CStateManager;

// Keeps away from targets that swim or crouch.
class CTargetFilter {
public:
  // The game inlines it.
  inline CTargetFilter(const SLdrTargetingFilters& filters) : mFilters(SLdrTargetingFilters::MakeCopy(filters)) {}
  bool Passes(const CStateManager& mgr, const CEntityGOC& target) const;

private:
  SLdrTargetingFilters mFilters;
};
CHECK_SIZEOF(CTargetFilter, 0x4);
