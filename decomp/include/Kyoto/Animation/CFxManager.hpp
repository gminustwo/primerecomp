#pragma once

#include "rstl/vector.hpp"
#include "types.h"

class CChar;
class CCharInfo;
class CEffectSet;
class CTime32;

namespace NFxOp {
struct SFxContext;
}

// An effect or sound that an animation started. What the kind needs for its operations follows it in memory. The names
// of the fields are guesses.
class CFxInst {
public:
  enum EFlags { kF_Active = 0x1, kF_GoesOn = 0x2, kF_DontStop = 0x8 }; // the names are guesses

  static int GetNewNodeId();

  inline int GetId() const { return mId; }
  inline short GetGroup() const { return mGroup; }
  inline bool IsActive() const { return mActive; }
  inline void SetActive(bool active) { mActive = active; }
  inline void* GetRef() { return reinterpret_cast< char* >(this) + mRef; }
  inline void* GetData() { return reinterpret_cast< char* >(this) + mData; }
  inline const uchar* GetDestructOps() const { return reinterpret_cast< const uchar* >(this) + mDestructOps; }
  inline const uchar* GetUpdateOps() const { return mUpdateOps; }
  inline uchar GetStopOp() const { return mStopOp; }
  inline float GetTime() const { return mTime; }
  inline void Advance(float dt) { mTime += dt; }

protected:
  friend class CAudioFxManager;
  friend class CParticleFxManager;

  // What NewInstance_Func of both managers is given.
  struct SParms {
    uchar mSize;
    uchar mRefSize;
    uchar mDataSize;
    uchar x3_; // particles: whether it goes on after a stop; sounds: how many bytes of destruct operations but one
    uchar x4_; // particles: how many bytes of destruct operations but one; sounds: whether to leave it when all stop
    signed char mRefOp; // sounds only
    ushort mGroup;
    ushort mUpdateOps; // both from here
    ushort mDestructOps;
    uchar mNextOp;
  };

  // Sets up all but the flags. Then come the destruct operations.
  inline void Init(const uchar* ops, uchar stopOp);
  inline void SetDestructOps(const uchar* ops, uint count);

  const uchar* mUpdateOps;
  int mId;
  short mGroup;
  uchar mActive : 1;
  uchar mGoesOn : 1; // after a stop
  uchar xe_2_ : 1;
  uchar mDontStop : 1;
  uchar mRef;         // where these are from here
  uchar mData;
  uchar mDestructOps;
  uchar mStopOp;
  float mTime;
};
CHECK_SIZEOF(CFxInst, 0x18);

// The effects or the sounds of a character. The names of the fields are guesses.
class CFxManager {
public:
  CFxManager(const CCharInfo& info);
  ~CFxManager();

  void DestroyEffects();
  void Update(CChar& chr, const CTime32& dt);
  void DeleteInstances(int group);
  void StopInstances(int group);

  // Operations: whether the effect is there and loaded; the second one chooses it by the character's values.
  static int GetResourceStd_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data);
  static int GetResourceFromSet_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data);

  // The game inlines these; the names are guesses.
  inline int GetCount() const { return mInsts.size(); }
  inline CFxInst* GetInst(int i) const { return mInsts[i]; }
  inline const CEffectSet* GetEffects() const { return mEffects; }
  inline bool GetEnabled() const { return mEnabled; }
  inline void SetEnabled(bool enabled) { mEnabled = enabled; }

protected:
  inline void Destruct(CFxInst* inst);

  rstl::vector< CFxInst* > mInsts;
  const CEffectSet* mEffects;
  bool mEnabled;
  bool x19_;
  uchar x1a_;
};
CHECK_SIZEOF(CFxManager, 0x20);
