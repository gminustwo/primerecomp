#pragma once

#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "MetroidPrime/CGameRenderCommand.hpp"
#include "MetroidPrime/CGuiRenderCommand.hpp"
#include "types.h"

// What the node of a particle effect can be asked to do. The names of the ids and fields are guesses.
namespace NCustomRender {

enum EParticleCommandMP1 { kPC_Normal, kPC_Thermal, kPC_HUD };

class CNormalParticleRenderCommandMP1 : public CGameRenderCommand {
public:
  CNormalParticleRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node, const CModelFlagsMPT& flags);

  CModelFlagsMPT mFlags;
};
CHECK_SIZEOF(CNormalParticleRenderCommandMP1, 0x48);

class CThermalParticleRenderCommandMP1 : public CGameRenderCommand {
public:
  CThermalParticleRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node, const CModelFlagsMPT& flags,
                                   float heat);

  CModelFlagsMPT mFlags;
  float mHeat;
};
CHECK_SIZEOF(CThermalParticleRenderCommandMP1, 0x48);

class CHUDParticleRenderCommandMP1 : public CGuiRenderCommand {
public:
  CHUDParticleRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node, const CModelFlagsMPT& flags);

  CModelFlagsMPT mFlags;
};
CHECK_SIZEOF(CHUDParticleRenderCommandMP1, 0x40);

} // namespace NCustomRender
