#pragma once

#include "Kyoto/Graphics/CXRayContextSceneNodeProxy.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "MetroidPrime/CAreaPrioritizedGameHintManager.hpp"
#include "MetroidPrime/STimedTransition.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CXRayHintMP1GOC;

// How the X-Ray Visor shows a place.
class CXRayHintManager {
public:
  CXRayHintManager();
  CXRayHintManager(const rstl::ncrc_ptr< CSceneProxy >& scene);
  ~CXRayHintManager();

  void Initialize(CStateManager& mgr);
  void Update(CStateManager& mgr, float dt);
  void AddHintRequest(CStateManager& mgr, const CXRayHintMP1GOC& hint, TUniqueId sender);
  void RemoveHintRequest(CStateManager& mgr, const CXRayHintMP1GOC& hint, TUniqueId sender);
  void ReallyRemoveHint(CStateManager& mgr, const CXRayHintMP1GOC& hint, TUniqueId sender);
  TUniqueId GetCurrentHintId() const;

private:
  struct SXRay { // the names are guesses
    inline SXRay()
    : mDepthHigh(NRenderDebugDefaults::skXRayDepthHigh)
    , mDepthLow(NRenderDebugDefaults::skXRayDepthLow)
    , mBackgroundGamma(NRenderDebugDefaults::skXRayBackgroundGamma)
    , mShadowMod(NRenderDebugDefaults::skXRayShadowMod) {}
    inline SXRay(float depthHigh, float depthLow, float backgroundGamma, float shadowMod)
    : mDepthHigh(depthHigh), mDepthLow(depthLow), mBackgroundGamma(backgroundGamma), mShadowMod(shadowMod) {}

    float mDepthHigh;
    float mDepthLow;
    float mBackgroundGamma;
    float mShadowMod;
  };

  void OnHintChangedCallback(CStateManager& mgr, const IGameHintGOC* hint, const IGameHintGOC* oldHint,
                             CAreaPrioritizedGameHintManager::EChangeType change);
  void UpdateTransition(const CStateManager& mgr, float dt);
  void UpdateXRay(const CStateManager& mgr);
  void BuildNodeIfNecessary();

  CAreaPrioritizedGameHintManager mHintManager;
  rstl::optional_object< STimedTransition< SXRay > > mTransition;
  SXRay mCurrent;
  rstl::ncrc_ptr< CSceneProxy > mScene;
  rstl::single_ptr< CXRayContextSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mNode;
};
CHECK_SIZEOF(CXRayHintManager, 0x968);
