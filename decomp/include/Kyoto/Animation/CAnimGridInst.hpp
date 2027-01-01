#pragma once

#include "Kyoto/Animation/CGraphAnim.hpp"
#include "Kyoto/Animation/CGridGeoInfo.hpp"
#include "Kyoto/Animation/CTimeState.hpp"
#include "types.h"

class CAnimCompStreamObj;
class CAnimGrid;
class CAnimGridInst;
class CAnimStreamObj;
class CCharInfo;
class CEventStreamInst;

// What a grid is started with. The names of the fields are guesses.
class CAnimGridParms {
public:
  CAnimGridParms(CChar& chr, const CAnimGrid* grid, const CAnimParms* parms);
  CAnimGridInst* Init();

  CChar* mChar;
  const CAnimGrid* mGrid;
  const CCharInfo* mInfo;
  const CAnimParms* mParms;
  void* mMemory; // of the new one, with what follows it
  CAnimStreamObj** mObjects;
  const float* mDurations; // null if all points have the same
  CEventStreamInst* mEvents;
  float mMainDuration;
};
CHECK_SIZEOF(CAnimGridParms, 0x48);

// A grid that plays. The names of the fields are guesses.
class CAnimGridInst : public CGraphAnim {
public:
  CAnimGridInst(CAnimGridParms& parms);
  ~CAnimGridInst() override;
  bool Init(CAnimGridParms& parms);

  CTime32 GetAdvanceTime(const CChar& chr, const CTime32& time) const override;
  bool Advance(CChar& chr, float dt, CGraphNodePath& path) override;
  bool SetLooping(CAnimValues::ELoopFlags flags, CAnimValues::ELoopFlags mask) override;
  bool IsAtEnd() const override;
  void Solve() override;
  CGraphNode* Simplify(CChar& chr, CGraphNode* previous, bool& remove) override;
  bool UpdateParams(const CChar& chr) override;
  CAnimFragMove* SetupMove(CAnimGraph& graph, uchar parts, CAnimFragMove* below) override;
  CAnimFragNode* SetupSolve(CAnimGraph& graph, CAnimFragNode* below, CAnimFragBlendInfluence* influence) override;
  CAnimFragNode* SetupEvent(CEventData& events, CAnimFragNode* node) override;
  void SetActiveAnchor(CChar& chr, uint anchor) override;

  rstl::optional_object< float > GetTimeRemaining(const CChar& chr, bool cycles) const override;
  int GetLoopCount() const override;
  void SetPhase(CChar& chr, double phase) override;
  float GetPhase(const CChar& chr, bool cycles) const override;
  int GetLooping() const override;
  bool SetAnimRate(float rate) override;
  bool SkipAnimMovement() override;

  void SkipTime(float time);
  void SkipAnimTime(); // everything to where its time is now
  void UpdateActiveTimes();

  // The game inlines these; the names are guesses.
  inline int GetActiveCount() const { return mBlend.mAnims.mCount; }
  inline float GetWeight(int idx) const { return mBlend.mAnims.mWeights[idx]; }
  inline CAnimStreamObj* GetObject(int idx) const { return mObjects[idx]; }
  inline CAnimStreamObj* GetActiveObject(int idx) const { return mObjects[mBlend.mAnims.mPoints[idx]]; }

private:
  // With durations its time is a part of the whole, without them it is a time.
  inline float GetTimeScale(const CAnimStreamObj* object) const;
  inline float GetMainTime() const;
  inline void AdvanceTime(float dt);

  const CGridGeoInfo* mGeoInfo;
  NGridGeo::SBlendSet mBlend;
  short mParamCount;
  short mAnimCount;
  uint mParams[2];
  uint mParamValues[2]; // floats
  CTimeState mTime;
  uint mLoopFlags;
  float mMainDuration;
  const float* mDurations;
  CAnimStreamObj** mObjects; // its own, one for each animation, right behind
  CEventStreamInst* mEvents; // behind them, null without events
};
CHECK_SIZEOF(CAnimGridInst, 0xb0);
