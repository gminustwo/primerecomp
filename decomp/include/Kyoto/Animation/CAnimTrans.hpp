#pragma once

#include "Kyoto/Animation/CAnimTypes.hpp"
#include "types.h"

class CAnimParms;
class CAnimSequenceInst;
class CChar;
class CDataStream;
class CGraphAnim;
class CGraphNode;
class COutputStream;

// A way from one animation to the next. The names of the fields are guesses.
class CAnimTrans {
public:
  CAnimTrans(NAnim::ETransitionType type);
  virtual ~CAnimTrans();
  virtual CGraphNode* Transition(CChar& chr, const CAnimParms& parms) const = 0;
  // How long before the old one's end it starts.
  virtual float GetTransitionLeadTime(const CGraphAnim* from, const CAnimSequenceInst* sequence) const = 0;

  static CAnimTrans* Load(CDataStream& in);

  inline NAnim::ETransitionType GetType() const { return mType; }

private:
  NAnim::ETransitionType mType;
};
CHECK_SIZEOF(CAnimTrans, 0x10);

// The new one starts at once.
class CAnimTransSnap : public CAnimTrans {
public:
  CAnimTransSnap();
  static CAnimTransSnap* Load(CDataStream& in);
  CGraphNode* Transition(CChar& chr, const CAnimParms& parms) const override;
  float GetTransitionLeadTime(const CGraphAnim* from, const CAnimSequenceInst* sequence) const override { return 0.f; }
};

// From one to the other over some time.
class CAnimTransBlend : public CAnimTrans {
public:
  enum EFlags { // the names are guesses
    kF_AdvanceFrom = 0x1,
    kF_LoopFrom = 0x2,
    kF_AdvanceTo = 0x4,
    kF_LoopTo = 0x8,
    kF_BlendTranslation = 0x10,
    kF_BlendRotation = 0x20,
  };

  inline CAnimTransBlend(uint flags, float duration)
  : CAnimTrans(NAnim::kTT_Blend), mFlags(flags), mDuration(duration) {}
  static CAnimTransBlend* Load(CDataStream& in);
  CGraphNode* Transition(CChar& chr, const CAnimParms& parms) const override;
  float GetTransitionLeadTime(const CGraphAnim* from, const CAnimSequenceInst* sequence) const override;

  inline bool HasFlag(uint flag) const { return (mFlags & flag) != 0; }
  inline uint GetFlags() const { return mFlags; }
  inline float GetDuration() const { return mDuration; }

private:
  uint mFlags;
  float mDuration;
};
CHECK_SIZEOF(CAnimTransBlend, 0x18);

class CAnimTransTween : public CAnimTrans {
public:
  inline CAnimTransTween(float duration) : CAnimTrans(NAnim::kTT_Tween), mDuration(duration) {}
  static CAnimTransTween* Load(CDataStream& in);
  CGraphNode* Transition(CChar& chr, const CAnimParms& parms) const override;
  float GetTransitionLeadTime(const CGraphAnim* from, const CAnimSequenceInst* sequence) const override { return 0.f; }

private:
  float mDuration;
};

// Over another animation in between.
class CAnimTransMeta : public CAnimTrans {
public:
  CAnimTransMeta(int anim);
  static CAnimTransMeta* Load(CDataStream& in);
  CGraphNode* Transition(CChar& chr, const CAnimParms& parms) const override;
  float GetTransitionLeadTime(const CGraphAnim* from, const CAnimSequenceInst* sequence) const override { return 0.f; }

  inline int GetAnim() const { return mAnim; }

private:
  int mAnim;
};

// The same, with one for each animation that comes next.
class CAnimTransMetaSeq : public CAnimTrans {
public:
  CAnimTransMetaSeq(int count);
  static CAnimTransMetaSeq* New(int count);
  static CAnimTransMetaSeq* Load(CDataStream& in);
  void ReadIntoMemory(CDataStream& in);
  CGraphNode* Transition(CChar& chr, const CAnimParms& parms) const override;
  float GetTransitionLeadTime(const CGraphAnim* from, const CAnimSequenceInst* sequence) const override { return 0.f; }

private:
  int mCount;
  int mAnims[1]; // the next ones, then as many to play before them
};

// Which way to take from one animation.
class CAnimTransLink {
public:
  CAnimTransLink(CDataStream& in);

  inline int GetFrom() const { return mFrom; }
  inline int GetTransition() const { return mTransition; }
  inline short GetFlags() const { return mFlags; }
  inline short GetPhaseTime() const { return mPhaseTime; }
  inline bool HasPhaseTime() const { return mPhaseTime != -1; }
  inline bool AsksFirstAnim() const { return x6_15_ != 0; } // of a sequence, for the transition

private:
  short mFrom;
  short mTransition;
  short mFlags; // unknown what they say
  short mPhaseTime : 15; // which of the character's times
  ushort x6_15_ : 1;
};
CHECK_SIZEOF(CAnimTransLink, 0x8);

// All ways to one animation. The last one is for all animations without one of their own.
class CAnimTransTarget {
public:
  CAnimTransTarget(int anim, short linkCount, bool x6_1, CAnimTransLink* links, bool mostSignificant);
  CAnimTransTarget(CDataStream& in);
  ~CAnimTransTarget();

  const CAnimTransLink* FindTransLinkFrom(const CGraphAnim* from) const;
  CGraphNode* Transition(CChar& chr, const CAnimParms& parms) const;
  void InitPrevAnim(const CAnimParms& parms) const;

  inline int GetAnim() const { return mAnim; }

private:
  inline CGraphAnim* FindPrevAnim(const CGraphNode* root) const;
  inline const CAnimTransLink* GetDefaultLink() const { return &mLinks[mLinkCount - 1]; }

  int mAnim; // -1: none
  ushort mLinkCount;
  ushort mMostSignificant : 1; // from the animation with the largest weight, not from the one that started last
  ushort x6_1_ : 1;
  CAnimTransLink* mLinks;
};
CHECK_SIZEOF(CAnimTransTarget, 0x10);

class CAnimFadeTarget {
public:
  CAnimFadeTarget(CDataStream& in);

  inline int GetAnim() const { return mAnim; }
  inline int GetFade() const { return mFade; }

private:
  short mAnim; // -1: none
  short mFade;
  short x4_;
};
CHECK_SIZEOF(CAnimFadeTarget, 0x6);

// How an animation comes and goes where nothing else plays.
class CAnimTransFade {
public:
  CAnimTransFade(CDataStream& in);
  void PutTo(COutputStream& out) const;

  CGraphNode* Transition(CChar& chr, const CAnimParms& parms) const;

  inline float GetFadeIn() const { return mFadeIn; }
  inline float GetFadeOut() const { return mFadeOut; }

private:
  // Goes on with the animation if it is there already.
  bool TransitionPrior(CChar& chr, const CAnimParms& parms) const;

  float mFadeIn;
  float mFadeOut;
  int mContinue; // 0: always a new one
};
CHECK_SIZEOF(CAnimTransFade, 0xc);
