#pragma once

#include "Kyoto/Math/CVector3f.hpp"

class CAABox;
class CGameArea;

// What turns the objects of a GameCube room into those of its Remastered one. Only what the components use.
namespace NScriptLoaderUtils {
CVector3f GetAreaTransformedScale(const CGameArea& area, const CVector3f& scale);
CAABox GetCollisionBox(const CGameArea& area, const CVector3f& extent, const CVector3f& offset);
} // namespace NScriptLoaderUtils
