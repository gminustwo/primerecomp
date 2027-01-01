#pragma once

#include "MetroidPrime/CGameRenderCommand.hpp"
#include "types.h"

// What the node of a lava's surface can be asked to do.
namespace NCustomRender {

enum ELavaCommandMP1 { kLC_Normal, kLC_Thermal };

class CNormalLavaRenderCommandMP1 : public CGameRenderCommand {
public:
  CNormalLavaRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node);
};

class CThermalLavaRenderCommandMP1 : public CGameRenderCommand {
public:
  CThermalLavaRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node);
};

} // namespace NCustomRender
