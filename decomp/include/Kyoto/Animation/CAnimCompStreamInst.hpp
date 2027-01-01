#pragma once

#include "Kyoto/Animation/CEventStream.hpp"
#include "Kyoto/Animation/CGraphAnim.hpp"
#include "Kyoto/Animation/CTimeState.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAnimCompStream;
class CAnimCompStreamObj;
class CAnimStreamObj;

// What an animation is started with. The names of the fields are guesses.
class CAnimCompStreamParms {
public:
  static CGraphNode* CreateInstance(CChar& chr, const CAnimParms& parms, const CAnimCompStream* anim);

  const CAnimCompStream* mAnim;
  const CAnimParms* mParms;
  CAnimCompStreamObj* mObject;
};
CHECK_SIZEOF(CAnimCompStreamParms, 0x18);

// An animation that plays. The names of the fields are guesses.
class CAnimCompStreamInst : public CGraphAnim {
public:
  CAnimCompStreamInst(CAnimCompStreamParms& parms);
  ~CAnimCompStreamInst() override;

  CTime32 GetAdvanceTime(const CChar& chr, const CTime32& time) const override;
  bool Advance(CChar& chr, float dt, CGraphNodePath& path) override;
  bool SetLooping(CAnimValues::ELoopFlags flags, CAnimValues::ELoopFlags mask) override;
  bool IsAtEnd() const override;
  void Solve() override;
  CGraphNode* Simplify(CChar& chr, CGraphNode* previous, bool& remove) override;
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

  CTime32 FindTimeOfUserEvent_Deprecated(const CChar& chr, uint event) const;

private:
  inline void SkipTo(); // where its time is now

  CTimeState mTime;
  uint mLoopFlags;
  CAnimCompStreamObj* mObject; // its own
  CEventStreamInst* mEvents;   // right behind, null for an animation without events
};
CHECK_SIZEOF(CAnimCompStreamInst, 0x58);
