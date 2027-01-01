#include "GuiSys/CGuiSpriteListSceneNode.hpp"

#include "GuiSys/CGuiSpriteListRenderCommand.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsStreamBuilder.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsTokenFactory.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/NMaterialSpriteList.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/auto_ptr.hpp"

CGuiSpriteListSceneNode::CGuiSpriteListSceneNode(TNodeId id, const CGuiSpriteListSceneNodeCreateData& createData,
                                                 const rstl::ncrc_ptr< CGuiSpriteListSceneNodeData >& data)
: CRenderSceneNode(id, createData.mBase, data)
, mInstanceStride(0)
, mTexture(createData.mStore->GetObj(createData.mTexture.data()))
, mSpriteData(createData.mData)
, mBounds(CAABox::skInvertedBox)
, mNumSprites(0) {
  mTexture.Lock();
  if (mTexture.TryToCache()) {
    mMaterial = NMaterialSpriteList::build_texture_sample_instance(mTexture);
  }
  {
    CGraphicsStreamBuilder builder;
    builder.ReserveIndexBufferSpace(4);
    builder.ReserveVertexBufferSpace(4);
    builder.StreamPosition(CVector3f(-0.5f, -0.5f, 0.f));
    builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, CVector2f(0.f, 0.f));
    builder.StreamPosition(CVector3f(-0.5f, 0.5f, 0.f));
    builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, CVector2f(0.f, 1.f));
    builder.StreamPosition(CVector3f(0.5f, -0.5f, 0.f));
    builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, CVector2f(1.f, 0.f));
    builder.StreamPosition(CVector3f(0.5f, 0.5f, 0.f));
    builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, CVector2f(1.f, 1.f));
    mQuad = builder.BuildVertexBuffer(kBT_0);
  }
  CGraphicsVertexComponentCollector components(2);
  components.Add(kVC_14, kVDF_Float3); // the place and the size
  components.Add(kVC_Color1, kVDF_Unorm8x4); // the color
  components.MarkInstanced(1);
  components.Finalize();
  SBuildVertexBufferParams params;
  params.mVertexCount = 0;
  params.x24_ = 2;
  params.mComponents = rstl::move(components.Components());
  params.mBuffers.reserve(1);
  params.mBuffers.push_back(SVertexDataBuffer(0, kBT_1, rstl::auto_ptr< uchar >(), 0));
  const rstl::ncrc_ptr< CGraphicsVertexBufferToken > instances = CGraphicsTokenFactory::BuildVertexBufferToken();
  CGraphicsServerDevice::BuildVertexBufferResource(*instances, params);
  mInstanceStride = components.GetBufferStride(0);
  mInstances = instances;
}

CGuiSpriteListSceneNode::~CGuiSpriteListSceneNode() {}

void CGuiSpriteListSceneNode::PullTransferData(CScene& scene) {
  CRenderSceneNode::PullTransferData(scene);
  if (mActive) {
    mSpriteData.mSprites = static_cast< const CGuiSpriteListSceneNodeData& >(*mData).mSprites;
    mNumSprites = mSpriteData.mSprites.size();
  }
}

void CGuiSpriteListSceneNode::PreRenderForScene(CScene& scene) {
  CRenderSceneNode::PreRenderForScene(scene);
  x31_2_ = mNumSprites != 0;
  if (mNumSprites == 0) {
    return;
  }
  mBounds = CAABox::skInvertedBox;
  for (const NGuiSpriteList::SSpriteInstance& sprite : mSpriteData.mSprites) {
    mBounds.AccumulateBounds(CVector3f(sprite.mX, sprite.mY, 0.f));
  }
  const uint size = mInstanceStride * mSpriteData.mSprites.size();
  const rstl::auto_ptr< uchar > memory(NEW uchar[size]);
  CBasics::FastZeroMemory(memory.get(), size);
  CBasics::FastMemCopy(memory.get(), mSpriteData.mSprites.data(), size);
  SVertexDataBuffer buffer(0, kBT_1, memory, size);
  mInstances->ReplaceBuffer(buffer);
}

void CGuiSpriteListSceneNode::RenderUnsortedCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                             const CSceneRenderContext& renderContext,
                                                             const IRenderSceneNodeCustomData* data) const {
  if (!x31_2_ || data == nullptr || mMaterial.get() == nullptr) {
    return;
  }
  const NGuiSpriteListRender::CGuiSpriteListRenderCommand& command =
      static_cast< const NGuiSpriteListRender::CGuiSpriteListRenderCommand& >(*data);
  CGraphicsState state;
  state.SetDepthMode(command.mDepth);
  state.SetBlendMode(command.mBlend);
  state.SetCullMode(kCM_None);
  context.BindState(state);
  context.TransformCache().BindModelToWorld(command.mTransform);
  CMaterialInstance instance;
  instance.Append(renderContext.mMaterialInstance);
  instance.Append(mMaterial.get());
  CMaterialExec::DrawInstancedMesh(context, *mQuad, *mInstances, instance, EPrimitive(4), 0, 4, 0, mNumSprites,
                                   renderContext.mTechnique);
}

const CAABox& CGuiSpriteListSceneNode::GetBounds() const { return mBounds; }

const CTransform4f& CGuiSpriteListSceneNode::GetTransform() const { return CTransform4f::skIdentity; }
