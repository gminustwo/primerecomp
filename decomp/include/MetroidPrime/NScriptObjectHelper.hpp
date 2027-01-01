#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

class CStateManager;

namespace NScriptObjectHelper {
// Makes another one of an object of the level. The parameters' names are guesses.
template < typename T >
const TUniqueId LoadScriptObject(CStateManager& mgr, const T& maker, CGuid object, TUniqueId parent,
                                 ushort number, CVector3f offset, float f1, float f2, bool b);
} // namespace NScriptObjectHelper
