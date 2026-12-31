#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/ScriptTypes.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "types.h"

namespace NScriptMsg {

// Who set off a chain of messages. The names of the fields are guesses.
struct SOriginator {
  inline explicit SOriginator(TUniqueId id) : mId(id) {}
  inline SOriginator(TUniqueId id, const CTransform4f& xf) : mId(id), mTransform(xf) {}

  TUniqueId mId;
  rstl::optional_object< CTransform4f > mTransform; // where it was
};
CHECK_SIZEOF(SOriginator, 0x38);

} // namespace NScriptMsg

// One object telling another to do something. The names of the fields are guesses.
class CScriptMsg {
public:
  CScriptMsg(NScriptMsg::EScriptAction action, TUniqueId sender, TUniqueId target,
             const NScriptMsg::SOriginator& originator, const rstl::rc_ptr< const SLdrActionPayload >& payload,
             NScriptMsg::EScriptEvent event);
  ~CScriptMsg();

  static CScriptMsg Create(NScriptMsg::EScriptAction action, TUniqueId sender, TUniqueId target,
                           const rstl::rc_ptr< const SLdrActionPayload >& payload, NScriptMsg::EScriptEvent event);
  static CScriptMsg CreateWithOriginator(NScriptMsg::EScriptAction action, TUniqueId sender, TUniqueId target,
                                         const NScriptMsg::SOriginator& originator,
                                         const rstl::rc_ptr< const SLdrActionPayload >& payload,
                                         NScriptMsg::EScriptEvent event);
  static CScriptMsg Invalid();

  inline TUniqueId GetSender() const { return mSender; }
  inline TUniqueId GetTarget() const { return mTarget; }
  inline void SetTarget(TUniqueId target) { mTarget = target; }
  inline const NScriptMsg::SOriginator& GetOriginator() const { return mOriginator; }
  inline NScriptMsg::EScriptAction GetAction() const { return mAction; }
  inline NScriptMsg::EScriptEvent GetEvent() const { return mEvent; }
  inline const rstl::rc_ptr< const SLdrActionPayload >& GetPayload() const { return mPayload; }

private:
  TUniqueId mSender;
  TUniqueId mTarget;
  NScriptMsg::SOriginator mOriginator;
  NScriptMsg::EScriptAction mAction;
  NScriptMsg::EScriptEvent mEvent;
  rstl::rc_ptr< const SLdrActionPayload > mPayload;
};
CHECK_SIZEOF(CScriptMsg, 0x58);
