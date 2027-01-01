#pragma once

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "MetroidPrime/CGuiRenderCommand.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// The names of the ids and fields are guesses.
namespace NGuiMorphSpriteRender {

enum EGuiMorphSpriteCommand { kGMC_Render, kGMC_RenderRanges };

struct SRenderData {
  SRenderData();

  SDepthModeState mDepth;
  SBlendModeState mBlend;
  float mLerp; // how far it is on the way to the other shape
  CVector4f mUvParams;
  CColor4f mColor;
};
CHECK_SIZEOF(SRenderData, 0x98);

class CGuiMorphSpriteRenderCommand : public CGuiRenderCommand {
public:
  CGuiMorphSpriteRenderCommand(const rstl::rc_ptr< ISceneNodeHandle >& node, const CTransform4f& xf,
                               const SRenderData& data);

  CTransform4f mTransform;
  SRenderData mData;
};
CHECK_SIZEOF(CGuiMorphSpriteRenderCommand, 0xe8);

// Only some parts of the vertices.
class CGuiMorphSpriteRangeRenderCommand : public CGuiMorphSpriteRenderCommand {
public:
  CGuiMorphSpriteRangeRenderCommand(const rstl::rc_ptr< ISceneNodeHandle >& node, const CTransform4f& xf,
                                    const SRenderData& data, rstl::vector< SDrawInstancedIndirectData >&& ranges);

  rstl::vector< SDrawInstancedIndirectData > mRanges;
};
CHECK_SIZEOF(CGuiMorphSpriteRangeRenderCommand, 0xf8);

} // namespace NGuiMorphSpriteRender
