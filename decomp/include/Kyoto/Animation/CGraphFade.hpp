#pragma once

#include "Kyoto/Animation/CGraphNode.hpp"

// Fades what is below it in or out. The names of the fields are guesses.
class CGraphFade : public CGraphNode {
public:
  enum EFadeMode { kFM_None, kFM_In, kFM_Out }; // the names are guesses

  CGraphFade(EFadeMode mode, float duration, CGraphNode* child);
  ~CGraphFade() override;
  static CGraphFade* New(EFadeMode mode, float duration, CGraphNode* child);
  static CGraphFade* NewFadeOut(float duration, CGraphNode* child);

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
  void SetActiveAnchor(CChar& chr, uint anchor) override;
  CGraphNodePath* GetAnimPath(int animId, CGraphNodePath& path) const override;

  bool ReverseFadeOut();
  TRef Pop(); // gives what is below it away
  void AttachFade(EFadeMode mode, float duration, CGraphNode* child);
  static const float GetBlendFactor(const CGraphNode* node);

private:
  inline float GetTimeLeft() const { return mDuration - mTime; }
  // To the same blend the other way.
  inline void TurnAround(EFadeMode mode);

  TRef mChild;
  float mBlend;
  float mTime;
  float mDuration;
  EFadeMode mMode;
};
CHECK_SIZEOF(CGraphFade, 0x38);
