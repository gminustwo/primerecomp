#include "MetroidPrime/ScriptObjects/CScriptPlayerHintMP1.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Enemies/CMetroidPrimeRelayMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/TCastTo.hpp"

void* CScriptPlayerHintMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptPlayerHintMP1) {
    return const_cast< CScriptPlayerHintMP1* >(this);
  }
  return CActorMP1::TypesMatch(type);
}

CScriptPlayerHintMP1::CScriptPlayerHintMP1(const CEntityInfoMP1& info, const CTransform4f& xf, int priority,
                                           uint overrideFlags)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(kMT_NoStepLogic), CActorParametersMP1(), kInvalidUniqueId)
, mDeactivated(false)
, mPriority(priority)
, mOverrideFlags(overrideFlags)
, mActorId(kInvalidUniqueId) {}

CScriptPlayerHintMP1::~CScriptPlayerHintMP1() {}

TUniqueId CScriptPlayerHintMP1::GetSenderId() const { return mSenders.size() > 0 ? mSenders[0] : kInvalidUniqueId; }

void CScriptPlayerHintMP1::ClearSenders() { mSenders.clear(); }

void CScriptPlayerHintMP1::AddSender(TUniqueId id) {
  auto it = mSenders.begin();
  while (it != mSenders.end() && !(*it == id)) {
    ++it;
  }
  if (it != mSenders.end()) {
    return;
  }
  mSenders.push_back(id);
}

void CScriptPlayerHintMP1::RemoveSender(TUniqueId id, CStateManager&) {
  if (mSenders.empty()) {
    return;
  }
  auto it = mSenders.begin();
  while (it != mSenders.end() && !(*it == id)) {
    ++it;
  }
  if (it == mSenders.end()) {
    it = mSenders.begin(); // someone goes in any case
  }
  mSenders.erase(it, it + 1);
}

void CScriptPlayerHintMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  switch (msg) {
  case kSM_Deactivate:
  case kSM_Deleted:
    RemoveSender(sender, mgr);
    logic.GetPlayer()->DeletePlayerHint(GetUniqueId(), mgr);
    mDeactivated = true;
    break;
  case kSM_Increment:
    mActorId = kInvalidUniqueId;
    if ((mOverrideFlags & 0x4000) != 0) {
      const auto& connections = GetConnectionList();
      for (auto it = connections.begin(); it != connections.end(); ++it) {
        if (it->mEvent == TranslateScriptStateToEvent(kSS_Play, true)) {
          mActorId = logic.GetIdForScript(it->GetTarget());
          if (const CMetroidPrimeRelayMP1* const relay =
                  TCastToConstPtr< CMetroidPrimeRelayMP1 >(logic.GetObjectById(mActorId))) {
            mActorId = relay->GetMetroidPrimeExoId();
            break;
          }
        }
      }
    }
    break;
  default:
    break;
  }
  if (GetActive()) {
    CPlayerMP1* const player = logic.GetPlayer();
    switch (msg) {
    case kSM_Increment:
      AddSender(sender);
      player->AddPlayerHint(GetUniqueId(), mgr);
      mDeactivated = false;
      break;
    case kSM_Decrement:
      RemoveSender(sender, mgr);
      player->DeletePlayerHint(GetUniqueId(), mgr);
      break;
    default:
      break;
    }
  }
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);
}
