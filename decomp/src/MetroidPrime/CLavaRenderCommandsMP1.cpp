#include "MetroidPrime/CLavaRenderCommandsMP1.hpp"

namespace NCustomRender {

CNormalLavaRenderCommandMP1::CNormalLavaRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node)
: CGameRenderCommand(kLC_Normal, node) {}

CThermalLavaRenderCommandMP1::CThermalLavaRenderCommandMP1(const rstl::rc_ptr< ISceneNodeHandle >& node)
: CGameRenderCommand(kLC_Thermal, node) {}

} // namespace NCustomRender
