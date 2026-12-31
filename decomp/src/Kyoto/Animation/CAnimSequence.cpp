#include "Kyoto/Animation/CAnimSequence.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CAnimParms.hpp"
#include "Kyoto/Animation/CAnimSequenceInst.hpp"
#include "Kyoto/Animation/CAnimTrans.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CCoordsNoScale.hpp"
#include "Kyoto/Animation/CGraphAnim.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Streams/CDataStream.hpp"

CSeqMoment::CSeqMoment(ESequenceMomentType type)
: mType(type), mAnimIdType(kAI_Fixed), mNoTransition(false), mAnim(0), mTime(0.f) {}

CSeqMoment::CSeqMoment(CDataStream& in)
: mType(kSMT_Unknown), mAnimIdType(kAI_Fixed), mNoTransition(false), mAnim(0), mTime(0.f) {
  mType = ESequenceMomentType(in.ReadUInt8());
  mAnimIdType = in.ReadUInt8();
  mNoTransition = in.ReadBool();
  mAnim = in.ReadInt16();
  mTime = in.ReadReal32();
}

CAnimSequence::CAnimSequence(int count, int extraSize, const CAnim::SBaseInfo& info)
: CAnim(info)
, mMomentCount(count)
, mMoments(nullptr)
, mTransition(nullptr)
, mFade(nullptr)
, x40_(0.f)
, mExtraSize(extraSize)
, x48_(false)
, x49_(false) {
  mMoments = static_cast< CSeqMoment* >(CMemory::Alloc(count * int(sizeof(CSeqMoment)) + extraSize,
                                                       IAllocator::kHI_None, IAllocator::kSC_Default,
                                                       8, "NA", "uint8"));
}

CAnimSequence* CAnimSequence::New(int count, int extraSize, const CAnim::SBaseInfo& info) {
  return NEW CAnimSequence(count, extraSize, info);
}

CAnimSequence* CAnimSequence::Load(CDataStream& in, const CAnim::SBaseInfo& info) {
  const int count = in.ReadInt32();
  const int extraSize = in.ReadInt32();
  CAnimSequence* const sequence = New(count, extraSize, info);
  sequence->ReadIntoMemory(in);
  return sequence;
}

void CAnimSequence::ReadIntoMemory(CDataStream& in) {
  x48_ = in.ReadBool();
  x49_ = in.ReadBool();
  for (int i = 0; i < mMomentCount; ++i) {
    new (&mMoments[i]) CSeqMoment(in);
  }
  if (mExtraSize != 0) {
    in.Read(mMoments + mMomentCount, mExtraSize);
  }
  x40_ = in.ReadReal32();
}

int CAnimSequence::GetFirstSegmentAnim(uint seed) const {
  switch (mMoments->GetAnimIdType()) {
  case CSeqMoment::kAI_Random: {
    const CRandom16 random(seed);
    return mMoments->GetData< CSeqRandomNode >()->GetAnimId(random);
  }
  case CSeqMoment::kAI_Fixed:
    return mMoments->GetAnim();
  }
  return -1;
}

CAnimSequence::~CAnimSequence() {
  if (CSeqMoment* const moments = mMoments) {
    mMoments = nullptr;
    ::operator delete(moments);
  }
}

CGraphNode* CAnimSequence::Play(CChar& chr, const CAnimParms& parms) const {
  return CAnimSeqParms(chr, this, &parms).Init();
}

CGraphNode* CAnimSequence::Transition(CChar& chr, const CAnimParms& parms) const {
  if (parms.mRandomSeed == uint(-1)) {
    parms.mRandomSeed = chr.GetRandom().GetSeed();
  }
  if (parms.mNoTransition) {
    CGraphNode* const result = Play(chr, parms);
    parms.mResult = result;
    return result;
  }
  mTransition->InitPrevAnim(parms);
  const CAnimTransLink* const link = mTransition->FindTransLinkFrom(parms.mPreviousAnim);
  if (!link->AsksFirstAnim()) {
    parms.mTransition = mTransition;
    return chr.GetInfo()->GetTransition(link->GetTransition())->Transition(chr, parms);
  }
  const CRandom16 random(parms.mRandomSeed);
  const CCharInfo* const info = chr.GetInfo();
  const CAnim* const first = info->GetAnimByIdx(CAnimSequenceInst::GetAnimId(random, *mMoments));
  const CAnimTransLink* const firstLink = first->GetTransition()->FindTransLinkFrom(parms.mPreviousAnim);
  const CAnimTrans* transition = info->GetTransition(firstLink->GetTransition());
  if (transition->GetType() == NAnim::kTT_Meta || transition->GetType() == NAnim::kTT_MetaSequence) {
    parms.mTransition = mTransition;
    transition = info->GetTransition(link->GetTransition());
    parms.mTransitionFlags = link->GetFlags();
  } else {
    parms.mTransitionFlags = firstLink->GetFlags();
  }
  return transition->Transition(chr, parms);
}

