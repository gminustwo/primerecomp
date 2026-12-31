#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "MetroidPrime/CModelSceneNodeProxyMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"

class CGameRenderCommandState;
class CSceneProxy;
class CStateManager;

// The log book's model of the twelve artifacts.
class CChozoArtifactsMP1 {
public:
  CChozoArtifactsMP1();
  ~CChozoArtifactsMP1();

  void Touch(const rstl::ncrc_ptr< CSceneProxy >& scene);
  bool TryFinishLoad();
  void Update(CStateManager& mgr, float dt);
  static void IncrementScanTime(CStateManager& mgr, float delta);
  void PreRender();
  void Draw(CGameRenderCommandState& state, const CStateManager& mgr, bool inArtifactCategory,
            int selectedArtifact, float alpha) const;
  void FinishArtifactTransition(CStateManager& mgr);

  static CObjectId GetArtifactHintAssetId(CPlayerStateMP1::EItemType type);
  static int GetArtifactIndex(CObjectId scan);

  enum { kNumArtifacts = 12 };

private:
  rstl::reserved_vector< CToken, kNumArtifacts > mModels;
  rstl::reserved_vector<
      rstl::single_ptr< CModelSceneNodeProxyMP1, NSceneNodeProxy::graveyard_traits >,
      kNumArtifacts >
      mNodes;
  float mFader;
  bool mLoaded : 1;
  bool mTouched : 1;

  friend struct CChozoArtifactsMP1Layout;
};
CHECK_SIZEOF(CChozoArtifactsMP1, 0x138);

struct CChozoArtifactsMP1Layout {
  CHECK_OFFSETOF(CChozoArtifactsMP1, mNodes, 0xc8);
  CHECK_OFFSETOF(CChozoArtifactsMP1, mFader, 0x130);
};
