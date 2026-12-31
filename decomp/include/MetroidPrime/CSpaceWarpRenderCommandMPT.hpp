#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CGameRenderCommand.hpp"
#include "types.h"

namespace NCustomRender {

// Bends the picture around a place. The names of the fields are guesses.
class CSpaceWarpRenderCommandMPT : public CGameRenderCommand {
public:
  CSpaceWarpRenderCommandMPT(const rstl::rc_ptr< ISceneNodeHandle >& node, const CVector3f& position, float strength);

  float mStrength;
  CVector3f mPosition;
};
CHECK_SIZEOF(CSpaceWarpRenderCommandMPT, 0x38);

} // namespace NCustomRender
