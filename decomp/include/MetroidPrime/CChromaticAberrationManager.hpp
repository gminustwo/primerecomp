#pragma once

#include "Kyoto/Graphics/CChromaticAberrationContextSceneNodeProxy.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "MetroidPrime/CAreaPrioritizedGameHintManager.hpp"
#include "MetroidPrime/STimedTransition.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CChromaticAberrationGOC;

// How far the colors part toward the edges of the picture.
class CChromaticAberrationManager {
public:
  CChromaticAberrationManager(const rstl::ncrc_ptr< CSceneProxy >& scene);
  ~CChromaticAberrationManager();

  void Update(CStateManager& mgr, float dt);
  void AddHintRequest(CStateManager& mgr, const CChromaticAberrationGOC& hint, TUniqueId sender);
  void RemoveHintRequest(CStateManager& mgr, const CChromaticAberrationGOC& hint, TUniqueId sender);
  void ReallyRemoveHint(CStateManager& mgr, const CChromaticAberrationGOC& hint, TUniqueId sender);
  TUniqueId GetCurrentHintId() const;

private:
  struct SAberration { // the names are guesses
    inline SAberration()
    : mHint(kInvalidUniqueId)
    , mEnabled(NRenderDebugDefaults::skEnableChromaticAberration)
    , mIntensity(NRenderDebugDefaults::skChromaticAbberationIntensity)
    , mFadeStart(NRenderDebugDefaults::skChromaticAbberationFadeStart)
    , mFadeWidth(NRenderDebugDefaults::skChromaticAbberationFadeWidth)
    , mFadeMin(NRenderDebugDefaults::skChromaticAbberationFadeMin)
    , mTime(0.f) {}
    SAberration(const CChromaticAberrationGOC& hint);

    TUniqueId mHint;
    bool mEnabled;
    float mIntensity;
    float mFadeStart;
    float mFadeWidth;
    float mFadeMin;
    float mTime; // since the hint is on: its intensity may follow a curve
  };

  void OnHintChangedCallback(CStateManager& mgr, const IGameHintGOC* hint, const IGameHintGOC* oldHint,
                             CAreaPrioritizedGameHintManager::EChangeType change);
  void UpdateTransition(const CStateManager& mgr, float dt);
  void UpdateAberration(const CStateManager& mgr);
  float GetIntensity(const CStateManager& mgr, const CChromaticAberrationGOC& hint, float time) const;
  float GetIntensity(const CStateManager& mgr, TUniqueId hint, float time) const;
  void BuildNodeIfNecessary();

  CAreaPrioritizedGameHintManager mHintManager;
  rstl::optional_object< STimedTransition< SAberration > > mTransition;
  SAberration mCurrent;
  rstl::ncrc_ptr< CSceneProxy > mScene;
  rstl::single_ptr< CChromaticAberrationContextSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mNode;
};
CHECK_SIZEOF(CChromaticAberrationManager, 0x988);
