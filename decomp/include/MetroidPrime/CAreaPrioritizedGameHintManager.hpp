#pragma once

#include "MetroidPrime/CGameHintManager.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/array.hpp"
#include "types.h"

// Hints of the area the player is in come before those of the areas around it.
class CAreaPrioritizedGameHintManager {
public:
  enum EChangeType { // names are guesses
    kCT_Begin, // another hint, or the first
    kCT_End,   // back to one that was there before, or none
  };
  typedef TFunctorR< void, CStateManager&, const IGameHintGOC* const, const IGameHintGOC* const,
                     const EChangeType >
      THintChangedCallback; // the new hint, then the old one; null if there is none

  CAreaPrioritizedGameHintManager();
  virtual ~CAreaPrioritizedGameHintManager();

  void Update(CStateManager& mgr, float dt, const THintChangedCallback& callback);
  const CGameHintManager& GetHintManager(const IGameHintGOC& hint) const;
  CGameHintManager& HintManager(const IGameHintGOC& hint);
  void AddHintRequest(CStateManager& mgr, const IGameHintGOC& hint, TUniqueId sender);
  void RemoveHintRequest(CStateManager& mgr, const IGameHintGOC& hint, TUniqueId sender);
  void ReallyRemoveHint(CStateManager& mgr, const IGameHintGOC& hint, TUniqueId sender);
  TUniqueId GetCurrentHintId() const;
  void GetActiveHintIds(const CStateManager& mgr, rstl::vector< TUniqueId >& ids) const;

private:
  rstl::array< CGameHintManager, 32 > mHintManagers; // one for each area that can be loaded
  TUniqueId mCurrentHintId;
};
CHECK_SIZEOF(CAreaPrioritizedGameHintManager, 0x910);

// What all of its users have.
#define HINT_MANAGER_REQUESTS(Manager, Hint)                                                                           \
  void Manager::AddHintRequest(CStateManager& mgr, const Hint& hint, TUniqueId sender) {                               \
    mHintManager.AddHintRequest(mgr, hint, sender);                                                                    \
  }                                                                                                                    \
  void Manager::RemoveHintRequest(CStateManager& mgr, const Hint& hint, TUniqueId sender) {                            \
    mHintManager.RemoveHintRequest(mgr, hint, sender);                                                                 \
  }                                                                                                                    \
  void Manager::ReallyRemoveHint(CStateManager& mgr, const Hint& hint, TUniqueId sender) {                             \
    mHintManager.ReallyRemoveHint(mgr, hint, sender);                                                                  \
  }                                                                                                                    \
  TUniqueId Manager::GetCurrentHintId() const { return mHintManager.GetCurrentHintId(); }
