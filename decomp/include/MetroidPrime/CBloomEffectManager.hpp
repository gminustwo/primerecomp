#pragma once

#include "Kyoto/Graphics/CBloomContextSceneNodeProxy.hpp"
#include "MetroidPrime/CAreaPrioritizedGameHintManager.hpp"
#include "MetroidPrime/CTransitionTree.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CBloomEffectGOC;
class CBloomEffectHintGOC;

// Which bloom effect is on: the one next to the hint. They go over into each other.
class CBloomEffectManager {
public:
  CBloomEffectManager(const rstl::ncrc_ptr< CSceneProxy >& scene);
  ~CBloomEffectManager();

  void Update(CStateManager& mgr, float dt);
  void AddHintRequest(CStateManager& mgr, const CBloomEffectHintGOC& hint, TUniqueId sender);
  void RemoveHintRequest(CStateManager& mgr, const CBloomEffectHintGOC& hint, TUniqueId sender);
  void ReallyRemoveHint(CStateManager& mgr, const CBloomEffectHintGOC& hint, TUniqueId sender);
  TUniqueId GetCurrentHintId() const;

  inline void SetVisorEffectScale(float scale) { mVisorEffectScale = scale; } // guess

private:
  void OnHintChangedCallback(CStateManager& mgr, const IGameHintGOC* hint, const IGameHintGOC* oldHint,
                             CAreaPrioritizedGameHintManager::EChangeType change);
  void UpdateTransition(CStateManager& mgr, float dt);
  void UpdateBloomEffect(const CStateManager& mgr);
  CBloomEffectGOC* BloomEffectFromHint(CStateManager& mgr, const CBloomEffectHintGOC* hint);
  const CBloomEffectGOC* GetBloomEffectFromHint(const CStateManager& mgr, const CBloomEffectHintGOC* hint) const;
  static void ClearBloomEffectWeight(const STransition& transition, void* user);
  static void AccumulateBloomEffectWeight(TUniqueId id, float weight, void* user);
  void AccumulateBloomData(const STransition& transition, void* user);

  float mVisorEffectScale; // guess: see CVisorEffectManagerMP1
  CTransitionTree mTransitions;
  rstl::single_ptr< CBloomContextSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mNode;
  CAreaPrioritizedGameHintManager mHintManager;
};
CHECK_SIZEOF(CBloomEffectManager, 0x9a8);
