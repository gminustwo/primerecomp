#include "GuiSys/CTextSceneNodeMPT.hpp"

#include "GuiSys/CTextMPTRenderCommands.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp" // has the bound state
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CScopedDrawState.hpp"

CTextSceneNodeMPT::CTextSceneNodeMPT(TNodeId id, const CTextSceneNodeCreateData& createData,
                                     const rstl::ncrc_ptr< CTextSceneNodeDataMPT >& data)
: CTextSceneNode(id, createData, data), mAnimationAge(0.f) {}

CTextSceneNodeMPT::~CTextSceneNodeMPT() {}

void CTextSceneNodeMPT::OnTextMeshesBuilt() {
  CTextSceneNode::OnTextMeshesBuilt();
  mPagesChanged = true;
}

void CTextSceneNodeMPT::PullTransferData(CScene& scene) {
  CTextSceneNode::PullTransferData(scene);
  if (mActive && mState >= kS_Ready) {
    CTextSceneNodeDataMPT& data = static_cast< CTextSceneNodeDataMPT& >(*mData);
    if (data.mAnimationAgeChanged) {
      mAnimationAge = data.mAnimationAge;
      data.mAnimationAgeChanged = false;
    }
  }
}

void CTextSceneNodeMPT::Simulate(CScene& scene, float dt) {}

void CTextSceneNodeMPT::PreRenderForScene(CScene& scene) {
  CTextSceneNode::PreRenderForScene(scene);
  for (NRenderText::STaggedImage& image : mText.mImages) {
    image.mFrame = uint(mAnimationAge * mText.xa8_) % uint(image.mFrames.size());
  }
}

void CTextSceneNodeMPT::RenderUnsortedCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                       const CSceneRenderContext& renderContext,
                                                       const IRenderSceneNodeCustomData* data) const {
  if (!IsSafeToRender() || (mNumShownCharacters == 0 && mFadingAlphas.empty()) || data == nullptr) {
    return;
  }
  switch (data->GetId()) {
  case NCustomTextCommand::kTC_Render:
    RenderText(scene, context, renderContext, *static_cast< const NCustomTextCommand::CTextMPTRenderCommand* >(data));
    break;
  case NCustomTextCommand::kTC_RenderWithProjection:
    RenderTextWithProj(scene, context, renderContext,
                       *static_cast< const NCustomTextCommand::CTextMPTRenderProjCommand* >(data));
    break;
  default:
    break;
  }
}

void CTextSceneNodeMPT::RenderText(const CScene& scene, CGraphicsDeviceContext& context,
                                   const CSceneRenderContext& renderContext,
                                   const NCustomTextCommand::CTextMPTRenderCommand& command) const {
  CGraphicsState state;
  state.SetDepthMode(command.mDepth);
  state.SetBlendMode(command.mBlend);
  context.BindState(state);
  context.TransformCache().BindModelToWorld(GetTransform());
  const CScopedCullMode cull(context, kCM_None);
  RenderTypeWriteText(context, renderContext, command.mColor);
}

void CTextSceneNodeMPT::RenderTextWithProj(const CScene& scene, CGraphicsDeviceContext& context,
                                           const CSceneRenderContext& renderContext,
                                           const NCustomTextCommand::CTextMPTRenderProjCommand& command) const {
  context.TransformCache().BindProjection(command.mProjection);
  context.TransformCache().BindRetroViewToWorld(
      CTransform4f::LookAt(command.mPosition, command.mTarget, CVector3f::skUpVector, 1.9073486e-06f));
  RenderText(scene, context, renderContext, command.mText);
}
