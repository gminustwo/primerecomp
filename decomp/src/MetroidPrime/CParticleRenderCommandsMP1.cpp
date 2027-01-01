#include "MetroidPrime/CParticleRenderCommandsMP1.hpp"

namespace NCustomRender {

CNormalParticleRenderCommandMP1::CNormalParticleRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node,
                                                                 const CModelFlagsMPT& flags)
: CGameRenderCommand(kPC_Normal, node), mFlags(flags) {}

CThermalParticleRenderCommandMP1::CThermalParticleRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node,
                                                                   const CModelFlagsMPT& flags, float heat)
: CGameRenderCommand(kPC_Thermal, node), mFlags(flags), mHeat(heat) {}

CHUDParticleRenderCommandMP1::CHUDParticleRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node,
                                                           const CModelFlagsMPT& flags)
: CGuiRenderCommand(kPC_HUD, node), mFlags(flags) {}

} // namespace NCustomRender
