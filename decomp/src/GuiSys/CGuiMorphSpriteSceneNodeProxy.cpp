#include "GuiSys/CGuiMorphSpriteSceneNodeProxy.hpp"

#include "GuiSys/CGuiMorphSpriteRenderCommands.hpp"
#include "GuiSys/CGuiMorphSpriteSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/CSceneNodeHandle.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "MetroidPrime/CGuiRenderCommandState.hpp"
#include "rstl/auto_ptr.hpp"

CGuiMorphSpriteSceneNodeCreateData::CGuiMorphSpriteSceneNodeCreateData(
    const CRenderSceneNodeCreateData& data, IObjectStore& store, EPrimitive primitive, const rstl::string& texture,
    rstl::vector< CVector3f >&& positions, rstl::vector< CColor4f >&& colors, rstl::vector< CVector4f >&& tangents,
    rstl::vector< CVector2f >&& texCoords, bool zoom)
: mBase(data)
, mStore(&store)
, mPrimitive(primitive)
, mTexture(texture)
, mPositions(rstl::move(positions))
, mColors(rstl::move(colors))
, mTangents(rstl::move(tangents))
, mTexCoords(rstl::move(texCoords))
, mZoom(zoom) {}

CGuiMorphSpriteSceneNodeData::CGuiMorphSpriteSceneNodeData() { mActive = true; }

CGuiMorphSpriteSceneNodeProxy*
CGuiMorphSpriteSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                     const CGuiMorphSpriteSceneNodeCreateData& createData, bool active) {
  typedef CTemplatedRenderSceneNodeBuilder_NoScene< CGuiMorphSpriteSceneNode, CGuiMorphSpriteSceneNodeCreateData,
                                                    CGuiMorphSpriteSceneNodeData >
      TBuilder;
  const rstl::ncrc_ptr< CGuiMorphSpriteSceneNodeData > data = rstl::make_ncrc_ptr< CGuiMorphSpriteSceneNodeData >();
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  return new CGuiMorphSpriteSceneNodeProxy(scene, builder, data, active);
}

CGuiMorphSpriteSceneNodeProxy::~CGuiMorphSpriteSceneNodeProxy() {}

CGuiMorphSpriteSceneNodeProxy::CGuiMorphSpriteSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                             const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                                             const rstl::ncrc_ptr< CGuiMorphSpriteSceneNodeData >& data,
                                                             bool active)
: CRenderSceneNodeProxy(scene, builder, data, CTransform4f::skIdentity, active) {}

void CGuiMorphSpriteSceneNodeProxy::QueuePreVisor_Render(CGuiRenderCommandState& state, const CTransform4f& xf,
                                                         const NGuiMorphSpriteRender::SRenderData& data) const {
  state.AddPreVisorGUICommand< NGuiMorphSpriteRender::CGuiMorphSpriteRenderCommand >(GetNode(), xf, data);
}

void CGuiMorphSpriteSceneNodeProxy::QueuePreVisor_RenderRanges(
    CGuiRenderCommandState& state, const CTransform4f& xf, const NGuiMorphSpriteRender::SRenderData& data,
    rstl::vector< SDrawInstancedIndirectData >&& ranges) const {
  state.AddPreVisorGUICommand< NGuiMorphSpriteRender::CGuiMorphSpriteRangeRenderCommand >(GetNode(), xf, data,
                                                                                          rstl::move(ranges));
}

void CGuiMorphSpriteSceneNodeProxy::PushTransferData() { CRenderSceneNodeProxy::PushTransferData(); }
