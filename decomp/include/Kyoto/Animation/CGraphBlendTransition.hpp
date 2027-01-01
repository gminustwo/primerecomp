#pragma once

#include "Kyoto/Animation/CGraphNode.hpp"
#include "types.h"

class CAnimParms;
class CAnimTransBlend;

// From one node to another over some time. The names of the fields are guesses.
class CGraphBlendTransition : public CGraphNode {
public:
  CGraphBlendTransition(const CAnimTransBlend* transition, CGraphNode* from, CGraphNode* to);
  ~CGraphBlendTransition() override;
  static CGraphNode* New(CChar& chr, const CAnimTransBlend* transition, const CAnimParms& parms, CGraphNode* to);

  CTime32 GetAdvanceTime(const CChar& chr, const CTime32& time) const override;
  bool Advance(CChar& chr, float dt, CGraphNodePath& path) override;
  bool SetLooping(CAnimValues::ELoopFlags flags, CAnimValues::ELoopFlags mask) override;
  bool IsAnimOver(const CChar& chr, int animId, float time) const override;
  bool IsAtEnd() const override;
  bool ReachedAnimEnd(CChar& chr, CGraphNodePath& path) override;
  void Solve() override;
  CGraphNode* Simplify(CChar& chr, CGraphNode* previous, bool& remove) override;
  bool UpdateParams(const CChar& chr) override;
  CAnimFragMove* SetupMove(CAnimGraph& graph, uchar parts, CAnimFragMove* below) override;
  CAnimFragNode* SetupSolve(CAnimGraph& graph, CAnimFragNode* below, CAnimFragBlendInfluence* influence) override;
  CAnimFragNode* SetupEvent(CEventData& events, CAnimFragNode* node) override;
  CGraphNode* FadeOut(CChar& chr) override;
  CGraphNode* FadeIn(CChar& chr, CGraphFade* fade) override;
  void SetActiveAnchor(CChar& chr, uint anchor) override;
  CGraphNodePath* GetAnimPath(int animId, CGraphNodePath& path) const override;

  static const float GetBlendFactor(const CGraphNode* node);

  // The game inlines these; the names are guesses.
  inline CGraphNode* GetFrom() const { return mFrom.get(); }
  inline CGraphNode* GetTo() const { return mTo.get(); }
  inline float GetBlend() const { return mBlend; }

private:
  // Makes a blend within a blend faster; how many there may be is counted down.
  int NestedTransition(CChar& chr, int depth, int& count);
  void GetTransitionLoopState(int& from, int& to) const;

  TRef mFrom;
  TRef mTo;
  const CAnimTransBlend* mTransition;
  float mBlend;
  float mTime;
  float mRate;
  int mTransitionFlags;
};
CHECK_SIZEOF(CGraphBlendTransition, 0x48);
