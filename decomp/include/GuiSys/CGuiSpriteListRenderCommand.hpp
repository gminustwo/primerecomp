#pragma once

#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CGuiRenderCommand.hpp"
#include "types.h"

namespace NGuiSpriteListRender {

class CGuiSpriteListRenderCommand : public CGuiRenderCommand {
public:
  CGuiSpriteListRenderCommand(const rstl::rc_ptr< ISceneNodeHandle >& node, const CTransform4f& xf,
                              SDepthModeState depth, SBlendModeState blend);

  CTransform4f mTransform;
  SDepthModeState mDepth;
  SBlendModeState mBlend;
};
CHECK_SIZEOF(CGuiSpriteListRenderCommand, 0xc8);

} // namespace NGuiSpriteListRender
