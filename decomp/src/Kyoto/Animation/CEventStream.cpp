#include "Kyoto/Animation/CEventStream.hpp"

#include "Kyoto/Animation/CActionData.hpp"
#include "Kyoto/Animation/CActionStream.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CGraphAnim.hpp"
#include "Kyoto/Animation/CGraphNodePath.hpp"

const float CEventStream::skEventTimeScale = 0.125f;

void CEventStream::SignalEvents(CChar& chr, const CGraphAnim* anim, const CGraphNodePath& path) const {
  CEventData* const events = chr.EventData();
  if (events == nullptr || path.IsSkipping()) {
    return;
  }
  for (uint i = 0; i < mCount; ++i) {
    if (!path.IsFading() || mEvents[i].IsForFading()) {
      events->AddEvent(mEvents[i], anim->GetId());
    }
  }
}

CEventStreamInst::CEventStreamInst(const CEventStream* stream) : mLoop(0), mOffset(0), mStream(stream) {}

void CEventStreamInst::Update(float time, int loop, CChar& chr, const CGraphAnim* anim, const CGraphNodePath& path) {
  const CEventStream* at = GetCurrent();
  if (mLoop < loop) {
    for (; at->GetCount() != 0; at = at->GetNext()) {
      at->SignalEvents(chr, anim, path);
      SetCurrent(at);
    }
    mLoop = loop;
    mOffset = 0;
    at = mStream;
  }
  while (at->GetTime() <= time) {
    at->SignalEvents(chr, anim, path);
    at = at->GetNext();
    SetCurrent(at);
  }
}

void CEventStreamInst::Skip(float time, int loop) {
  const CEventStream* at = GetCurrent();
  if (mLoop < loop) {
    mOffset = 0;
    at = mStream;
  }
  mLoop = loop;
  while (at->GetTime() < time) {
    at = at->GetNext();
    SetCurrent(at);
  }
}

float CEventStreamInst::FindUserEvent_Deprecate(const CChar& chr, uint event) {
  const CEventData* const events = chr.EventData();
  for (const CEventStream* at = GetCurrent(); at->GetCount() != 0; at = at->GetNext()) {
    if (events == nullptr) {
      continue;
    }
    for (uint i = 0; i < at->GetCount(); ++i) {
      const CActionStream* const action = events->GetActions()->GetAction(at->GetEvent(i));
      if (action->GetKind() == NFxOp::kAO_SignalUser && action->Get< uint >(1) == event) {
        return at->GetTime();
      }
    }
  }
  return -1.f;
}

// Whether one of the first events is one of the game's own.
bool find_user_event(const CChar& chr, const CEventStream* stream, uint event) {
  const CEventData* const events = chr.EventData();
  if (events == nullptr) {
    return false;
  }
  for (uint i = 0; i < stream->GetCount(); ++i) {
    const CActionStream* const action = events->GetActions()->GetAction(stream->GetEvent(i));
    if (action->GetKind() == NFxOp::kAO_SignalUser && action->Get< uint >(1) == event) {
      return true;
    }
  }
  return false;
}
