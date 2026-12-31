#pragma once

#include "Kyoto/Particles/CParticleSceneNodes.hpp"
#include "types.h"

class CGameRenderCommandState;
class CGuiRenderCommandState;
class CModelFlagsMPT;

// The node of an effect as Prime 1's side sees it: it asks for each picture that it is drawn in. The names of the fields are
// guesses.
class CParticleSceneNodeProxyMP1 final : public CParticleSceneNodeProxy {
public:
  CParticleSceneNodeProxyMP1(const rstl::ncrc_ptr< CSceneProxy >& scene,
                             const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                             const CParticleSceneNodeCreateData& createData,
                             const rstl::ncrc_ptr< CParticleSceneNodeData >& data, bool active);
  ~CParticleSceneNodeProxyMP1() override;
  static CParticleSceneNodeProxyMP1* Build(const CParticleSceneNodeCreateData& data,
                                         const rstl::ncrc_ptr< CSceneProxy >& scene, bool active);

  void EnableQueueForDepthPrePass();
  void QueueRenderDefault_Unsorted(CGameRenderCommandState& state, const CModelFlagsMPT& flags);
  void QueueRenderDefault_Sorted(CGameRenderCommandState& state, const CModelFlagsMPT& flags);
  void QueueRenderThermal(CGameRenderCommandState& state, const CModelFlagsMPT& flags, float heat);
  void QueueRenderHUD_VisorEffect(CGuiRenderCommandState& state, const CModelFlagsMPT& flags);

private:
  void RequestPreRenderIfFirstCommand(CGameRenderCommandState& state);
  void RequestPreRenderIfFirstCommand(CGuiRenderCommandState& state);

  uint mLastGameFrame; // the last pictures it was asked for
  uint mLastGuiFrame;
  bool mInDepthPrePass;
};
CHECK_SIZEOF(CParticleSceneNodeProxyMP1, 0xb0);
