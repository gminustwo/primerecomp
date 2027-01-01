#include "MetroidPrime/Components/CRelayRandomGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/CUniqueIdEnumerator.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRelayRandom.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_by_doubling.hpp"

static NScriptMsg::EScriptEvent skRelay = {0x180aa7b3};
static NScriptMsg::EScriptEvent skNone = {0};

// A message that may be sent. Those of one key go together.
struct SRelayMessage {
  inline SRelayMessage(uint key, NScriptMsg::EScriptAction action, TUniqueId target,
                       const rstl::rc_ptr< const SLdrActionPayload >& payload)
  : mKey(key)
  , mAction(action)
  , mTarget(target)
  , mPayload(payload) {}

  inline bool operator<(const SRelayMessage& other) const { return mKey < other.mKey; }

  uint mKey; // the target's entity, and the connection's number above it
  NScriptMsg::EScriptAction mAction;
  TUniqueId mTarget;
  rstl::rc_ptr< const SLdrActionPayload > mPayload;
};

struct SCompareKeys {
  inline bool operator()(const SRelayMessage& a, uint b) const { return a.mKey < b; }
  inline bool operator()(uint a, const SRelayMessage& b) const { return a < b.mKey; }
};

COMPONENT_CASTS_SOURCE(CRelayRandomGOC, 0x65e2349b)

COMPONENT_TYPE_SOURCE(CRelayRandomGOC, 0x65e2349b)

COMPONENT_INTERFACE_SOURCE(CRelayRandomGOC, 0x65e2349b)

void CRelayRandomGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
}

void CRelayRandomGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0xd509f1d3:
    OnAction_Action(mgr, msg);
    break;
  }
}

void CRelayRandomGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CRelayRandomGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CRelayRandomGOC::CRelayRandomGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mLastRelayed(0xffffffff) {}

CRelayRandomGOC::~CRelayRandomGOC() {}

void CRelayRandomGOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    RelayMessages(mgr, msg.GetOriginator());
  }
}

void CRelayRandomGOC::RelayMessages(CStateManager& mgr, const NScriptMsg::SOriginator& originator) {
  CGameArea& area = *EntityGOC()->GetArea();
  const SLdrRelayRandom& properties = Properties< SLdrRelayRandom >();
  if (properties.x1c_) {
    // Everything or nothing.
    if (area.Random().RangeI(0, 99) < properties.x8_) {
      QueueScriptMsgs(skRelay, mgr, originator);
    }
    return;
  }
  if (GetConnections().size() == 0) {
    return;
  }

  typedef rstl::growable_reserved_vector< SRelayMessage, 16 > TMessages;
  typedef rstl::growable_reserved_vector< uint, 16 > TKeys;
  TMessages messages;
  CStateManagerObject& objects = mgr.ObjectManager();
  for (const SConnection& connection : GetConnections()) {
    if (!(connection.mEvent == skRelay)) {
      continue;
    }
    CUniqueIdEnumerator ids = objects.GetUniqueIdListForConnection(connection.mTarget);
    while (ids.HasNext()) {
      const TUniqueId id = ids.GetNext();
      const CGameObjectComponent* const target = objects.ComponentById(id);
      if (target == nullptr || (!Properties< SLdrRelayRandom >().x1f_ && !target->IsReallyActive())) {
        continue;
      }
      const CGameObjectComponent* const component = objects.GetComponentById(id);
      const TUniqueId entity = component != nullptr ? component->GetEntityUniqueId() : kInvalidUniqueId;
      messages.reserve_by_double_for_push_back_if_overflowed();
      messages.push_back(SRelayMessage(uint(ushort(entity.GetRaw())) | uint(connection.x1c_) << 16, connection.mAction,
                                       target->GetUniqueId(), connection.mPayload));
    }
  }
  rstl::sort(messages.begin(), messages.end());

  TKeys keys;
  keys.reserve(messages.size());
  for (TMessages::const_iterator it = messages.begin(); it != messages.end();) {
    keys.push_back(it->mKey);
    it = rstl::upper_bound(it, TMessages::const_iterator(messages.end()), it->mKey, SCompareKeys());
  }
  const int count = keys.size();
  if (count > 0) {
    CRandom16& random = area.Random();
    int number;
    if (properties.x1d_) {
      const int percent = random.RangeI(properties.x14_, rstl::max_val(properties.x14_, properties.x18_));
      number = int(float(percent * count) / 100.f + 0.5f);
    } else {
      number = random.RangeI(properties.xc_, rstl::max_val(properties.xc_, properties.x10_));
    }
    if (number < count) {
      const TKeys all(keys);
      for (int i = 0; i < number; ++i) {
        int index;
        if (Properties< SLdrRelayRandom >().x1e_) {
          // None again before all of them had their turn.
          do {
            index = keys.size() < 2 ? 0 : random.RangeI(0, keys.size() - 1);
            const uint key = keys[index];
            if (rstl::find(mRelayed.begin(), mRelayed.end(), key) == mRelayed.end()) {
              rstl::reserve_by_doubling_for_push_back(mRelayed);
              mRelayed.push_back(key);
            } else {
              keys.erase(keys.begin() + index, keys.begin() + index + 1);
              index = -1;
              if (keys.empty()) {
                keys = all;
                mRelayed.clear();
              }
            }
          } while (index == -1);
        } else {
          do {
            index = random.RangeI(i, count - 1);
          } while (Properties< SLdrRelayRandom >().x20_ && keys[index] == mLastRelayed);
        }
        const uint key = keys[index];
        mLastRelayed = key;
        const rstl::pair< TMessages::const_iterator, TMessages::const_iterator > sent =
            rstl::equal_range(TMessages::const_iterator(messages.begin()), TMessages::const_iterator(messages.end()), key,
                              SCompareKeys());
        for (TMessages::const_iterator it = sent.first; it != sent.second; ++it) {
          area.QueueScriptMsg(CScriptMsg::CreateWithOriginator(it->mAction, GetUniqueId(), it->mTarget, originator,
                                                               it->mPayload, skNone));
        }
        keys[index] = all[i];
      }
    } else {
      for (const SRelayMessage& message : messages) {
        area.QueueScriptMsg(CScriptMsg::CreateWithOriginator(message.mAction, GetUniqueId(), message.mTarget,
                                                             originator, message.mPayload, skNone));
      }
    }
  }
}

COMPONENT_CONSTRUCT(CRelayRandomGOC)
COMPONENT_SIZE(CRelayRandomGOC)
