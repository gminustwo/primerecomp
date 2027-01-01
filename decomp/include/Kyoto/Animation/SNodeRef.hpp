#pragma once

#include "rstl/new.hpp"
#include "types.h"

class CFxInst;
class CFxManager;

namespace NFxOp {
struct SFxContext;
}

// What keeps an effect or sound running: these are the first operations when it's updated. The names of the fields are
// guesses.

// So much time, again from every new start on.
struct SNodeRefTime {
  static int ConstructRef_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data);
  static int AddRef_Func(CFxInst* inst, int anim);
  static int Update_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data);

  float mDuration;
  float mLeft;
};
CHECK_SIZEOF(SNodeRefTime, 0x8);

// The animations that started it.
struct SNodeRefAnim {
  // Where they are when there are more than three. The states of all come first, then the nodes.
  struct SFallback {
    static SFallback* New(int count);

    inline uchar* GetStates() { return reinterpret_cast< uchar* >(this + 1); }

    uchar mMax;
  };
  enum { kInline = 3 };

  inline SNodeRefAnim(int anim) : mCount(1), mStates{1, 0, 0}, mAnims{anim, -1, -1} {}
  ~SNodeRefAnim();

  static int ConstructRef_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data);
  static int Destruct_Func(CFxManager* manager, const uchar* ops, CFxInst* inst);
  static int AddRef_Func(CFxInst* inst, int anim);
  static int Update_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data);

  bool ReallocAdd(int max, int anim);
  // The nodes are so far behind the states.
  static void CopyInto(uchar* to, int count, const uchar* from, int toAnims, int fromAnims);

  inline bool IsInline() const { return mCount <= kInline; }
  inline SFallback*& Fallback() { return *reinterpret_cast< SFallback** >(&mAnims[1]); }

  uchar mCount;
  uchar mStates[kInline]; // 0: this one is free
  int mAnims[kInline];    // or at the second one an SFallback*
};
CHECK_SIZEOF(SNodeRefAnim, 0x10);
