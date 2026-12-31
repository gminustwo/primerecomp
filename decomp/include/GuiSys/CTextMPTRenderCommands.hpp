#pragma once

#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CGuiRenderCommand.hpp"
#include "types.h"

// What a text of the GUI can be asked to do. The names of ids and fields are guesses.
namespace NCustomTextCommand {

enum ETextCommand { kTC_Render, kTC_RenderWithProjection };

class CTextMPTRenderCommand : public CGuiRenderCommand {
public:
  CTextMPTRenderCommand(const rstl::rc_ptr< ISceneNodeHandle >& node, const CColor4f& color, SDepthModeState depth,
                        SBlendModeState blend);

  CColor4f mColor;
  SDepthModeState mDepth;
  SBlendModeState mBlend;
};
CHECK_SIZEOF(CTextMPTRenderCommand, 0xa8);

// The same with a camera of its own.
class CTextMPTRenderProjCommand : public CGuiRenderCommand {
public:
  CTextMPTRenderProjCommand(const rstl::rc_ptr< ISceneNodeHandle >& node, const CMatrix4f& projection,
                            const CVector3f& position, const CVector3f& target, const CColor4f& color,
                            SDepthModeState depth, SBlendModeState blend);

  CMatrix4f mProjection;
  CVector3f mPosition;
  CVector3f mTarget;
  CTextMPTRenderCommand mText;
};
CHECK_SIZEOF(CTextMPTRenderProjCommand, 0x120);
CHECK_OFFSETOF(CTextMPTRenderProjCommand, mText, 0x78);

} // namespace NCustomTextCommand
