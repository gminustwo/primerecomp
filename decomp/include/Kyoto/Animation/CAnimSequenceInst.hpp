#pragma once

#include "Kyoto/Animation/CAnimSequence.hpp"
#include "Kyoto/Animation/CGraphAnim.hpp"
#include "Kyoto/CRandom16.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "types.h"

class CAnimSequence;
class CAnimSequenceInst;
class CAnimTrans;
class CCharInfo;
class CSeqMoment;

// What a sequence is started with. The names of the fields are guesses.
class CAnimSeqParms {
public:
  CAnimSeqParms(CChar& chr, const CAnimSequence* sequence, const CAnimParms* parms);
  CAnimSequenceInst* Init();

  CChar& mChar;
  const CAnimSequence* mSequence;
  const CCharInfo* mInfo;
  const CAnimParms* mParms;
};
CHECK_SIZEOF(CAnimSeqParms, 0x20);

// A sequence that plays. The names of the fields are guesses.
class CAnimSequenceInst : public CGraphAnim {
public:
  CAnimSequenceInst(CAnimSeqParms& parms);
  ~CAnimSequenceInst() override;
  void Init(CChar& chr);
  bool SkipAdvanceTime(CChar& chr, float time);

  CTime32 GetAdvanceTime(const CChar& chr, const CTime32& time) const override;
  bool Advance(CChar& chr, float dt, CGraphNodePath& path) override;
  bool SetLooping(CAnimValues::ELoopFlags flags, CAnimValues::ELoopFlags mask) override;
  bool IsAnimOver(const CChar& chr, int animId, float time) const override;
  bool IsAtEnd() const override;
  bool ReachedAnimEnd(CChar& chr, CGraphNodePath& path) override;
  void Solve() override;
  CGraphNode* Simplify(CChar& chr, CGraphNode* previous, bool& remove) override;
  CAnimFragMove* SetupMove(CAnimGraph& graph, uchar parts, CAnimFragMove* below) override;
  CAnimFragNode* SetupSolve(CAnimGraph& graph, CAnimFragNode* below, CAnimFragBlendInfluence* influence) override;
  CAnimFragNode* SetupEvent(CEventData& events, CAnimFragNode* node) override;
  void SetActiveAnchor(CChar& chr, uint anchor) override;
  bool AddNode(CChar& chr, CGraphNode* node) override;

  rstl::optional_object< float > GetTimeRemaining(const CChar& chr, bool cycles) const override;
  bool GetAdvanceTimeRemaining(const CChar& chr, CTime32& time, float lead) const override;
  int GetLoopCount() const override;
  void SetPhase(CChar& chr, double phase) override;
  float GetPhase(const CChar& chr, bool cycles) const override;
  int GetLooping() const override;
  bool SetAnimRate(float rate) override;
  bool SkipAnimMovement() override;

  void PlayAnim(CChar& chr, CGraphNode* node);
  rstl::optional_object< float > AccumulateSegmentTimeRemaining(const CChar& chr, const CSeqMoment* moment,
                                                                const CRandom16& random) const;
  CTime32 FindTimeOfUserEvent_Deprecated(const CChar& chr, uint event) const;

  // The game inlines it; the name is a guess.
  inline bool HasNoLeadTime() const { return x7c_ != 0; }
  static inline int GetAnimId(const CRandom16& random, const CSeqMoment& moment);

private:
  inline CGraphAnim* GetLastAnim() const { return static_cast< CGraphAnim* >(mLastAnim.get()); }
  inline const CAnimSequence* GetSequence() const;
  inline void SetupNext(const CSeqMoment& moment);
  inline float GetLeadTime() const;
  inline bool IsLastOver(const CChar& chr) const;
  inline bool FindDuration(const CChar& chr) const;

  typedef int (*FAnimId)(const CRandom16& random, const CSeqMoment& moment);
  typedef void (*FInitMoment)(CAnimSequenceInst& inst, const CSeqMoment& moment);
  typedef CGraphNode* (*FSimplify)(CAnimSequenceInst& inst, CChar& chr, const CSeqMoment& moment);
  typedef CTime32 (*FGetAdvanceTime)(const CAnimSequenceInst& inst, const CChar& chr, const CSeqMoment& moment,
                                     const CTime32& time);
  typedef bool (*FAdvanceTime)(const CAnimSequenceInst& inst, CChar& chr, const CSeqMoment& moment, float dt,
                               CGraphNodePath& path);

  static int SetupAnimId_Fixed(const CRandom16& random, const CSeqMoment& moment);
  static int SetupAnimId_Random(const CRandom16& random, const CSeqMoment& moment);
  static void InitMoment_TransEnd(CAnimSequenceInst& inst, const CSeqMoment& moment);
  static void InitMoment_SeqEnd(CAnimSequenceInst& inst, const CSeqMoment& moment);
  static CGraphNode* TransEnd_Simplify(CAnimSequenceInst& inst, CChar& chr, const CSeqMoment& moment);
  static CGraphNode* SeqEnd_Simplify(CAnimSequenceInst& inst, CChar& chr, const CSeqMoment& moment);
  static CTime32 TransEnd_GetAdvanceTime(const CAnimSequenceInst& inst, const CChar& chr, const CSeqMoment& moment,
                                         const CTime32& time);
  static CTime32 SeqEnd_GetAdvanceTime(const CAnimSequenceInst& inst, const CChar& chr, const CSeqMoment& moment,
                                       const CTime32& time);
  static bool TransEnd_AdvanceTime(const CAnimSequenceInst& inst, CChar& chr, const CSeqMoment& moment, float dt,
                                   CGraphNodePath& path);
  static bool SeqEnd_AdvanceTime(const CAnimSequenceInst& inst, CChar& chr, const CSeqMoment& moment, float dt,
                                 CGraphNodePath& path);

  static const FAnimId sAnimIdFuncSet[2];
  static const FInitMoment sInitMomentFuncSet[3];
  static const FSimplify sSimplifyFuncSet[3];
  static const FGetAdvanceTime sGetAdvanceTimeFuncSet[3];
  static const FAdvanceTime sAdvanceTimeFuncSet[3];

  TRef mCurrent;
  const CSeqMoment* mMoment;
  rstl::intrusive_ptr< CGraphNode > mLastAnim;
  uint mLoopFlags;
  int mLoopCount;
  const CAnim* mNextAnim;
  const CAnimTrans* mNextTransition;
  CRandom16 mRandom;
  const CCharInfo* mInfo;
  int mAnimId;
  float mRate;
  float mTime;
  uchar x7c_;
  bool mNoTransition;
  const CSeqMoment* mFirstMoment;
  CRandom16 mFirstRandom;
  float mPhaseTime;
  mutable float mDuration;
  mutable bool mHasDuration;
};
CHECK_SIZEOF(CAnimSequenceInst, 0x98);

inline int CAnimSequenceInst::GetAnimId(const CRandom16& random, const CSeqMoment& moment) {
  return sAnimIdFuncSet[moment.GetAnimIdType()](random, moment);
}
