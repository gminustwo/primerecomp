#include "MetroidPrime/CSpaceWarpRenderCommandMPT.hpp"

namespace NCustomRender {

CSpaceWarpRenderCommandMPT::CSpaceWarpRenderCommandMPT(const rstl::rc_ptr< ISceneNodeHandle >& node,
                                                       const CVector3f& position, float strength)
: CGameRenderCommand(0, node), mStrength(strength), mPosition(position) {}

} // namespace NCustomRender