void CAnimSequence::SetEventStream(const CEventStream* events) {}

// What each kind of moment knows of its animations. The game has no names for these.
typedef float (*FMomentValue)(const CSeqMoment& moment, const CChar& chr);
typedef uchar (*FMomentMovement)(const CSeqMoment& moment, CCoordsNoScale* movement, const CChar& chr);
typedef void (*FMomentAnimIds)(const CSeqMoment& moment, rstl::vector< int >& ids);

static float GetDuration_Fixed(const CSeqMoment& moment, const CChar& chr) {
  return chr.GetInfo()->GetAnimByIdx(moment.GetAnim())->GetNativeDuration(chr);
}

static float GetDuration_Random(const CSeqMoment& moment, const CChar& chr) {
  const CSeqRandomNode* const node = moment.GetData< CSeqRandomNode >();
  const int count = node->GetCount();
  float sum = 0.f;
  for (int i = 0; i < count; ++i) {
    sum += chr.GetInfo()->GetAnimByIdx(node->GetAnim(i))->GetNativeDuration(chr);
  }
  return sum / static_cast< float >(count);
}

static uchar GetMovement_Fixed(const CSeqMoment& moment, CCoordsNoScale* movement, const CChar& chr) {
  return chr.GetInfo()->GetAnimByIdx(moment.GetAnim())->GetAvgMovement(movement, chr);
}

static uchar GetMovement_Random(const CSeqMoment& moment, CCoordsNoScale* movement, const CChar& chr) {
  const CSeqRandomNode* const node = moment.GetData< CSeqRandomNode >();
  const int count = node->GetCount();
  CCoordsNoScale* const movements = static_cast< CCoordsNoScale* >(__builtin_alloca(count * sizeof(CCoordsNoScale)));
  uchar parts = 0;
  for (int i = 0; i < count; ++i) {
    const uchar has = chr.GetInfo()->GetAnimByIdx(node->GetAnim(i))->GetAvgMovement(&movements[i], chr);
    if ((has & 1) == 0) {
      movements[i].Rotation() = CQuaternion::sNoRotation;
    }
    if ((has & 4) == 0) {
      movements[i].Translation() = CVector3f::skZeroVector;
    }
    parts |= has;
  }
  *movement = movements[0];
  if (count > 1) {
    const float each = 1.f / static_cast< float >(count);
    float sum = each;
    for (int i = 1; i < count; ++i) {
      sum += each;
      const float weight = each * FastReciprocalF(sum);
      if ((parts & 1) != 0) {
        movement->Rotation() = CQuaternion::Lerp(movement->GetRotation(), movements[i].GetRotation(), weight);
      }
      if ((parts & 4) != 0) {
        movement->Translation() = (1.f - weight) * movement->GetTranslation() + weight * movements[i].GetTranslation();
      }
    }
  }
  return parts;
}

static float GetVelocity_Fixed(const CSeqMoment& moment, const CChar& chr) {
  return chr.GetInfo()->GetAnimByIdx(moment.GetAnim())->GetAvgVelocityMag(chr);
}

static float GetVelocity_Random(const CSeqMoment& moment, const CChar& chr) {
  const CSeqRandomNode* const node = moment.GetData< CSeqRandomNode >();
  const int count = node->GetCount();
  float result = 0.f;
  for (int i = 0; i < count; ++i) {
    result = CMath::FastMax(chr.GetInfo()->GetAnimByIdx(node->GetAnim(i))->GetAvgVelocityMag(chr), result);
  }
  return result;
}

