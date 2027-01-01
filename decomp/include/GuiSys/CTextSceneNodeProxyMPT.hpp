#pragma once

#include "Kyoto/Graphics/CTextSceneNodeProxy.hpp"
#include "types.h"

class CGuiRenderCommandState;
class CMatrix4f;
struct SBlendModeState;
struct SDepthModeState;

class CTextSceneNodeDataMPT : public CTextSceneNodeData {
public:
  CTextSceneNodeDataMPT();

  bool mAnimationAgeChanged : 1; // the name is a guess
  float mAnimationAge;
};
CHECK_SIZEOF(CTextSceneNodeDataMPT, 0xc0);

// A text of the GUI in a scene: its pictures have a time of their own, and commands say when it is drawn.
class CTextSceneNodeProxyMPT : public CTextSceneNodeProxy {
public:
  CTextSceneNodeProxyMPT(const rstl::ncrc_ptr< CSceneProxy >& scene,
                         const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                         const rstl::ncrc_ptr< CTextSceneNodeDataMPT >& data, const CTransform4f& xf, bool active,
                         const CTextSceneNodeCreateData& createData);
  ~CTextSceneNodeProxyMPT() override;
  void PushTransferData() override;

  static CTextSceneNodeProxyMPT* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                       const CTextSceneNodeCreateData& data,
                                       const CTransform4f& xf, bool active);

  void SetAnimationAge(float age);
  void QueueRender_HUD(CGuiRenderCommandState& state, const CColor4f& color,
                       const SDepthModeState& depth, const SBlendModeState& blend) const;
  void QueueRender_HUDWithProj(CGuiRenderCommandState& state, const CMatrix4f& projection,
                               const CVector3f& position, const CVector3f& target,
                               const CColor4f& color, const SDepthModeState& depth,
                               const SBlendModeState& blend) const;

private:
  bool mAnimationAgeChanged : 1; // the name is a guess
  float mAnimationAge;
};
CHECK_SIZEOF(CTextSceneNodeProxyMPT, 0x118);
