#pragma once

#include "MetroidPrime/CAreaPrioritizedGameHintManager.hpp"
#include "MetroidPrime/CTransitionTree.hpp"
#include "types.h"

class CColorGradeGOC;
class CColorGradeHintGOC;

// Which color grading is on: the one next to the hint. They go over into each other.
class CColorGradeManager {
public:
  CColorGradeManager();
  ~CColorGradeManager();

  void Update(CStateManager& mgr, float dt);
  void AddHintRequest(CStateManager& mgr, const CColorGradeHintGOC& hint, TUniqueId sender);
  void RemoveHintRequest(CStateManager& mgr, const CColorGradeHintGOC& hint, TUniqueId sender);
  void ReallyRemoveHint(CStateManager& mgr, const CColorGradeHintGOC& hint, TUniqueId sender);
  TUniqueId GetCurrentHintId() const;

private:
  void OnHintChangedCallback(CStateManager& mgr, const IGameHintGOC* hint, const IGameHintGOC* oldHint,
                             CAreaPrioritizedGameHintManager::EChangeType change);
  void UpdateTransition(CStateManager& mgr, float dt);
  static void ClearColorGradeWeight(const STransition& transition, void* user);
  static void AccumulateColorGradeWeight(TUniqueId id, float weight, void* user);
  CColorGradeGOC* ColorGradeFromHint(CStateManager& mgr, const CColorGradeHintGOC* hint);
  const CColorGradeGOC* GetColorGradeFromHint(const CStateManager& mgr, const CColorGradeHintGOC* hint) const;

  CAreaPrioritizedGameHintManager mHintManager;
  CTransitionTree mTransitions;
};
CHECK_SIZEOF(CColorGradeManager, 0x998);
