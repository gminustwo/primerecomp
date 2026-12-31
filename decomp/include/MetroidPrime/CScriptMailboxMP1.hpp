#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/ScriptTypes.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;
class CStateManager;

// A message for an area that may not be loaded.
struct SMemoryRelayMailMessageMP1 {
  SMemoryRelayMailMessageMP1(const CGuid& relay, const CGuid& target, const CObjectId& area,
                             NScriptMsg::EScriptAction action, bool sendOnce,
                             EScriptObjectMessage message);
  SMemoryRelayMailMessageMP1(CInputStream& in, uint version);
  void PutTo(COutputStream& out) const;

  CGuid mRelay;
  CGuid mTarget;
  CObjectId mTargetArea; // invalid until the target was there once
  NScriptMsg::EScriptAction mAction;
  EScriptObjectMessage mMessage;
  bool mSendOnce;
};
CHECK_SIZEOF(SMemoryRelayMailMessageMP1, 0x38);
bool operator==(const SMemoryRelayMailMessageMP1& a, const SMemoryRelayMailMessageMP1& b);

// The messages that the relays of a world keep for its areas.
class CScriptMailboxMP1 {
public:
  CScriptMailboxMP1();
  CScriptMailboxMP1(CInputStream& in, uint version);
  ~CScriptMailboxMP1();
  void PutTo(COutputStream& out) const;

  void SendMsgsForArea(CStateManager& mgr, const CObjectId& area);
  void AddMemoryRelayMessage(const SMemoryRelayMailMessageMP1& message);
  void RemoveMemoryRelayMessage(CGuid relay);

private:
  friend struct SScriptMailboxMP1Check;

  rstl::vector< SMemoryRelayMailMessageMP1 > mMessages;
  ulong mSendIndex; // what the message being sent does may remove some
  bool mSending;
};
CHECK_SIZEOF(CScriptMailboxMP1, 0x20);
