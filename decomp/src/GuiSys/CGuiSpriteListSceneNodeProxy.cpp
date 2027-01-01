#include "GuiSys/CGuiSpriteListSceneNodeProxy.hpp"

#include "GuiSys/CGuiSpriteListRenderCommand.hpp"
#include "GuiSys/CGuiSpriteListSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/CSceneNodeHandle.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "MetroidPrime/CGuiRenderCommandState.hpp"
#include "rstl/auto_ptr.hpp"

static const int kMaxSprites = 384;

CGuiSpriteListSceneNodeCreateData::CGuiSpriteListSceneNodeCreateData(const CRenderSceneNodeCreateData& data,
                                                                     IObjectStore& store,
                                                                     const rstl::string& texture)
: mBase(data), mStore(&store), mTexture(texture) {}

CGuiSpriteListSceneNodeData::CGuiSpriteListSceneNodeData() {
  mSprites.reserve(kMaxSprites);
  mActive = true;
}

CGuiSpriteListSceneNodeProxy*
CGuiSpriteListSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                    const CGuiSpriteListSceneNodeCreateData& createData, bool active) {
  typedef CTemplatedRenderSceneNodeBuilder_NoScene< CGuiSpriteListSceneNode, CGuiSpriteListSceneNodeCreateData,
                                                    CGuiSpriteListSceneNodeData >
      TBuilder;
  rstl::ncrc_ptr< CGuiSpriteListSceneNodeData > data = rstl::make_ncrc_ptr< CGuiSpriteListSceneNodeData >();
  rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  return new CGuiSpriteListSceneNodeProxy(scene, builder, data, createData, active);
}

CGuiSpriteListSceneNodeProxy::~CGuiSpriteListSceneNodeProxy() {}

CGuiSpriteListSceneNodeProxy::CGuiSpriteListSceneNodeProxy(
    const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
    const rstl::ncrc_ptr< CGuiSpriteListSceneNodeData >& data, const CGuiSpriteListSceneNodeCreateData& createData,
    bool active)
: CRenderSceneNodeProxy(scene, builder, data, CTransform4f::skIdentity, active), mSpriteData(createData.mData) {}

void CGuiSpriteListSceneNodeProxy::ClearSpriteList() { mSpriteData.mSprites.clear(); }

void CGuiSpriteListSceneNodeProxy::AddSprite(float x, float y, float size, const CColor4f& color) {
  if (mSpriteData.mSprites.size() < mSpriteData.mSprites.capacity()) {
    mSpriteData.mSprites.emplace_back(x, y, size, CColor4i::FromColor4f(color));
  }
}

void CGuiSpriteListSceneNodeProxy::QueueSpriteList_Render(CGuiRenderCommandState& state, const CTransform4f& xf,
                                                          const SDepthModeState& depth,
                                                          const SBlendModeState& blend) const {
  const CTransform4f& used = xf.IsInvertible() ? xf : CTransform4f::skIdentity;
  state.AddVisorHUDCommand< NGuiSpriteListRender::CGuiSpriteListRenderCommand >(GetNode(), used, depth, blend);
}

void CGuiSpriteListSceneNodeProxy::PushTransferData() {
  CRenderSceneNodeProxy::PushTransferData();
  static_cast< CGuiSpriteListSceneNodeData* >(GetSharedData())->mSprites = mSpriteData.mSprites;
}

NGuiSpriteListRender::CGuiSpriteListRenderCommand::CGuiSpriteListRenderCommand(
    const rstl::rc_ptr< ISceneNodeHandle >& node, const CTransform4f& xf, SDepthModeState depth,
    SBlendModeState blend)
: CGuiRenderCommand(0, node), mTransform(xf), mDepth(depth), mBlend(blend) {}
