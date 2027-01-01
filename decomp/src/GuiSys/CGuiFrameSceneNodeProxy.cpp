#include "GuiSys/CGuiFrameSceneNodeProxy.hpp"

#include "GuiSys/CGuiFrameRenderCommands.hpp"
#include "GuiSys/CGuiFrameSceneNode.hpp"
#include "GuiSys/CGuiWidgetCameraParams.hpp"
#include "Kyoto/Graphics/CRenderModel.hpp"
#include "Kyoto/Graphics/CSceneNodeHandle.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "MetroidPrime/CGuiRenderCommandState.hpp"
#include "rstl/auto_ptr.hpp"

CGuiFrameSceneNodeCreateData::CGuiFrameSceneNodeCreateData(
    const CRenderSceneNodeCreateData& data, IObjectStore& store, const CObjectId& model, const CObjectId& id,
    const SRenderMaterialOverrideData& materials, const SRenderDepthBiasOverrideData& depthBias, TFlags flags,
    float x6c)
: mBase(data)
, mStore(&store)
, mModel(model)
, mId(id)
, mMaterials(materials)
, mDepthBias(depthBias)
, mFlags(flags)
, x6c_(x6c) {}

CGuiFrameSceneNodeData::CGuiFrameSceneNodeData() : x3e_(0) {}

CGuiFrameSceneNodeProxy* CGuiFrameSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                        const CGuiFrameSceneNodeCreateData& createData,
                                                        const CTransform4f& xf, bool active) {
  typedef CTemplatedRenderSceneNodeBuilder_NoScene< CGuiFrameSceneNode, CGuiFrameSceneNodeCreateData,
                                                    CGuiFrameSceneNodeData >
      TBuilder;
  const rstl::ncrc_ptr< CGuiFrameSceneNodeData > data = rstl::make_ncrc_ptr< CGuiFrameSceneNodeData >();
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  return new CGuiFrameSceneNodeProxy(scene, builder, data, xf, active);
}

CGuiFrameSceneNodeProxy::~CGuiFrameSceneNodeProxy() {}

void CGuiFrameSceneNodeProxy::QueueSetup(CGuiRenderCommandState& state, float nearDepth, float farDepth) const {
  state.AddVisorHUDCommand< NCustomRender::CSetupGuiFrameCommand >(GetNode(), nearDepth, farDepth);
}

void CGuiFrameSceneNodeProxy::QueueCamera(CGuiRenderCommandState& state, const CMatrix4f& projection,
                                          const CVector3f& position, const CVector3f& target) const {
  state.AddVisorHUDCommand< NCustomRender::CGuiCameraCommand >(GetNode(), projection, position, target);
}

void CGuiFrameSceneNodeProxy::QueueRenderMeshNormal_Unsorted(CGuiRenderCommandState& state, int mesh,
                                                             const CTransform4f& xf, bool cullFaces,
                                                             const CColor4f& color, SDepthModeState depth,
                                                             SBlendModeState blend) const {
  const int& constMesh = mesh;
  const bool& constCull = cullFaces;
  const SDepthModeState& constDepth = depth;
  const SBlendModeState& constBlend = blend;
  state.AddVisorHUDCommand< NCustomRender::CNormalMeshRenderCommand >(GetNode(), constMesh, xf, constCull, color,
                                                                      constDepth, constBlend);
}

void CGuiFrameSceneNodeProxy::QueueRenderMeshGroup_Normal(
    CGuiRenderCommandState& state, rstl::reserved_vector< NCustomRender::SGuiRenderGroup, 32 >&& groups,
    bool cullFaces, SDepthModeState depth, SBlendModeState blend) const {
  state.AddVisorHUDCommand< NCustomRender::CGroupRenderCommand >(GetNode(), rstl::move(groups), cullFaces, depth,
                                                                 blend, false);
}

void CGuiFrameSceneNodeProxy::QueueRenderMeshGroup_Batched(
    CGuiRenderCommandState& state, rstl::reserved_vector< NCustomRender::SGuiRenderGroup, 32 >&& groups,
    bool cullFaces, SDepthModeState depth, SBlendModeState blend) const {
  state.AddVisorHUDCommand< NCustomRender::CGroupRenderCommand >(GetNode(), rstl::move(groups), cullFaces, depth,
                                                                 blend, true);
}

void CGuiFrameSceneNodeProxy::QueueRenderMesh_SamusHelmet(
    CGuiRenderCommandState& state, const CGuiWidgetCameraParams& camera,
    rstl::reserved_vector< NCustomRender::SGuiRenderGroup, 32 >&& groups) const {
  state.AddSamusHelmetCommand< NCustomRender::CSamusHelmetRenderCommand >(
      GetNode(), state.GetGroupId(), camera.GetDepthRange(), camera.GetProjectionState(), camera.GetCameraPosition(),
      camera.GetCameraDirection(), rstl::move(groups));
}

void CGuiFrameSceneNodeProxy::QueueRenderEnergyBar_Unsorted(CGuiRenderCommandState& state, int mesh,
                                                            const CTransform4f& xf, float filled, float shadow,
                                                            const CColor4f& fillColor, const CColor4f& shadowColor,
                                                            const CColor4f& emptyColor, bool cullFaces,
                                                            SDepthModeState depth, SBlendModeState blend) const {
  const int& constMesh = mesh;
  const float& constFilled = filled;
  const float& constShadow = shadow;
  const bool& constCull = cullFaces;
  const SDepthModeState& constDepth = depth;
  const SBlendModeState& constBlend = blend;
  state.AddVisorHUDCommand< NCustomRender::CEnergyBarRenderCommand >(GetNode(), constMesh, xf, constFilled,
                                                                     constShadow, fillColor, shadowColor, emptyColor,
                                                                     constCull, constDepth, constBlend);
}

void CGuiFrameSceneNodeProxy::QueueRenderMesh_FaceReflection(CGuiRenderCommandState& state, int mesh,
                                                             const CTransform4f& xf) const {
  const int& constMesh = mesh;
  state.AddVisorHUDCommand< NCustomRender::CFaceReflectionRenderCommand >(GetNode(), constMesh, xf);
}

void CGuiFrameSceneNodeProxy::QueueRenderMesh_VisorOverlay(CGuiRenderCommandState& state, int mesh,
                                                           const CTransform4f& xf, const CToken& texture,
                                                           const CColor4f& color) const {
  const int& constMesh = mesh;
  state.AddVisorEffectCommand< NCustomRender::CVisorOverlayRenderCommand >(GetNode(), constMesh, xf, texture, color);
}

CGuiFrameSceneNodeProxy::CGuiFrameSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                 const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                                 const rstl::ncrc_ptr< CGuiFrameSceneNodeData >& data,
                                                 const CTransform4f& xf, bool active)
: CRenderSceneNodeProxy(scene, builder, data, xf, active), x95_(0) {}

void CGuiFrameSceneNodeProxy::PushTransferData() {
  CRenderSceneNodeProxy::PushTransferData();
  if (!IsActive()) {
    return;
  }
  CGuiFrameSceneNodeData& data = static_cast< CGuiFrameSceneNodeData& >(*GetSharedData());
  data.x3e_ = x95_;
  data.mState = mState;
}
