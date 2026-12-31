#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CVector3f.hpp"

class CGameArea;

// For what is given in an area's own axes: only the area's rotation counts, not its place.
namespace NScriptLoaderUtils {

CAABox GetCollisionBox(const CGameArea& area, const CVector3f& extent, const CVector3f& offset);
CVector3f GetAreaTransformedScale(const CGameArea& area, const CVector3f& scale);

} // namespace NScriptLoaderUtils
