#pragma once

#include "Kyoto/Animation/NAnimComp.hpp"
#include "Kyoto/Animation/NAnimOp.hpp"
#include "Kyoto/Animation/CCoordsNoScale.hpp"
#include "types.h"

class CAnimFragData;
class CChar;
class CAnimCompStream;
class CCharPose;

typedef NAnimComp::SMoveInst CAnimMovementInst;

// What unpacks an animation's values.
class CAnimStreamObj {
public:
  virtual ~CAnimStreamObj();
  virtual void Solve(float time, int loops) = 0;
  virtual void SolveMovement(float from, float to, int fromLoops, int toLoops) = 0;
  virtual bool SkipMovement(float time, int loops) = 0;
  virtual bool SolveState(float time, int loops) = 0;
  virtual uint GetFragBits() const = 0;
  virtual CAnimFragData** ResultData() const = 0;
  virtual bool SetActiveAnchor(CChar& chr, uint anchor, float time, int loops) = 0;
  virtual CAnimMovementInst* GetMovementInst() = 0;
};

// The names of the fields are guesses.
class CAnimCompStreamObj : public CAnimStreamObj {
public:
  CAnimCompStreamObj(CChar& chr, const CAnimCompStream* anim, int size);
  static CAnimCompStreamObj* New(CChar& chr, const CAnimCompStream* anim, bool transition);
  void InitDequant();

  void Advance(CChar& chr, float time, int loops);
  void SolveInst(float time, int loops);
  void Solve(float time, int loops) override;
  void SolveMovement(float from, float to, int fromLoops, int toLoops) override;
  bool SkipMovement(float time, int loops) override;
  bool SolveState(float time, int loops) override;
  uint GetFragBits() const override;
  CAnimFragData** ResultData() const override;
  bool SetActiveAnchor(CChar& chr, uint anchor, float time, int loops) override;
  CAnimMovementInst* GetMovementInst() override;

  // The game inlines these; the names are guesses.
  inline const CAnimCompStream* GetAnim() const { return mAnim; }
  inline CCharPose* Pose() { return mPose; }
  inline NAnimComp::SStreamInst* Stream(uint idx) { return &mStreams[idx]; }
  inline void SolveAll(float time, int loops);

private:
  inline CAnimFragData** Data() const {
    return reinterpret_cast< CAnimFragData** >(const_cast< char* >(reinterpret_cast< const char* >(this)) + mDataOffset);
  }
  inline void RunOps(NAnimComp::SSolveContext& context, NAnimComp::SStreamInst& stream);

  const CAnimCompStream* mAnim;
  int mStreamCount;
  uint mDataOffset;
  CCharPose* mPose;
  NAnimComp::SStreamInst mStreams[1]; // as many as there are, then where they moved the character, then the values
};
CHECK_SIZEOF(CAnimCompStreamObj, 0x40);

inline void CAnimCompStreamObj::RunOps(NAnimComp::SSolveContext& context, NAnimComp::SStreamInst& stream) {
  context.mStream = &stream;
  NAnimOp::solve_op_stream(NAnimOp::sTweenFuncSet, stream.mInfo->GetOps(), &context, context.mData);
}

inline void CAnimCompStreamObj::SolveAll(float time, int loops) {
  NAnimComp::SSolveContext context = {this, Data(), nullptr, time, 0.f, loops, 0};
  for (int i = 0; i < mStreamCount; ++i) {
    RunOps(context, mStreams[i]);
  }
}
