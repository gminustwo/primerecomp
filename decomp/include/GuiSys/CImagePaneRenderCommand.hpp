#pragma once

#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "MetroidPrime/CGuiRenderCommand.hpp"
#include "types.h"

namespace NCustomRender {

// The names of the fields are those of CAuiImagePaneSceneNodeProxy::QueueRender's parameters.
class CImagePaneRenderCommand : public CGuiRenderCommand {
public:
  CImagePaneRenderCommand(const rstl::rc_ptr< ISceneNodeHandle >& node, uint frame, const CColor4f& color,
                          float deRes, SDepthModeState depth, SBlendModeState blend);

  uint mFrame;
  CColor4f mColor;
  float mDeRes;
  SDepthModeState mDepth;
  SBlendModeState mBlend;
};
CHECK_SIZEOF(CImagePaneRenderCommand, 0xb0);

} // namespace NCustomRender
