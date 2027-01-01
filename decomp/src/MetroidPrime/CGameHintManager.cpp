#include "MetroidPrime/CGameHintManager.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/IGameHintGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameHintData.hpp"
#include "rstl/algorithm.hpp"

static const int kHintCount = 8; // guess: how many the lists hold without growing

// Empties a list and gives back the memory of one that has grown.
template < typename T >
static inline void ResetList(rstl::vector< T >& list) {
  list.clear();
  if (uint(list.capacity()) > uint(kHintCount)) {
    list = rstl::vector< T >();
    list.reserve(kHintCount);
  }
}

// Makes room for one more.
template < typename T >
static inline void GrowList(rstl::vector< T >& list) {
  if (uint(list.capacity()) < uint(list.size() + 1)) {
    list.reserve(ulong(list.capacity()) + kHintCount);
  }
}

static inline bool HigherPriority(const rstl::pair< int, CGameHint >& hint, int priority) {
  return hint.first > priority;
}

CGameHintManager::CGameHintManager(const rstl::string&)
: mFrame(0), mCurrentHintId(kInvalidUniqueId), mCurrentPriority(-1) {
  ResetActiveHints();
  ResetDeletedHints();
  ResetNewHints();
}

void CGameHintManager::ResetActiveHints() { ResetList(mActiveHints); }

void CGameHintManager::ResetDeletedHints() { ResetList(mDeletedHints); }

void CGameHintManager::ResetNewHints() { ResetList(mNewHints); }

CGameHintManager::~CGameHintManager() {}

const CGameHint* CGameHintManager::GetCurrentGameHint() const {
  return mActiveHints.empty() ? nullptr : &mActiveHints.front().second;
}

CGameHint* CGameHintManager::CurrentGameHint() {
  return mActiveHints.empty() ? nullptr : &mActiveHints.front().second;
}

const CGameHint* CGameHintManager::GetGameHint(TUniqueId id) const {
  for (rstl::vector< THint >::const_iterator it = mActiveHints.begin(); it != mActiveHints.end(); ++it) {
    if (it->second.GetHintId() == id) {
      return &it->second;
    }
  }
  return nullptr;
}

CGameHint* CGameHintManager::GameHint(TUniqueId id) {
  for (rstl::vector< THint >::iterator it = mActiveHints.begin(); it != mActiveHints.end(); ++it) {
    if (it->second.GetHintId() == id) {
      return &it->second;
    }
  }
  return nullptr;
}

bool CGameHintManager::UseHint(const CGameHint* hint, CStateManager& mgr) {
  if (mgr.ObjectManager().ComponentById(hint->GetHintId()) == nullptr) {
    return false;
  }
  if (mCurrentHintId != hint->GetHintId()) {
    mCurrentHintId = hint->GetHintId();
    mCurrentPriority = hint->GetPriority();
  }
  return true;
}

void CGameHintManager::InvalidateCurrentHint() {
  mCurrentHintId = kInvalidUniqueId;
  mCurrentPriority = -1;
}

bool CGameHintManager::ProcessDeletedHints(CStateManager& mgr) {
  bool removedCurrent = false;
  if (!mDeletedHints.empty()) {
    for (rstl::vector< THintSender >::iterator request = mDeletedHints.begin();
         request != mDeletedHints.end(); ++request) {
      const TUniqueId id = request->first;
      IGameHintGOC* const component =
          IGameHintGOC::CastInterface(mgr.ObjectManager().ComponentById(id));
      bool found = false;
      for (rstl::vector< THint >::iterator it = mActiveHints.begin(); it != mActiveHints.end(); ++it) {
        CGameHint& hint = it->second;
        if (hint.GetHintId() == id) {
          hint.RemoveSender(request->second, mgr);
          found = true;
        }
        if (found && (!hint.HasSenders() || hint.GetForceRemoval())) {
          mActiveHints.erase(it);
          if (id == mCurrentHintId) {
            OnCurrentHintRemoved(component, mgr);
            removedCurrent = true;
          } else {
            OnHintRemoved(component, mgr);
          }
          break;
        }
      }
    }
    ResetDeletedHints();
  }
  return removedCurrent;
}

void CGameHintManager::AddActiveHint(const CGameHint& hint) {
  GrowList(mActiveHints);
  THint item(hint.GetPriority(), hint);
  mActiveHints.emplace(
      rstl::lower_bound(mActiveHints.begin(), mActiveHints.end(), item.first, HigherPriority),
      rstl::move(item));
}

