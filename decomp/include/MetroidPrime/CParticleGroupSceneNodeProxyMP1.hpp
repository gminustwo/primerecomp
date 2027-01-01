#pragma once

#include "Kyoto/Particles/CParticleSceneNodes.hpp"
#include "types.h"

class CGameRenderCommandState;
class CGuiRenderCommandState;
class CModelFlagsMPT;

// The node of a group of effects as Prime 1's side sees it: it asks for each picture that it is drawn in. The names of the fields are
// guesses.
class CParticleGroupSceneNodeProxyMP1 final : public CParticleGroupSceneNodeProxy {
public:
  CParticleGroupSceneNodeProxyMP1(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                  const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                  const CParticleGroupSceneNodeCreateData& createData,
                                  const rstl::ncrc_ptr< CParticleGroupSceneNodeData >& data, bool active);
  ~CParticleGroupSceneNodeProxyMP1() override;
  static CParticleGroupSceneNodeProxyMP1* Build(const CParticleGroupSceneNodeCreateData& data,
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
CHECK_SIZEOF(CParticleGroupSceneNodeProxyMP1, 0xd8);
