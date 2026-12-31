#include "GuiSys/CTextSceneNodeProxyMPT.hpp"

#include "GuiSys/CTextMPTRenderCommands.hpp"
#include "GuiSys/CTextSceneNodeMPT.hpp"
#include "Kyoto/Graphics/CSceneNodeHandle.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "MetroidPrime/CGuiRenderCommandState.hpp"

CTextSceneNodeDataMPT::CTextSceneNodeDataMPT() : mAnimationAgeChanged(false), mAnimationAge(0.f) {}

CTextSceneNodeProxyMPT* CTextSceneNodeProxyMPT::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                      const CTextSceneNodeCreateData& createData,
                                                      const CTransform4f& xf, bool active) {
  typedef CTemplatedRenderSceneNodeBuilder_NoScene< CTextSceneNodeMPT, CTextSceneNodeCreateData,
                                                    CTextSceneNodeDataMPT >
      TBuilder;
  const rstl::ncrc_ptr< CTextSceneNodeDataMPT > data = rstl::make_ncrc_ptr< CTextSceneNodeDataMPT >();
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  return new CTextSceneNodeProxyMPT(scene, builder, data, xf, active, createData);
}

CTextSceneNodeProxyMPT::CTextSceneNodeProxyMPT(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                               const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                               const rstl::ncrc_ptr< CTextSceneNodeDataMPT >& data,
                                               const CTransform4f& xf, bool active,
                                               const CTextSceneNodeCreateData& createData)
: CTextSceneNodeProxy(scene, builder, data, xf, active, createData)
, mAnimationAgeChanged(false)
, mAnimationAge(0.f) {}

CTextSceneNodeProxyMPT::~CTextSceneNodeProxyMPT() {}

void CTextSceneNodeProxyMPT::SetAnimationAge(float age) {
  if (mAnimationAge != age) {
    mAnimationAge = age;
    mAnimationAgeChanged = true;
  }
}

void CTextSceneNodeProxyMPT::QueueRender_HUD(CGuiRenderCommandState& state, const CColor4f& color,
                                             const SDepthModeState& depth, const SBlendModeState& blend) const {
  state.AddVisorHUDCommand< NCustomTextCommand::CTextMPTRenderCommand >(GetNode(), color, depth, blend);
}

void CTextSceneNodeProxyMPT::QueueRender_HUDWithProj(CGuiRenderCommandState& state, const CMatrix4f& projection,
                                                     const CVector3f& position, const CVector3f& target,
                                                     const CColor4f& color, const SDepthModeState& depth,
                                                     const SBlendModeState& blend) const {
  state.AddVisorHUDCommand< NCustomTextCommand::CTextMPTRenderProjCommand >(GetNode(), projection, position, target,
                                                                            color, depth, blend);
}

void CTextSceneNodeProxyMPT::PushTransferData() {
  CTextSceneNodeProxy::PushTransferData();
  if (IsActive() && mAnimationAgeChanged) {
    CTextSceneNodeDataMPT& data = static_cast< CTextSceneNodeDataMPT& >(*GetSharedData());
    data.mAnimationAge = mAnimationAge;
    data.mAnimationAgeChanged = true;
    mAnimationAgeChanged = false;
  }
}

NCustomTextCommand::CTextMPTRenderCommand::CTextMPTRenderCommand(const rstl::rc_ptr< ISceneNodeHandle >& node,
                                                                 const CColor4f& color, SDepthModeState depth,
                                                                 SBlendModeState blend)
: CGuiRenderCommand(kTC_Render, node), mColor(color), mDepth(depth), mBlend(blend) {}

NCustomTextCommand::CTextMPTRenderProjCommand::CTextMPTRenderProjCommand(
    const rstl::rc_ptr< ISceneNodeHandle >& node, const CMatrix4f& projection, const CVector3f& position,
    const CVector3f& target, const CColor4f& color, SDepthModeState depth, SBlendModeState blend)
: CGuiRenderCommand(kTC_RenderWithProjection, node)
, mProjection(projection)
, mPosition(position)
, mTarget(target)
, mText(node, color, depth, blend) {}
