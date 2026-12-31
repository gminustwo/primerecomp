#pragma once

#include "Kyoto/Graphics/CStreamedGeometrySceneNodeProxy.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CGameRenderCommandState;
class CObjectTag;
class CSceneProxy;
class CStreamedGeometrySceneNodeMPTData;
class CVector2f;
class CVector3f;

// The game's one: its requests are drawn by commands of their own. The names of the fields are guesses.
class CStreamedGeometrySceneNodeMPTProxy : public CStreamedGeometrySceneNodeProxy {
public:
  // Which of the game's lists the requests go to; none for the first two. The names of the values are guesses.
  enum ESortType : uint {
    kST_Sort0,
    kST_Sort1,
    kST_DepthSorted,
    kST_DepthSortedThermal,
    kST_PrioritySorted,
    kST_PostGUI,
    kST_Flare = kST_DepthSortedThermal,
    kST_ThermalFlare = kST_PrioritySorted
  };
  enum EUseFrameBufferTextureOverride { kUFBTO_No, kUFBTO_Yes };
  enum EUseDamageTintMaterial { kUDTM_No, kUDTM_Yes };

  CStreamedGeometrySceneNodeMPTProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                     const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                     const rstl::ncrc_ptr< CStreamedGeometrySceneNodeMPTData >& data,
                                     const CTransform4f& xf, bool visible, const ESortType& sortType);
  ~CStreamedGeometrySceneNodeMPTProxy() override;

  static CStreamedGeometrySceneNodeMPTProxy*
  Build(const rstl::ncrc_ptr< CSceneProxy >& scene, const char* name, const CTransform4f& xf,
        bool visible, ESortType sortType);

  void EndDrawRequest() final;
  void AddVertex(const CVector3f& position, const CVector2f& uv, const CColor4f& color) final;
  void EndDrawRequest(CGameRenderCommandState& state, int stage,
                      EUseFrameBufferTextureOverride useFrameBuffer,
                      EUseDamageTintMaterial useDamageTint);
  void SetSortType(ESortType type);
  void SetNormalizedRandom(float random);
  void RequestFullScreenFrameCapture(CGameRenderCommandState& state, int stage);
  void RequestReleaseFrameCapture(CGameRenderCommandState& state, int stage);
  void RequestFullScreenBlur(CGameRenderCommandState& state, int stage, float amount);
  void RequestFullScreenInterference(CGameRenderCommandState& state, int stage, float strength,
                                     const CObjectTag& barTexture, const CObjectTag& cloudTexture);
  void RequestPauseScreenInterference(CGameRenderCommandState& state, int stage, float strength,
                                      const CObjectTag& barTexture,
                                      const CObjectTag& cloudTexture);
  void RequestPlayerDeathEffect(CGameRenderCommandState& state, int stage, float strength);
  inline float GetNormalizedRandom() const { return mNormalizedRandom; }
  inline void AddTime(float dt) { mTime += dt; } // the name is a guess

private:
  ESortType mSortType; // can't be changed once there is a request
  float mNormalizedRandom;
  float mTime;
};
CHECK_SIZEOF(CStreamedGeometrySceneNodeMPTProxy, 0xf8);
