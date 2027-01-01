#pragma once

#include "rstl/string.hpp"

class CEntityGOC;
class CStateManager;

// Which parts of an animated object show, by the name of a state. The indices are looked up once and kept; -1 before that.
namespace NAnimVisibilityStates {
void SetVisibilityState(CStateManager& mgr, const CEntityGOC& entity, const rstl::string& state, int& x4, int& x8);
void ClearVisibilityState(CStateManager& mgr, const CEntityGOC& entity, const rstl::string& state, int& x4, int& x8);
} // namespace NAnimVisibilityStates
