#pragma once

#include "MetroidPrime/CGameHint.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "rstl/pair.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CStateManager;
class IGameHintGOC;

// Keeps the hints that were asked for, those of the highest priority first, and picks one of them.
class CGameHintManager {
public:
  CGameHintManager(const rstl::string& name = rstl::string());
  virtual ~CGameHintManager();
  virtual void Reset(CStateManager& mgr);
  virtual bool UseHint(const CGameHint* hint, CStateManager& mgr);
  virtual void OnNoHintsLeft(CStateManager& mgr, IGameHintGOC* last);
  virtual bool CompareAndUseNewHint(const CGameHint* hint, CStateManager& mgr);
  virtual void OnCurrentHintRemoved(IGameHintGOC* hint, CStateManager& mgr);
  virtual void OnHintAdded(IGameHintGOC* hint, CStateManager& mgr);
  virtual void OnHintRemoved(IGameHintGOC* hint, CStateManager& mgr);
  virtual void OnHintInvalidated(CStateManager& mgr, TUniqueId id);

  void UpdateHints(float dt, CStateManager& mgr);
  void AddScriptHint(TUniqueId hint, TUniqueId sender, CStateManager& mgr);
  void DeleteScriptHint(TUniqueId hint, TUniqueId sender, CStateManager& mgr);
  void ReallyRemoveScriptHint(TUniqueId hint, CStateManager& mgr, TUniqueId sender);
  void DeleteAllHints(CStateManager& mgr);

  const CGameHint* GetCurrentGameHint() const;
  CGameHint* CurrentGameHint();
  const CGameHint* GetGameHint(TUniqueId id) const;
  CGameHint* GameHint(TUniqueId id);
  const IGameHintGOC* GetCurrentHint(const CStateManager& mgr) const;
  bool IsHintActive(const CStateManager& mgr) const;
  bool IsHintInActiveList(const TUniqueId& id) const;
  bool WasHintAddedThisFrame(const TUniqueId& id) const;
  void GetActiveHintIds(rstl::vector< TUniqueId >& ids) const;

  // The game inlines this; the name is a guess.
  inline TUniqueId GetCurrentHintId() const { return mCurrentHintId; }

protected:
  typedef rstl::pair< int, CGameHint > THint;                 // by priority
  typedef rstl::pair< TUniqueId, TUniqueId > THintSender;     // the hint, and who asked

  static bool CheckIdInList(const rstl::vector< THintSender >& hints, TUniqueId id);
  static bool CheckIdInActiveList(const rstl::vector< THint >& hints, TUniqueId id);

  void ResetActiveHints();
  void ResetDeletedHints();
  void ResetNewHints();
  void InvalidateCurrentHint();
  bool ProcessDeletedHints(CStateManager& mgr);
  void AddActiveHint(const CGameHint& hint);
  bool ProcessNewHints(CStateManager& mgr);
  bool ValidateActiveHints(float dt, CStateManager& mgr);

  uint mFrame; // guess: the game's at the last update
  TUniqueId mCurrentHintId;
  int mCurrentPriority;
  rstl::vector< THint > mActiveHints;
  rstl::vector< THintSender > mDeletedHints;
  rstl::vector< THintSender > mNewHints;
};
CHECK_SIZEOF(CGameHintManager, 0x48);