static void GatherAnimIds_Fixed(const CSeqMoment& moment, rstl::vector< int >& ids) {
  ids.reserve(ids.size() + 1);
  ids.push_back(moment.GetAnim());
}

static void GatherAnimIds_Random(const CSeqMoment& moment, rstl::vector< int >& ids) {
  const CSeqRandomNode* const node = moment.GetData< CSeqRandomNode >();
  ids.reserve(ids.size() + node->GetCount());
  for (int i = 0; i < node->GetCount(); ++i) {
    ids.push_back(node->GetAnim(i));
  }
}

static const FMomentValue sDurationFuncs[] = {GetDuration_Fixed, GetDuration_Random};
static const FMomentMovement sMovementFuncs[] = {GetMovement_Fixed, GetMovement_Random};
static const FMomentValue sVelocityFuncs[] = {GetVelocity_Fixed, GetVelocity_Random};
static const FMomentAnimIds sAnimIdsFuncs[] = {GatherAnimIds_Fixed, GatherAnimIds_Random};

float CAnimSequence::GetNativeDuration(const CChar& chr) const {
  float result = 0.f;
  const CSeqMoment* moment = mMoments;
  for (int i = 0; i < mMomentCount - 1; ++i, ++moment) {
    result += sDurationFuncs[moment->GetAnimIdType()](*moment, chr);
  }
  return result;
}

uchar CAnimSequence::GetAvgMovement(CCoordsNoScale* movement, const CChar& chr) const {
  if (movement != nullptr) {
    *movement = CCoordsNoScale::sIdentity;
  }
  uchar parts = 0;
  const CSeqMoment* moment = mMoments;
  for (int i = 0; i < mMomentCount - 1; ++i, ++moment) {
    CCoordsNoScale step;
    const uchar has = sMovementFuncs[moment->GetAnimIdType()](*moment, &step, chr);
    if (movement != nullptr) {
      if ((has & 4) != 0) {
        movement->Translation() += movement->GetRotation().Transform(step.GetTranslation());
      }
      if ((has & 1) != 0) {
        movement->Rotation() = CQuaternion::MultiplyLocal(movement->GetRotation(), step.GetRotation());
      }
    }
    parts |= has;
  }
  return parts;
}

float CAnimSequence::GetAvgVelocityMag(const CChar& chr) const {
  float result = 0.f;
  const CSeqMoment* moment = mMoments;
  for (int i = 0; i < mMomentCount - 1; ++i, ++moment) {
    result = CMath::FastMax(sVelocityFuncs[moment->GetAnimIdType()](*moment, chr), result);
  }
  return result;
}

bool CAnimSequence::ContainsRandom() const {
  for (int i = 0; i < mMomentCount - 1; ++i) {
    if (mMoments[i].GetAnimIdType() == CSeqMoment::kAI_Random) {
      return true;
    }
  }
  return false;
}

void CAnimSequence::GatherAnimIds(rstl::vector< int >& ids) const {
  ids.reserve(ids.size() + mMomentCount);
  const CSeqMoment* moment = mMoments;
  for (int i = 0; i < mMomentCount - 1; ++i, ++moment) {
    sAnimIdsFuncs[moment->GetAnimIdType()](*moment, ids);
  }
}

bool CAnimSequence::GatherActionIds(const CCharInfo& info, rstl::vector< int >& ids) const {
  rstl::vector< int > anims;
  anims.reserve(mMomentCount);
  const CSeqMoment* moment = mMoments;
  for (int i = 0; i < mMomentCount - 1; ++i, ++moment) {
    sAnimIdsFuncs[moment->GetAnimIdType()](*moment, anims);
  }
  for (const int anim : anims) {
    info.GetAnimByIdx(anim)->GatherActionIds(info, ids);
  }
  return true;
}

const CAnimTransTarget* CAnimSequence::GetTransition() const { return mTransition; }

const CAnimTransFade* CAnimSequence::GetFade() const { return mFade; }

void CAnimSequence::SetTransition(const CAnimTransTarget* transition) { mTransition = transition; }

void CAnimSequence::SetFade(const CAnimTransFade* fade) { mFade = fade; }

const CEventStream* CAnimSequence::GetEventStream() const { return nullptr; }
