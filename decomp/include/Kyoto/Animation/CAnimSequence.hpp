#pragma once

#include "Kyoto/Animation/CAnim.hpp"
#include "types.h"

class CRandom16;

enum ESequenceMomentType : signed char { // the names of the values are guesses
  kSMT_Unknown,
  kSMT_TransEnd, // plays an animation until its end
  kSMT_SeqEnd,
};

// A step of a sequence. The names of the fields are guesses.
class CSeqMoment {
public:
  enum EAnimIdType { kAI_Fixed, kAI_Random };

  CSeqMoment(ESequenceMomentType type);
  CSeqMoment(CDataStream& in);

  inline ESequenceMomentType GetType() const { return mType; }
  inline int GetAnimIdType() const { return mAnimIdType; }
  inline bool HasNoTransition() const { return mNoTransition; }
  inline short GetAnim() const { return mAnim; }
  inline float GetTime() const { return mTime; }
  // Of the last one: where the sequence starts over.
  inline const CSeqMoment* GetFirst() const {
    return reinterpret_cast< const CSeqMoment* >(reinterpret_cast< const char* >(this) - mAnim);
  }
  template < typename T >
  inline const T* GetData() const { // where the animation's number says
    return reinterpret_cast< const T* >(reinterpret_cast< const char* >(this) + mAnim);
  }

private:
  ESequenceMomentType mType;
  signed char mAnimIdType : 7;
  uchar mNoTransition : 1;
  short mAnim; // the animation, or where the CSeqRandomNode is from here
  float mTime;
};
CHECK_SIZEOF(CSeqMoment, 0x8);

// One of several animations, each with how likely it is. The names of the fields are guesses.
class CSeqRandomNode {
public:
  int GetAnimId(const CRandom16& random) const;

  inline int GetCount() const { return mCount; }
  inline int GetAnim(int idx) const { return reinterpret_cast< const SInt* >(mWeights + mCount)[idx].mValue; }
  inline float GetWeight(int idx) const { return mWeights[idx].mValue; }

private:
#pragma pack(push, 2)
  struct SInt {
    int mValue;
  };
  struct SFloat {
    float mValue;
  };
#pragma pack(pop)

  short mCount;
  SFloat mWeights[1]; // as many as there are, then as many animations
};

// An animation made of others, one after the other. The names of the fields are guesses.
class CAnimSequence : public CAnim {
public:
  CAnimSequence(int count, int extraSize, const CAnim::SBaseInfo& info);
  ~CAnimSequence() override;
  static CAnimSequence* New(int count, int extraSize, const CAnim::SBaseInfo& info);
  static CAnimSequence* Load(CDataStream& in, const CAnim::SBaseInfo& info);
  void ReadIntoMemory(CDataStream& in);

  CGraphNode* Play(CChar& chr, const CAnimParms& parms) const override;
  CGraphNode* Transition(CChar& chr, const CAnimParms& parms) const override;
  float GetNativeDuration(const CChar& chr) const override;
  const CAnimTransTarget* GetTransition() const override;
  const CAnimTransFade* GetFade() const override;
  void SetTransition(const CAnimTransTarget* transition) override;
  void SetFade(const CAnimTransFade* fade) override;
  void SetEventStream(const CEventStream* events) override;
  const CEventStream* GetEventStream() const override;
  bool GatherActionIds(const CCharInfo& info, rstl::vector< int >& ids) const override;
  float GetAvgVelocityMag(const CChar& chr) const override;
  uchar GetAvgMovement(CCoordsNoScale* movement, const CChar& chr) const override;

  int GetFirstSegmentAnim(uint seed) const;
  bool ContainsRandom() const;
  void GatherAnimIds(rstl::vector< int >& ids) const;

  inline int GetMomentCount() const { return mMomentCount; }
  inline const CSeqMoment* GetMoments() const { return mMoments; }
  inline float GetRate() const { return x40_; } // guess
  inline bool EndsWithLast() const { return x48_; } // the last animation takes the sequence's place
  inline bool GetX49() const { return x49_; }

private:
  int mMomentCount;
  CSeqMoment* mMoments;
  const CAnimTransTarget* mTransition;
  const CAnimTransFade* mFade;
  float x40_;
  int mExtraSize;
  bool x48_;
  bool x49_;
};
CHECK_SIZEOF(CAnimSequence, 0x50);
