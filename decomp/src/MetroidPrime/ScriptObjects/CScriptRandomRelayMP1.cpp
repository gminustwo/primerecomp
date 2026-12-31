#include "MetroidPrime/ScriptObjects/CScriptRandomRelayMP1.hpp"

#include "Kyoto/CRandom16.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/pair.hpp"
#include "rstl/vector.hpp"

CScriptRandomRelayMP1::CScriptRandomRelayMP1(const CEntityInfoMP1& info, int sendSetSize,
                                             int sendSetVariance, bool percentSize)
: CEntityMP1(info)
, mSendSetSize(sendSetSize)
, mSendSetVariance(sendSetVariance)
, mPercentSize(percentSize) {
  if (percentSize && sendSetSize > 100) {
    mSendSetSize = 100;
  }
}

CScriptRandomRelayMP1::~CScriptRandomRelayMP1() {}

void CScriptRandomRelayMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                            CStateManager& mgr) {
  CEntityMP1::AcceptScriptMsg(msg, sender, mgr);
  if (msg == kSM_SetToZero && GetActive()) {
    SendLocalScriptMsgs(kSS_Zero, mgr);
  }
}

void CScriptRandomRelayMP1::SendLocalScriptMsgs(EScriptObjectState state, CStateManager& mgr) {
  typedef rstl::pair< CEntityMP1*, EScriptObjectMessage > TTarget;
  if (state != kSS_Zero) {
    SendScriptMsgs(state, mgr, kSM_None);
    return;
  }

  rstl::vector< TTarget > targets;
  targets.reserve(10);
  const NScriptMsg::EScriptEvent event = TranslateScriptStateToEvent(kSS_Zero, true);
  const SConnectionList& connections = GetConnectionList();
  for (auto it = connections.begin(); it != connections.end(); ++it) {
    if (it->mEvent == event) {
      CUniqueIdEnumerator ids = mgr.ObjectManager().GetUniqueIdListForConnection(it->GetTarget());
      while (ids.HasNext()) {
        CEntityMP1* entity = GameLogicMP1(mgr).ObjectById(ids.GetNext());
        if (entity != nullptr && entity->GetActive()) {
          const EScriptObjectMessage msg =
              entity->GetOwnerGOC()->TranslateScriptActionToMessage(it->mAction, true);
          if (msg != kSM_None) {
            targets.push_back(TTarget(entity, msg));
          }
        }
      }
    }
  }

  int count = mSendSetSize;
  if (mPercentSize) {
    count = int(float(mSendSetSize * targets.size()) / 100.f + 0.5f);
  }
  count += int(Area()->Random().Float() * 2.f * float(mSendSetVariance)) - mSendSetVariance;
  count = rstl::min_val(rstl::max_val(count, 0), 100);

  while (targets.size() > count) {
    const int remove = int(Area()->Random().Float() * float(targets.size()) * 0.99f);
    auto it = targets.begin();
    for (int i = 0; i < remove; ++i) {
      ++it;
      if (it == targets.end()) {
        break;
      }
    }
    if (it != targets.end()) {
      targets.erase(it);
    }
  }

  for (auto it = targets.begin(); it != targets.end(); ++it) {
    GameLogicMP1(mgr).DeliverScriptMsg(it->first, GetUniqueId(), it->second);
  }
}
