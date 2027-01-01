#include "MetroidPrime/CScriptMsgQueue.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"

static NScriptMsg::EScriptAction skDelete = {'XDEL'};

// Room for that many in all, in powers of two.
template < typename T >
static inline void ReserveAtLeast(rstl::vector< T >& items, ulong count) {
  if (count <= items.capacity()) {
    return;
  }
  ulong capacity = items.capacity() == 0 ? 1 : items.capacity() * 2;
  while (capacity < count) {
    capacity *= 2;
  }
  items.reserve(capacity);
}

CScriptMsgQueue::CScriptMsgQueue(uint maxMsgs, EPumpMessagesOverTime overTime)
: mPadding{0, 100, 0}, mMaxMsgs(maxMsgs), mOverTime(overTime), mPumping(false) {
  Shrink();
  mCallbacks.reserve(2);
}

void CScriptMsgQueue::QueueScriptMsg(const CScriptMsg& msg) {
  if (mPumping) {
    ReserveAtLeast(mNewMsgs, mNewMsgs.size() + 1);
    mNewMsgs.push_back(msg);
  } else {
    mMsgs.push_back(msg);
  }
}

void CScriptMsgQueue::ConnectOneTimePumpScriptMsgsCallback(const TFunctorR< void, CStateManager& >& callback) {
  ReserveAtLeast(mCallbacks, mCallbacks.size() + 1);
  mCallbacks.push_back(callback);
}

bool CScriptMsgQueue::PumpScriptMsgs(CStateManager& mgr, EForceAllowMsgPumping) {
  uint count = 0;
  do {
    mPumping = true;
    while (!mMsgs.empty() && count <= mMaxMsgs) {
      CScriptMsg msg(*mMsgs.begin());
      mMsgs.pop_front();
      HandleScriptMsg(mgr, msg);
      for (int i = mNewMsgs.size(); i-- > 0;) {
        mMsgs.push_front(mNewMsgs[i]);
      }
      mNewMsgs.clear();
      ++count;
    }
    mPumping = false;
    if (mOverTime == kPMOT_Yes && count >= mMaxMsgs) {
      return true;
    }
    if (!mCallbacks.empty()) {
      rstl::vector< TFunctorR< void, CStateManager& > > callbacks;
      callbacks.reserve(2);
      callbacks.swap(mCallbacks);
      for (const TFunctorR< void, CStateManager& >& callback : callbacks) {
        callback(mgr);
      }
    }
  } while ((!mCallbacks.empty() || !mMsgs.empty()) && count <= mMaxMsgs);
  // Halfway between a hundred and what there was.
  mPadding.mAtLeast = 100 + (mPadding.mAtLeast + count - 100) / 2;
  return false;
}

void CScriptMsgQueue::HandleScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  CStateManagerObject& objects = mgr.ObjectManager();
  CGameObjectComponent* target = objects.ComponentById(msg.GetTarget());
  if (target == nullptr) {
    return;
  }
  if (msg.GetAction() == skDelete && target->EntityGOC()->GetGeneration().mMode == NGeneration::kGM_Pooled) {
    if (CEntityGOC* entity = CEntityGOC::CastToPtr(target)) {
      entity->PoolObject(mgr, msg, CEntityGOC::kUI_Yes);
      return;
    }
  }
  target->AcceptScriptMsg(mgr, msg);
  if (!(msg.GetAction() == skDelete)) {
    return;
  }

  if (CEntityGOC* entity = CEntityGOC::CastToPtr(target)) {
    // Its components go with it.
    for (TUniqueId id : entity->GetComponentIds()) {
      if (CGameObjectComponent* component = objects.ComponentById(id)) {
        component->AcceptScriptMsg(mgr, CScriptMsg::Create(skDelete, entity->GetUniqueId(), id,
                                                           rstl::rc_ptr< const SLdrActionPayload >(),
                                                           msg.GetEvent()));
      }
    }
    for (TUniqueId id : entity->GetComponentIds()) {
      if (CGameObjectComponent* component = objects.ComponentByIdEvenIfInLimbo(id)) {
        objects.MoveComponentToGraveYard(component);
      }
    }
  } else if (msg.GetSender() != target->GetEntityUniqueId()) {
    if (CEntityGOC* owner = CEntityGOC::CastToPtr(objects.ComponentById(target->GetEntityUniqueId()))) {
      owner->RemoveComponentRequest(mgr, target->GetUniqueId());
    }
  }
  objects.MoveComponentToGraveYard(target);
}

void CScriptMsgQueue::PumpAllDeleteScriptMsgs(CStateManager& mgr) {
  while (!mMsgs.empty()) {
    CScriptMsg msg(*mMsgs.begin());
    mMsgs.pop_front();
    if (msg.GetAction() == skDelete) {
      HandleScriptMsg(mgr, msg);
    }
  }
}
