#pragma once

#include "Kyoto/Graphics/CBacklightContextSceneNodeProxy.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "MetroidPrime/CAreaPrioritizedGameHintManager.hpp"
#include "MetroidPrime/STimedTransition.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CBacklightGOC;

// Which backlight is on.
class CBacklightManager {
public:
  CBacklightManager();
  ~CBacklightManager();

  void Update(CStateManager& mgr, float dt);
  void AddHintRequest(CStateManager& mgr, const CBacklightGOC& hint, TUniqueId sender);
  void RemoveHintRequest(CStateManager& mgr, const CBacklightGOC& hint, TUniqueId sender);
  void ReallyRemoveHint(CStateManager& mgr, const CBacklightGOC& hint, TUniqueId sender);
  TUniqueId GetCurrentHintId() const;

private:
  struct SCoefficients { // the names are guesses
    inline SCoefficients()
    : mTop(NRenderDebugDefaults::skBacklightTop), mBack(NRenderDebugDefaults::skBacklightBack) {}
    inline SCoefficients(float top, float back) : mTop(top), mBack(back) {}

    float mTop;
    float mBack;
  };

  void OnHintChangedCallback(CStateManager& mgr, const IGameHintGOC* hint, const IGameHintGOC* oldHint,
                             CAreaPrioritizedGameHintManager::EChangeType change);
  void UpdateTransition(const CStateManager& mgr, float dt);
  void UpdateBacklight(const CStateManager& mgr);

  CAreaPrioritizedGameHintManager mHintManager;
  rstl::optional_object< STimedTransition< SCoefficients > > mTransition;
  SCoefficients mCurrent;
  rstl::single_ptr< CBacklightContextSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mNode;
};
CHECK_SIZEOF(CBacklightManager, 0x940);
