#include "GuiSys/CImagePaneRenderCommand.hpp"

namespace NCustomRender {

CImagePaneRenderCommand::CImagePaneRenderCommand(const rstl::rc_ptr< ISceneNodeHandle >& node, uint frame,
                                                 const CColor4f& color, float deRes, SDepthModeState depth,
                                                 SBlendModeState blend)
: CGuiRenderCommand(0, node), mFrame(frame), mColor(color), mDeRes(deRes), mDepth(depth), mBlend(blend) {}

} // namespace NCustomRender
