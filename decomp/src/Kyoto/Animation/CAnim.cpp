#include "Kyoto/Animation/CAnim.hpp"

#include "Kyoto/Animation/CAnimCompStream.hpp"
#include "Kyoto/Animation/CAnimGrid.hpp"
#include "Kyoto/Animation/CAnimSequence.hpp"
#include "Kyoto/Animation/CAnimTrans.hpp"
#include "Kyoto/Animation/CEventStream.hpp"
#include "Kyoto/Streams/CDataStream.hpp"

CAnim::SBaseInfo::SBaseInfo(CDataStream& in)
: mType(0), mId(0), mChannel(0), mAdditive(false), x5_1_(false), x5_2_(false), mHasLoop(false), mLoop(false) {
  mType = in.ReadUInt8();
  mChannel = in.ReadUInt8();
  mId = in.ReadInt16();
  mAdditive = in.ReadBool();
  x5_1_ = in.ReadBool();
  if (x5_1_) {
    x5_2_ = in.ReadBool();
  }
  mHasLoop = in.ReadBool();
  if (mHasLoop) {
    mLoop = in.ReadBool();
  }
  mName.Load(in);
}

CAnim::SBaseInfo::SBaseInfo(const CPooledName& name, NAnim::EAnimType type, short id, uchar channel, bool additive)
: mType(type)
, mId(id)
, mChannel(channel)
, mAdditive(additive)
, x5_1_(false)
, x5_2_(false)
, mHasLoop(false)
, mLoop(false)
, mName(CPooledName::kCC_Copy, name) {}

CAnim::CAnim(const SBaseInfo& info)
: mChannel(info.mChannel)
, mType(info.mType)
, mAdditive(info.mAdditive)
, x9_8_(info.x5_1_)
, x9_9_(info.x5_2_)
, mHasLoop(info.mHasLoop)
, mLoop(info.mLoop)
, mId(info.mId)
, mRefCount(1)
, mName(CPooledName::kCC_Copy, info.mName) {}

CAnim::~CAnim() {}

CAnim* CAnim::Load(CDataStream& in) {
  const SBaseInfo info(in);
  switch (info.mType) {
  case NAnim::kAT_Stream:
    return CAnimCompStream::Load(in, info);
  case NAnim::kAT_Sequence:
    return CAnimSequence::Load(in, info);
  case NAnim::kAT_Grid:
    return CAnimGrid::Load(in, info);
  default:
    return nullptr;
  }
}

void CAnim::InternalDelete(CAnim* anim) { delete anim; }

CGraphNode* CAnim::Fade(CChar& chr, const CAnimParms& parms) const { return GetFade()->Transition(chr, parms); }

CTime32 CAnim::FindUserEvent_Deprecated(const CChar& chr, const CAnim* anim, uint event) {
  if (anim->GetType() == NAnim::kAT_Stream) {
    if (const CEventStream* events = anim->GetEventStream()) {
      const float time = CEventStreamInst(events).FindUserEvent_Deprecate(chr, event);
      if (time >= 0.f) {
        return CTime32(time / static_cast< const CAnimStream* >(anim)->GetRate());
      }
    }
  }
  return CTime32::sInvalid;
}

const CEventStream* CAnim::GetEventStream() const { return nullptr; }

void CAnim::GatherStateNodeIds(CChar& chr) const {}

bool CAnim::GatherActionIds(const CCharInfo& info, rstl::vector< int >& ids) const { return false; }

uchar CAnim::GetAvgMovement(CCoordsNoScale* movement, const CChar& chr) const { return 0; }
