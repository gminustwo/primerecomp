#include "GuiSys/CGuiModelSceneNodeProxy.hpp"

#include "GuiSys/CGuiModelRenderCommands.hpp"
#include "GuiSys/CGuiModelSceneNode.hpp"
#include "Kyoto/Graphics/CRenderModel.hpp"
#include "Kyoto/Graphics/CSceneNodeHandle.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "MetroidPrime/CGuiRenderCommandState.hpp"
#include "rstl/auto_ptr.hpp"

CGuiModelCreateData::CGuiModelCreateData(const CRenderSceneNodeCreateData& data, IObjectStore* store,
                                         const CObjectId& model, const CObjectId& area)
: CRenderSceneNodeCreateData(data), mStore(store), mModelId(model), mAreaId(area) {}

CGuiModelNodeData::CGuiModelNodeData() : mFlagsChanged(false), mFlags(CModelFlagsMPT::Normal()) {}

CGuiModelSceneNodeProxy* CGuiModelSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                        const CGuiModelCreateData& createData, const CTransform4f& xf,
                                                        bool active) {
  typedef CTemplatedRenderSceneNodeBuilder_NoScene< CGuiModelSceneNode, CGuiModelCreateData, CGuiModelNodeData >
      TBuilder;
  const rstl::ncrc_ptr< CGuiModelNodeData > data = rstl::make_ncrc_ptr< CGuiModelNodeData >();
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  return new CGuiModelSceneNodeProxy(scene, builder, data, xf, active);
}

CGuiModelSceneNodeProxy::~CGuiModelSceneNodeProxy() {}

CGuiModelSceneNodeProxy::CGuiModelSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                 const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                                 const rstl::ncrc_ptr< CGuiModelNodeData >& data,
                                                 const CTransform4f& xf, bool active)
: CRenderSceneNodeProxy(scene, builder, data, xf, active)
, mFlagsChanged(false)
, mFlags(CModelFlagsMPT::Normal()) {}

void CGuiModelSceneNodeProxy::SetModelFlags(const CModelFlagsMPT& flags) {
  if (!(flags == mFlags)) {
    mFlags = flags;
    mFlagsChanged = true;
  }
}

void CGuiModelSceneNodeProxy::QueueRenderVisorHUD(CGuiRenderCommandState& state, const CTransform4f& xf,
                                                  const CModelFlagsMPT& flags) {
  state.AddVisorHUDCommand< NCustomRender::CGuiModelCommand >(GetNode(), xf, flags);
}

void CGuiModelSceneNodeProxy::QueueRenderVisorHUD(CGuiRenderCommandState& state, const CTransform4f& a,
                                                  const CTransform4f& b, const CModelFlagsMPT& flags) {
  state.AddVisorHUDCommand< NCustomRender::CGuiModelRetroViewCommand >(GetNode(), a, b, flags);
}

void CGuiModelSceneNodeProxy::QueueRenderPreVisorGUI(CGuiRenderCommandState& state, const CTransform4f& xf,
                                                     const CModelFlagsMPT& flags) {
  state.AddPreVisorGUICommand< NCustomRender::CGuiModelCommand >(GetNode(), xf, flags);
}

void CGuiModelSceneNodeProxy::QueueRenderPreVisorGUI(CGuiRenderCommandState& state, const CTransform4f& a,
                                                     const CTransform4f& b, const CModelFlagsMPT& flags) {
  state.AddPreVisorGUICommand< NCustomRender::CGuiModelRetroViewCommand >(GetNode(), a, b, flags);
}

void CGuiModelSceneNodeProxy::PushTransferData() {
  CRenderSceneNodeProxy::PushTransferData();
  if (!IsActive() || !mFlagsChanged) {
    return;
  }
  CGuiModelNodeData& data = static_cast< CGuiModelNodeData& >(*GetSharedData());
  data.mFlags = mFlags;
  data.mFlagsChanged = true;
  mFlagsChanged = false;
}