bool CGameHintManager::ProcessNewHints(CStateManager& mgr) {
  bool added = false;
  if (!mNewHints.empty()) {
    for (rstl::vector< THintSender >::iterator request = mNewHints.begin();
         request != mNewHints.end(); ++request) {
      const TUniqueId id = request->first;
      IGameHintGOC* const component =
          IGameHintGOC::CastInterface(mgr.ObjectManager().ComponentById(id));
      if (component == nullptr) {
        continue;
      }

      // Asked for again before it was gone: it stays, only without the one who had taken it back.
      TUniqueId deletedSender = kInvalidUniqueId;
      bool wasDeleted = false;
      for (rstl::vector< THintSender >::iterator it = mDeletedHints.begin(); it != mDeletedHints.end();
           ++it) {
        if (it->first == id) {
          deletedSender = it->second;
          mDeletedHints.erase(it);
          if (mDeletedHints.empty()) {
            ResetDeletedHints();
          }
          wasDeleted = true;
          break;
        }
      }

      bool found = false;
      for (rstl::vector< THint >::iterator it = mActiveHints.begin(); it != mActiveHints.end(); ++it) {
        if (it->second.GetHintId() != id) {
          continue;
        }
        CGameHint& hint = it->second;
        const uint senders = uint(hint.GetSenderCount());
        hint.AddSender(request->second);
        hint.SetFrame(mFrame);
        hint.SetForceRemoval(false);
        if (wasDeleted && senders < uint(hint.GetSenderCount())) {
          hint.RemoveSender(deletedSender, mgr);
        }
        // To the front of those with the same priority
        while (it != mActiveHints.begin()) {
          const rstl::vector< THint >::iterator before = it - 1;
          if (before->first != it->first) {
            break;
          }
          rstl::swap(it->second, before->second);
          it = before;
          added = true;
        }
        found = true;
        break;
      }

      if (!found && !wasDeleted) {
        CGameHint hint(id, component->GetHintData().mPriority, mFrame);
        hint.AddSender(request->second);
        AddActiveHint(hint);
        OnHintAdded(component, mgr);
        added = true;
      }
    }
    ResetNewHints();
  }
  return added;
}

bool CGameHintManager::ValidateActiveHints(float, CStateManager& mgr) {
  bool lostCurrent = false;
  for (rstl::vector< THint >::iterator it = mActiveHints.begin(); it != mActiveHints.end();) {
    const TUniqueId id = it->second.GetHintId();
    if (IGameHintGOC::CastInterface(mgr.ObjectManager().ComponentById(id)) == nullptr) {
      it = mActiveHints.erase(it);
      OnHintInvalidated(mgr, id);
      lostCurrent = lostCurrent || id == mCurrentHintId;
    } else {
      ++it;
    }
  }
  return lostCurrent;
}

void CGameHintManager::UpdateHints(float dt, CStateManager& mgr) {
  mFrame = uint(mgr.GetFrameCount());
  const bool lostCurrent = ValidateActiveHints(dt, mgr);
  const bool added = ProcessNewHints(mgr);
  const bool removedCurrent = ProcessDeletedHints(mgr);
  if (!lostCurrent && !added && !removedCurrent) {
    return;
  }

  if ((lostCurrent || removedCurrent) && mActiveHints.empty()) {
    IGameHintGOC* const last =
        IGameHintGOC::CastInterface(mgr.ObjectManager().ComponentById(mCurrentHintId));
    InvalidateCurrentHint();
    OnNoHintsLeft(mgr, last);
    ResetActiveHints();
    return;
  }

  const CGameHint* const hint = &mActiveHints.front().second;
  if (IGameHintGOC::CastInterface(mgr.ObjectManager().ComponentById(hint->GetHintId())) != nullptr) {
    if (mActiveHints.size() == 1) {
      UseHint(hint, mgr);
    } else {
      CompareAndUseNewHint(hint, mgr);
    }
  }
}

bool CGameHintManager::CheckIdInList(const rstl::vector< THintSender >& hints, TUniqueId id) {
  for (rstl::vector< THintSender >::const_iterator it = hints.begin(); it != hints.end(); ++it) {
    if (it->first == id) {
      return true;
    }
  }
  return false;
}

bool CGameHintManager::CheckIdInActiveList(const rstl::vector< THint >& hints, TUniqueId id) {
  for (rstl::vector< THint >::const_iterator it = hints.begin(); it != hints.end(); ++it) {
    if (it->second.GetHintId() == id) {
      return true;
    }
  }
  return false;
}

