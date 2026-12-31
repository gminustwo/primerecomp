#include "GuiSys/CGuiFrameRenderCommands.hpp"

namespace NCustomRender {

CSetupGuiFrameCommand::CSetupGuiFrameCommand(const rstl::rc_ptr< ISceneNodeHandle >& node, float x, float y)
: CGuiRenderCommand(kGFC_Setup, node), x20_(x), x24_(y) {}

CGuiCameraCommand::CGuiCameraCommand(const rstl::rc_ptr< ISceneNodeHandle >& node, const CMatrix4f& viewProjection,
                                     const CVector3f& position, const CVector3f& forward)
: CGuiRenderCommand(kGFC_Camera, node), mViewProjection(viewProjection), mPosition(position), mForward(forward) {}

CNormalMeshRenderCommand::CNormalMeshRenderCommand(const rstl::rc_ptr< ISceneNodeHandle >& node, int mesh,
                                                   const CTransform4f& xf, bool cullFaces, CColor4f color,
                                                   SDepthModeState depth, SBlendModeState blend)
: CGuiRenderCommand(kGFC_Mesh, node)
, mMesh(mesh)
, mTransform(xf)
, mCullFaces(cullFaces)
, mColor(color)
, mDepth(depth)
, mBlend(blend) {
  if (!mTransform.IsInvertible()) {
    mTransform = CTransform4f::skIdentity;
  }
}

static inline int count_meshes(const rstl::reserved_vector< SGuiRenderGroup, 32 >& groups) {
  int count = 0;
  for (const SGuiRenderGroup& group : groups) {
    count += group.mMeshIndexes.size();
  }
  return count;
}

CGroupRenderCommand::CGroupRenderCommand(const rstl::rc_ptr< ISceneNodeHandle >& node,
                                         rstl::reserved_vector< SGuiRenderGroup, 32 >&& groups, bool cullFaces,
                                         SDepthModeState depth, SBlendModeState blend, bool batched)
: CGuiRenderCommand(batched ? kGFC_BatchedGroup : kGFC_Group, node)
, mGroups(rstl::move(groups))
, mNumMeshes(count_meshes(mGroups))
, mCullFaces(cullFaces)
, mDepth(depth)
, mBlend(blend) {}

CSamusHelmetRenderCommand::CSamusHelmetRenderCommand(const rstl::rc_ptr< ISceneNodeHandle >& node, uchar x,
                                                     const CVector2f& x24, const SProjectionState& projection,
                                                     const CVector3f& position, const CVector3f& forward,
                                                     rstl::reserved_vector< SGuiRenderGroup, 32 >&& groups)
: CGuiRenderCommand(kGFC_SamusHelmet, node)
, x20_(x)
, x24_(x24)
, mProjection(projection)
, mPosition(position)
, mForward(forward)
, mGroups(rstl::move(groups)) {}

CEnergyBarRenderCommand::CEnergyBarRenderCommand(const rstl::rc_ptr< ISceneNodeHandle >& node, int mesh,
                                                 const CTransform4f& xf, float filled, float shadow,
                                                 CColor4f filledColor, CColor4f shadowColor, CColor4f emptyColor,
                                                 bool cullFaces, SDepthModeState depth, SBlendModeState blend)
: CGuiRenderCommand(kGFC_EnergyBar, node)
, mMesh(mesh)
, mTransform(xf)
, mFilled(filled)
, mShadow(shadow)
, mFilledColor(filledColor)
, mShadowColor(shadowColor)
, mEmptyColor(emptyColor)
, mCullFaces(cullFaces)
, mDepth(depth)
, mBlend(blend) {}

CFaceReflectionRenderCommand::CFaceReflectionRenderCommand(const rstl::rc_ptr< ISceneNodeHandle >& node, int mesh,
                                                           const CTransform4f& xf)
: CGuiRenderCommand(kGFC_FaceReflection, node), mMesh(mesh), mTransform(xf) {}

CVisorOverlayRenderCommand::CVisorOverlayRenderCommand(const rstl::rc_ptr< ISceneNodeHandle >& node, int mesh,
                                                       const CTransform4f& xf, const CToken& texture,
                                                       const CColor4f& color)
: CGuiRenderCommand(kGFC_VisorOverlay, node), mMesh(mesh), mTransform(xf), mTexture(texture), mColor(color) {}

} // namespace NCustomRender
