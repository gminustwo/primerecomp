#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "MetroidPrime/CModelSceneNodeProxyMP1.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"

class CGameRenderCommandState;
class CSceneProxy;

// The turning console on the options screen.
class COptionsConsoleMP1 {
public:
  COptionsConsoleMP1();
  ~COptionsConsoleMP1();

  void Touch(const rstl::ncrc_ptr< CSceneProxy >& scene);
  bool TryFinishLoad();
  void Update(float dt);
  void UpdateLights();
  void PreRender();
  void Draw(CGameRenderCommandState& state, float alpha) const;

private:
  CToken mModel;
  rstl::single_ptr< CModelSceneNodeProxyMP1, NSceneNodeProxy::graveyard_traits > mNode;
  float mFader;
  bool mLoaded : 1;
  bool mTouched : 1;
};
CHECK_SIZEOF(COptionsConsoleMP1, 0x20);
