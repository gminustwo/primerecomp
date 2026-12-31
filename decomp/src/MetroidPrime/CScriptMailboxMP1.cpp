#include "MetroidPrime/CScriptMailboxMP1.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/InvalidIds.hpp"

struct SScriptMailboxMP1Check {
  CHECK_OFFSETOF(CScriptMailboxMP1, mSending, 0x18);
};

SMemoryRelayMailMessageMP1::SMemoryRelayMailMessageMP1(const CGuid& relay, const CGuid& target,
                                                       const CObjectId& area,
                                                       NScriptMsg::EScriptAction action,
                                                       bool sendOnce, EScriptObjectMessage message)
: mRelay(relay)
, mTarget(target)
, mTargetArea(area)
, mAction(action)
, mMessage(message)
, mSendOnce(sendOnce) {}

SMemoryRelayMailMessageMP1::SMemoryRelayMailMessageMP1(CInputStream& in, uint version)
: mRelay(in)
, mTarget(in)
, mTargetArea(CObjectId::Invalid())
, mAction{in.ReadUint32()}
, mMessage(kSM_None)
, mSendOnce(in.ReadBool()) {}

void SMemoryRelayMailMessageMP1::PutTo(COutputStream& out) const {
  mRelay.PutTo(out);
  mTarget.PutTo(out);
  out.WriteUint32(mAction.mValue);
  out.WriteBool(mSendOnce);
}

bool operator==(const SMemoryRelayMailMessageMP1& a, const SMemoryRelayMailMessageMP1& b) {
  return a.mRelay == b.mRelay && a.mTarget == b.mTarget && a.mAction == b.mAction;
}

CScriptMailboxMP1::CScriptMailboxMP1() : mSendIndex(0), mSending(false) {}

CScriptMailboxMP1::CScriptMailboxMP1(CInputStream& in, uint version)
: mSendIndex(0), mSending(false) {
  const int count = in.ReadInt32();
  mMessages.reserve(ulong(long(count)));
  for (int i = 0; i < count; ++i) {
    mMessages.push_back(SMemoryRelayMailMessageMP1(in, version));
  }
}

CScriptMailboxMP1::~CScriptMailboxMP1() {}

void CScriptMailboxMP1::PutTo(COutputStream& out) const { mMessages.PutTo(out); }

void CScriptMailboxMP1::SendMsgsForArea(CStateManager& mgr, const CObjectId& area) {
  mSending = true;
  mSendIndex = 0;
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CStateManagerObject& objects = mgr.GetObjectManager();
  while (mSendIndex < ulong(long(mMessages.size()))) {
    if (mMessages.data()[mSendIndex].mTargetArea == CObjectId::Invalid()) {
      const TUniqueId target =
          objects.GetUniqueIdForEditorId(mMessages.data()[mSendIndex].mTarget);
      const CGameObjectComponent* component =
          target != kInvalidUniqueId ? objects.GetComponentById(target) : nullptr;
      if (const CEntityGOC* entity = component != nullptr ? component->EntityGOC() : nullptr) {
        mMessages.data()[mSendIndex].mTargetArea = entity->GetAreaAssetId();
        if (const CEntityMP1* object = logic.GetObjectByEntityGOC(*entity)) {
          mMessages.data()[mSendIndex].mMessage = object->__TranslateScriptActionToMessage_SELF(
              mMessages.data()[mSendIndex].mAction, true);
        } else if (logic.GetObjectByEntityGOCEvenOutOfLookup(*entity) == nullptr) {
          mMessages.erase(mMessages.begin() + long(mSendIndex));
          continue;
        }
      }
    }
    if (mMessages.data()[mSendIndex].mTargetArea == area) {
      const TUniqueId relay = objects.GetUniqueIdForEditorId(mMessages.data()[mSendIndex].mRelay);
      const SMemoryRelayMailMessageMP1& message = mMessages.data()[mSendIndex];
      logic.SendScriptMsg(relay, message.mTarget, message.mMessage, kSS_Any);
      if (mMessages.data()[mSendIndex].mSendOnce) {
        mMessages.erase(mMessages.begin() + long(mSendIndex));
        continue;
      }
    }
    ++mSendIndex;
  }
  mSending = false;
}

void CScriptMailboxMP1::AddMemoryRelayMessage(const SMemoryRelayMailMessageMP1& message) {
  for (const SMemoryRelayMailMessageMP1& other : mMessages) {
    if (other == message) {
      return;
    }
  }
  if (uint(mMessages.size() + 1) > uint(mMessages.capacity())) {
    mMessages.reserve(ulong(long(mMessages.capacity()) + 32));
  }
  mMessages.push_back(message);
}

void CScriptMailboxMP1::RemoveMemoryRelayMessage(CGuid relay) {
  for (ulong i = 0; i < ulong(long(mMessages.size()));) {
    if (mMessages.data()[i].mRelay != relay) {
      ++i;
    } else if (!mSending || i > mSendIndex) {
      mMessages.erase(mMessages.begin() + long(i));
    } else if (i == mSendIndex) {
      mMessages.data()[i].mSendOnce = true;
      ++i;
    } else {
      mMessages.erase(mMessages.begin() + long(i));
      --mSendIndex;
    }
  }
}