void CGameHintManager::AddScriptHint(TUniqueId hint, TUniqueId sender, CStateManager& mgr) {
  if (IGameHintGOC::CastInterface(mgr.ObjectManager().ComponentById(hint)) != nullptr) {
    GrowList(mNewHints);
    mNewHints.push_back(THintSender(hint, sender));
  }
}

void CGameHintManager::ReallyRemoveScriptHint(TUniqueId hint, CStateManager& mgr, TUniqueId sender) {
  if (IGameHintGOC::CastInterface(mgr.ObjectManager().ComponentById(hint)) == nullptr) {
    return;
  }
  if (!CheckIdInList(mDeletedHints, hint)) {
    if (!CheckIdInActiveList(mActiveHints, hint) && !CheckIdInList(mNewHints, hint)) {
      return;
    }
    if (mDeletedHints.size() == mDeletedHints.capacity()) {
      GrowList(mDeletedHints);
    }
    mDeletedHints.push_back(THintSender(hint, sender));
  }
  if (CGameHint* const active = GameHint(hint)) {
    active->SetForceRemoval(true);
  }
}

void CGameHintManager::DeleteScriptHint(TUniqueId hint, TUniqueId sender, CStateManager& mgr) {
  if (IGameHintGOC::CastInterface(mgr.ObjectManager().ComponentById(hint)) != nullptr) {
    if (mDeletedHints.size() == mDeletedHints.capacity()) {
      GrowList(mDeletedHints);
    }
    mDeletedHints.push_back(THintSender(hint, sender));
  }
}

const IGameHintGOC* CGameHintManager::GetCurrentHint(const CStateManager& mgr) const {
  return IGameHintGOC::CastInterface(mgr.GetObjectManager().GetComponentById(mCurrentHintId));
}

bool CGameHintManager::IsHintActive(const CStateManager& mgr) const {
  return !mActiveHints.empty() && GetCurrentHint(mgr) != nullptr;
}

void CGameHintManager::DeleteAllHints(CStateManager& mgr) {
  for (rstl::vector< THint >::iterator it = mActiveHints.begin(); it != mActiveHints.end(); ++it) {
    if (IGameHintGOC* const hint = IGameHintGOC::CastInterface(
            mgr.ObjectManager().ComponentById(it->second.GetHintId()))) {
      OnHintRemoved(hint, mgr);
    }
  }
  ProcessDeletedHints(mgr);
  ResetDeletedHints();
}

void CGameHintManager::Reset(CStateManager& mgr) {
  DeleteAllHints(mgr);
  ResetActiveHints();
  ResetNewHints();
  InvalidateCurrentHint();
}

bool CGameHintManager::IsHintInActiveList(const TUniqueId& id) const {
  bool found = false;
  for (rstl::vector< THint >::const_iterator it = mActiveHints.begin(); it != mActiveHints.end(); ++it) {
    if (it->second.GetHintId() == id) {
      found = true;
      break;
    }
  }
  return found;
}

bool CGameHintManager::WasHintAddedThisFrame(const TUniqueId& id) const {
  for (rstl::vector< THint >::const_iterator it = mActiveHints.begin(); it != mActiveHints.end(); ++it) {
    if (it->second.GetHintId() == id) {
      return it->second.GetFrame() == mFrame;
    }
  }
  return false;
}

void CGameHintManager::OnNoHintsLeft(CStateManager&, IGameHintGOC*) {}

bool CGameHintManager::CompareAndUseNewHint(const CGameHint* hint, CStateManager& mgr) {
  const bool different = mCurrentHintId != hint->GetHintId();
  if (different) {
    UseHint(hint, mgr);
  }
  return different;
}

void CGameHintManager::OnCurrentHintRemoved(IGameHintGOC* hint, CStateManager& mgr) {
  if (hint != nullptr) {
    hint->NotifyHintRemoved(mgr);
  }
}

void CGameHintManager::OnHintAdded(IGameHintGOC* hint, CStateManager& mgr) {
  if (hint != nullptr) {
    hint->NotifyHintAdded(mgr);
  }
}

void CGameHintManager::OnHintRemoved(IGameHintGOC* hint, CStateManager& mgr) {
  if (hint != nullptr) {
    hint->NotifyHintRemoved(mgr);
  }
}

void CGameHintManager::OnHintInvalidated(CStateManager&, TUniqueId) {}

void CGameHintManager::GetActiveHintIds(rstl::vector< TUniqueId >& ids) const {
  ids.clear();
  ids.reserve(ulong(mActiveHints.size()));
  for (rstl::vector< THint >::const_iterator it = mActiveHints.begin(); it != mActiveHints.end(); ++it) {
    ids.push_back(it->second.GetHintId());
  }
}
