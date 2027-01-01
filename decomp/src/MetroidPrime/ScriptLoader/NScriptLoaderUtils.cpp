#include "MetroidPrime/ScriptLoader/NScriptLoaderUtils.hpp"

#include "MetroidPrime/CGameArea.hpp"

CAABox NScriptLoaderUtils::GetCollisionBox(const CGameArea& area, const CVector3f& extent, const CVector3f& offset) {
  const CVector3f half = extent * 0.5f;
  return CAABox(offset - half, half + offset).GetTransformedAABox(area.GetTransform().GetRotation());
}

CVector3f NScriptLoaderUtils::GetAreaTransformedScale(const CGameArea& area, const CVector3f& scale) {
  const CAABox box =
      CAABox(scale * -0.5f, scale * 0.5f).GetTransformedAABox(area.GetTransform().GetRotation());
  return box.GetMaxPoint() - box.GetMinPoint();
}
