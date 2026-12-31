#pragma once

#include "Kyoto/Animation/CFxManager.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "types.h"

// A sound that an animation started. The names of the fields are guesses.
class CAudioFxInst : public CFxInst {
public:
  bool IsPlaying() const;
  bool IsLooped() const;

  static int Destruct_Func(CFxManager* manager, const uchar* ops, CFxInst* inst);
  static int Play2dSound_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data);
  static int Play3dSound_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data);
  static int UpdatePosition_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data);
  static int UpdateEffect_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data);
  static int Stop_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data);
  static int SetMinMax_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data);

  inline CAudioHandle& Handle() { return mHandle; }

private:
  CAudioHandle mHandle;
};
CHECK_SIZEOF(CAudioFxInst, 0x20);

// The sounds of a character, of which one at a time may be its voice. The names of the fields are guesses.
class CAudioFxManager : public CFxManager {
public:
  CAudioFxManager(const CCharInfo& info);
  ~CAudioFxManager();

  void ClearVocalState();
  CAudioFxInst* PriorVocalPlaying();
  // Whether the voice may say something new: 0, or what NewInstance_Func returns instead.
  static int PreInstanceVocal(const uchar* ops, NFxOp::SFxContext* ctx, CAudioFxManager* manager);
  static int NewInstance_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data);

  void StopAllLoopedSounds();
  void PauseLoopedSounds();
  void UnpauseLoopedSounds();

  inline CAudioFxInst* GetInst(int i) const { return static_cast< CAudioFxInst* >(mInsts[i]); }

private:
  friend class CAudioFxInst;

  short mVocalEffect; // -1: none
  short mVocalGroup;
  float mVocalPriority;
};
CHECK_SIZEOF(CAudioFxManager, 0x28);
