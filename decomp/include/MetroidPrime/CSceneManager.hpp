#pragma once

#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CDecalContextSceneNodeProxy;
class CGameRenderResourceManager;
class CPostFXManager;
class CSceneProxy;
class CStateManager;

// The scene with everything that is drawn, and what belongs to all of it.
class CSceneManager {
public:
  CSceneManager();
  virtual ~CSceneManager();

  void InitDecalManager();
  void BeginFrame(float dt);
  void Update(CStateManager& mgr, float dt);
  void UpdateForShutdown();
  void PushRenderState(rstl::ncrc_ptr< CSceneProxy >& scene, float elapsed);
  bool HasDecalManager() const;
  CDecalContextSceneNodeProxy* DecalManager();
  const CDecalContextSceneNodeProxy* GetDecalManager() const;
  CPostFXManager* PostFXManager();
  CPostFXManager* GetPostFXManager() const;
  rstl::ncrc_ptr< CSceneProxy >& MasterScene();
  const rstl::ncrc_ptr< CSceneProxy >& GetMasterScene() const;

  // The game inlines these; the names are guesses. The cover is drawn over all but the objects of a render group.
  inline void SetCoverActive(bool active) { mCoverActive = active; }
  inline void SetCover(const CColor4f& color, float alpha) {
    mCoverColor = CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(), alpha);
    mCoverActive = alpha > 0.f;
  }
  inline bool IsCoverActive() const { return mCoverActive; }
  inline const CColor4f& GetCoverColor() const { return mCoverColor; }

private:
  rstl::ncrc_ptr< CSceneProxy > mMasterScene;
  CColor4f mCoverColor;
  bool mCoverActive : 1;
  rstl::single_ptr< CDecalContextSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mDecalManager;
  rstl::single_ptr< CPostFXManager > mPostFXManager;
  rstl::single_ptr< CGameRenderResourceManager > mRenderResourceManager;
};
CHECK_SIZEOF(CSceneManager, 0x48);

// The master scene is the one with depth; menus and the HUD have a flat one as well.
class CUISceneManager : public CSceneManager {
public:
  CUISceneManager();
  ~CUISceneManager() override;

  rstl::ncrc_ptr< CSceneProxy >& PerspectiveScene();
  const rstl::ncrc_ptr< CSceneProxy >& GetPerspectiveScene() const;
  rstl::ncrc_ptr< CSceneProxy >& OrthographicScene();
  const rstl::ncrc_ptr< CSceneProxy >& GetOrthographicScene() const;

private:
  rstl::ncrc_ptr< CSceneProxy > mOrthographicScene;
};
CHECK_SIZEOF(CUISceneManager, 0x58);
