#pragma once

#include "Kyoto/Animation/CAnimTypes.hpp"
#include "Kyoto/Animation/CPooledName.hpp"
#include "Kyoto/Animation/CTime32.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimParms;
class CAnimTransFade;
class CAnimTransTarget;
class CChar;
class CCharInfo;
class CCoordsNoScale;
class CDataStream;
class CEventStream;
class CGraphNode;

// An animation as it is in the character's file. The names of the fields are guesses.
class CAnim {
protected:
  virtual ~CAnim() = 0;

public:
  // What every kind of animation starts with there.
  struct SBaseInfo {
    SBaseInfo(CDataStream& in);
    SBaseInfo(const CPooledName& name, NAnim::EAnimType type, short id, uchar channel, bool additive);

    uchar mType;
    short mId;
    uchar mChannel;
    uchar mAdditive : 1;
    uchar x5_1_ : 1;
    uchar x5_2_ : 1;
    uchar mHasLoop : 1;
    uchar mLoop : 1;
    CPooledName mName;
  };

  CAnim(const SBaseInfo& info);
  static CAnim* Load(CDataStream& in);

  virtual CGraphNode* Play(CChar& chr, const CAnimParms& parms) const = 0;
  virtual CGraphNode* Transition(CChar& chr, const CAnimParms& parms) const = 0;
  virtual CGraphNode* Fade(CChar& chr, const CAnimParms& parms) const;
  virtual float GetNativeDuration(const CChar& chr) const = 0;
  virtual const CAnimTransTarget* GetTransition() const = 0;
  virtual const CAnimTransFade* GetFade() const = 0;
  virtual void SetTransition(const CAnimTransTarget* transition) = 0;
  virtual void SetFade(const CAnimTransFade* fade) = 0;
  virtual void SetEventStream(const CEventStream* events) = 0;
  virtual const CEventStream* GetEventStream() const;
  virtual void GatherStateNodeIds(CChar& chr) const;
  virtual bool GatherActionIds(const CCharInfo& info, rstl::vector< int >& ids) const;
  virtual float GetAvgVelocityMag(const CChar& chr) const = 0;
  virtual uchar GetAvgMovement(CCoordsNoScale* movement, const CChar& chr) const; // which parts it has

  // When an event comes, from 0 to 1.
  static CTime32 FindUserEvent_Deprecated(const CChar& chr, const CAnim* anim, uint event);

  // The game inlines these; the names are guesses.
  static inline void intrusive_add_ref(CAnim* anim) { __atomic_fetch_add(&anim->mRefCount, 1, __ATOMIC_ACQ_REL); }
  static inline void intrusive_dec_ref(CAnim* anim) {
    if (__atomic_sub_fetch(&anim->mRefCount, 1, __ATOMIC_ACQ_REL) == 0) {
      InternalDelete(anim);
    }
  }
  inline short GetId() const { return mId; }
  inline uchar GetChannel() const { return mChannel; }
  inline NAnim::EAnimType GetType() const { return NAnim::EAnimType(mType); }
  inline bool IsAdditive() const { return mAdditive; }
  inline bool HasLoop() const { return mHasLoop; }
  inline bool GetLoop() const { return mLoop; }
  inline const CPooledName& GetName() const { return mName; }

private:
  static void InternalDelete(CAnim* anim);

protected:
  uchar mChannel; // where it plays if nobody says otherwise
  uint mType : 7;
  uint mAdditive : 1;
  uint x9_8_ : 1;
  uint x9_9_ : 1;
  uint mHasLoop : 1; // it says itself whether it repeats
  uint mLoop : 1;
  short mId;
  int mRefCount;
  CPooledName mName;

  friend struct SAnimLayout;
};
CHECK_SIZEOF(CAnim, 0x20);
CHECK_SIZEOF(CAnim::SBaseInfo, 0x10);
struct SAnimLayout {
  CHECK_OFFSETOF(CAnim, mChannel, 0x8);
  CHECK_OFFSETOF(CAnim, mId, 0xc);
  CHECK_OFFSETOF(CAnim, mRefCount, 0x10);
};
