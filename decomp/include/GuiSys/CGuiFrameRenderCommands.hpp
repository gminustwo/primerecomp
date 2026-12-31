#pragma once

#include "GuiSys/CGuiFrameSceneNodeProxy.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CGuiRenderCommand.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

// What a frame's node can be asked to do. All names of ids and fields are guesses.
namespace NCustomRender {

enum EGuiFrameCommand {
  kGFC_Setup,
  kGFC_Camera,
  kGFC_Mesh,
  kGFC_Group,
  kGFC_BatchedGroup,
  kGFC_EnergyBar,
  kGFC_SamusHelmet,
  kGFC_FaceReflection,
  kGFC_VisorOverlay
};

class CSetupGuiFrameCommand : public CGuiRenderCommand {
public:
  CSetupGuiFrameCommand(const rstl::rc_ptr< ISceneNodeHandle >& node, float x, float y);

  float x20_;
  float x24_;
};
CHECK_SIZEOF(CSetupGuiFrameCommand, 0x28);

class CGuiCameraCommand : public CGuiRenderCommand {
public:
  CGuiCameraCommand(const rstl::rc_ptr< ISceneNodeHandle >& node, const CMatrix4f& viewProjection,
                    const CVector3f& position, const CVector3f& forward);

  CMatrix4f mViewProjection;
  CVector3f mPosition;
  CVector3f mForward;
};
CHECK_SIZEOF(CGuiCameraCommand, 0x78);

class CNormalMeshRenderCommand : public CGuiRenderCommand {
public:
  CNormalMeshRenderCommand(const rstl::rc_ptr< ISceneNodeHandle >& node, int mesh, const CTransform4f& xf,
                           bool cullFaces, CColor4f color, SDepthModeState depth, SBlendModeState blend);

  int mMesh;
  CTransform4f mTransform;
  bool mCullFaces;
  CColor4f mColor;
  SDepthModeState mDepth;
  SBlendModeState mBlend;
};
CHECK_SIZEOF(CNormalMeshRenderCommand, 0xe0);

class CGroupRenderCommand : public CGuiRenderCommand {
public:
  CGroupRenderCommand(const rstl::rc_ptr< ISceneNodeHandle >& node,
                      rstl::reserved_vector< SGuiRenderGroup, 32 >&& groups, bool cullFaces, SDepthModeState depth,
                      SBlendModeState blend, bool batched);

  rstl::reserved_vector< SGuiRenderGroup, 32 > mGroups;
  int mNumMeshes; // of all groups
  bool mCullFaces;
  SDepthModeState mDepth;
  SBlendModeState mBlend;
};
CHECK_SIZEOF(CGroupRenderCommand, 0x1920);

class CSamusHelmetRenderCommand : public CGuiRenderCommand {
public:
  CSamusHelmetRenderCommand(const rstl::rc_ptr< ISceneNodeHandle >& node, uchar x, const CVector2f& x24,
                            const SProjectionState& projection, const CVector3f& position, const CVector3f& forward,
                            rstl::reserved_vector< SGuiRenderGroup, 32 >&& groups);

  uchar x20_;
  CVector2f x24_;
  SProjectionState mProjection;
  CVector3f mPosition;
  CVector3f mForward;
  rstl::reserved_vector< SGuiRenderGroup, 32 > mGroups;
};
CHECK_SIZEOF(CSamusHelmetRenderCommand, 0x18f0);

class CEnergyBarRenderCommand : public CGuiRenderCommand {
public:
  CEnergyBarRenderCommand(const rstl::rc_ptr< ISceneNodeHandle >& node, int mesh, const CTransform4f& xf,
                          float filled, float shadow, CColor4f filledColor, CColor4f shadowColor,
                          CColor4f emptyColor, bool cullFaces, SDepthModeState depth, SBlendModeState blend);

  int mMesh;
  CTransform4f mTransform;
  float mFilled;
  float mShadow;
  CColor4f mFilledColor;
  CColor4f mShadowColor;
  CColor4f mEmptyColor;
  bool mCullFaces;
  SDepthModeState mDepth;
  SBlendModeState mBlend;
};
CHECK_SIZEOF(CEnergyBarRenderCommand, 0x108);

class CFaceReflectionRenderCommand : public CGuiRenderCommand {
public:
  CFaceReflectionRenderCommand(const rstl::rc_ptr< ISceneNodeHandle >& node, int mesh, const CTransform4f& xf);

  int mMesh;
  CTransform4f mTransform;
};
CHECK_SIZEOF(CFaceReflectionRenderCommand, 0x58);

class CVisorOverlayRenderCommand : public CGuiRenderCommand {
public:
  CVisorOverlayRenderCommand(const rstl::rc_ptr< ISceneNodeHandle >& node, int mesh, const CTransform4f& xf,
                             const CToken& texture, const CColor4f& color);

  int mMesh;
  CTransform4f mTransform;
  CToken mTexture;
  CColor4f mColor;
};
CHECK_SIZEOF(CVisorOverlayRenderCommand, 0x78);

} // namespace NCustomRender
