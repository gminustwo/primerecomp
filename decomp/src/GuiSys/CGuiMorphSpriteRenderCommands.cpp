#include "GuiSys/CGuiMorphSpriteRenderCommands.hpp"

namespace NGuiMorphSpriteRender {

SRenderData::SRenderData()
: mDepth(kDM_Test)
, mBlend(kBM_Alpha)
, mLerp(0.f)
, mUvParams(1.f, 1.f, 0.f, 0.f)
, mColor(1.f, 1.f, 1.f, 1.f) {}

CGuiMorphSpriteRenderCommand::CGuiMorphSpriteRenderCommand(const rstl::rc_ptr< ISceneNodeHandle >& node,
                                                           const CTransform4f& xf, const SRenderData& data)
: CGuiRenderCommand(kGMC_Render, node), mTransform(xf), mData(data) {}

CGuiMorphSpriteRangeRenderCommand::CGuiMorphSpriteRangeRenderCommand(
    const rstl::rc_ptr< ISceneNodeHandle >& node, const CTransform4f& xf, const SRenderData& data,
    rstl::vector< SDrawInstancedIndirectData >&& ranges)
: CGuiMorphSpriteRenderCommand(node, xf, data), mRanges(rstl::move(ranges)) {
  mId = kGMC_RenderRanges;
}

} // namespace NGuiMorphSpriteRender
