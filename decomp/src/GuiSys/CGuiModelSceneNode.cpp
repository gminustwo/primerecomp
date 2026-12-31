#include "GuiSys/CGuiModelSceneNode.hpp"

#include "GuiSys/CGuiModelRenderCommands.hpp"
#include "GuiSys/CGuiModelSceneNodeProxy.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp" // skUnknownMaterialId
#include "Kyoto/Graphics/CRenderModel.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CScopedDepthRangeResetter.hpp"
#include "Kyoto/Graphics/NModelFormat.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CMaterialColorData.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/SMaterialDrawInfo.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "MetroidPrime/NCustomRenderMPT.hpp"

static inline const TCachedToken< CRenderModel > get_model(const CGuiModelCreateData& data) {
  return data.mStore->GetObj(NModelFormat::build_model_tag(data.mModelId, data.mAreaId));
}

CGuiModelSceneNode::CGuiModelSceneNode(TNodeId id, const CGuiModelCreateData& createData,
                                       const rstl::ncrc_ptr< CGuiModelNodeData >& data)
: CRenderSceneNode(id, createData, data)
, mInitialized(false)
, mStore(createData.mStore)
, mAreaId(createData.mAreaId)
, mModel(get_model(createData))
, mModelBounds(CAABox::skInvertedBox)
, mBounds(CAABox::skInvertedBox)
, mTransform(CTransform4f::skIdentity)
, mFlags(CModelFlagsMPT::Normal()) {
  mModel->Lock();
  Initialize();
}

CGuiModelSceneNode::~CGuiModelSceneNode() {}

void CGuiModelSceneNode::Initialize() {
  if (!mModel.valid()) {
    return;
  }
  if (const CRenderModel* model = mModel->TryCache()) {
    if (model->GetMaterialCache().IsReady()) {
      mModelBounds = model->GetBounds();
      mInitialized = true;
    }
  }
}

const CAABox& CGuiModelSceneNode::GetBounds() const { return mBounds; }

const CTransform4f& CGuiModelSceneNode::GetTransform() const { return mTransform; }

void CGuiModelSceneNode::PullTransferData(CScene& scene) {
  CRenderSceneNode::PullTransferData(scene);
  if (!mInitialized) {
    Initialize();
  }
  if (!mActive) {
    return;
  }
  CGuiModelNodeData& data = static_cast< CGuiModelNodeData& >(*mData);
  if (data.mFlagsChanged) {
    mFlags = data.mFlags;
    data.mFlagsChanged = false;
  }
  mTransform = data.mTransform;
  mBounds = mModelBounds.GetTransformedAABox(mTransform);
}

const CRenderModel* CGuiModelSceneNode::GetRenderModel() const { return mInitialized ? mModel->GetLast() : nullptr; }

void CGuiModelSceneNode::RenderUnsortedCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                        const CSceneRenderContext& renderContext,
                                                        const IRenderSceneNodeCustomData* data) const {
  if (data == nullptr) {
    return;
  }
  switch (data->GetId()) {
  case NCustomRender::kGMC_Render: {
    const NCustomRender::CGuiModelCommand& command = static_cast< const NCustomRender::CGuiModelCommand& >(*data);
    context.TransformCache().BindModelToWorld(command.mTransform);
    RenderUnsortedNormal(context, renderContext, command.mFlags);
    break;
  }
  case NCustomRender::kGMC_RenderRetroView: {
    const NCustomRender::CGuiModelRetroViewCommand& command =
        static_cast< const NCustomRender::CGuiModelRetroViewCommand& >(*data);
    // A reference, so that this restores nothing, here and below.
    const CTransform4f& previous = context.TransformCache().GetRetroViewToWorld();
    context.TransformCache().BindModelToWorld(command.mTransform);
    context.TransformCache().BindRetroViewToWorld(command.mView);
    RenderUnsortedNormal(context, renderContext, command.mFlags);
    context.TransformCache().BindRetroViewToWorld(previous);
    break;
  }
  case NCustomRender::kGMC_RenderProjection: {
    const NCustomRender::CGuiModelProjectionCommand& command =
        static_cast< const NCustomRender::CGuiModelProjectionCommand& >(*data);
    CGraphicsTransformCache& transforms = context.TransformCache();
    const CMatrix4f& projection = transforms.GetViewToClip();
    const CTransform4f& view = transforms.GetRetroViewToWorld();
    transforms.BindModelToWorld(command.mTransform);
    transforms.BindProjection(command.mViewProjection);
    transforms.BindRetroViewToWorld(CTransform4f::skIdentity);
    RenderUnsortedNormal(context, renderContext, command.mFlags);
    transforms.BindProjection(projection);
    transforms.BindRetroViewToWorld(view);
    break;
  }
  }
}

void CGuiModelSceneNode::RenderUnsortedNormal(CGraphicsDeviceContext& context,
                                              const CSceneRenderContext& renderContext,
                                              const CModelFlagsMPT& flags) const {
  const CRenderModel* model = GetRenderModel();
  if (model == nullptr) {
    return;
  }
  rstl::optional_object< CScopedDepthRangeResetter > depthRange;
  NCustomRender::construct_depth_range_from_flags(context, depthRange, flags);
  CGraphicsState previous = context.GetBoundState();
  const CGraphicsState state = flags.CreateGraphicsState(renderContext);
  previous.SetSameStates(state);
  context.BindState(state);
  const TMaterialInstanceData_TypedSingle< CMaterialColorData > color(skUnknownMaterialId, TMaterialFlags(),
                                                                      EMaterialDataId(0x20), flags.GetColor());
  CMaterialInstance instance;
  instance.Append(renderContext.mMaterialInstance);
  instance.Append(&color);
  SMaterialDrawInfo info(renderContext.mTechnique, renderContext.mPass, nullptr, 0, 0);
  for (const ushort mesh : model->GetMeshes(0, kMG_Unsorted)) {
    model->SetupMaterialAndRenderMesh(context, model->GetMeshes()[mesh], instance,
                                      renderContext.mFallbackMaterialInstance, renderContext.mFallbackTechnique, info);
  }
  context.BindState(previous);
}
