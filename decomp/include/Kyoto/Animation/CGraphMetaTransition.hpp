#pragma once

#include "Kyoto/Animation/CGraphNode.hpp"
#include "types.h"

class CAnim;
class CAnimParms;
class CAnimTransMeta;

// Plays one animation before the next one starts. The names of the fields are guesses.
class CGraphMetaTransition : public CGraphNode {
public:
  CGraphMetaTransition(const CAnimTransMeta* transition, CGraphNode* child, const CAnim* next);
  ~CGraphMetaTransition() override;
  static CGraphMetaTransition* New(CChar& chr, const CAnimTransMeta* transition, const CAnimParms& parms);

  CTime32 GetAdvanceTime(const CChar& chr, const CTime32& time) const override;
  bool Advance(CChar& chr, float dt, CGraphNodePath& path) override;
  bool SetLooping(CAnimValues::ELoopFlags flags, CAnimValues::ELoopFlags mask) override;
  bool IsAnimOver(const CChar& chr, int animId, float time) const override;
  bool IsAtEnd() const override;
  CGraphNode* Simplify(CChar& chr, CGraphNode* previous, bool& remove) override;
  CAnimFragMove* SetupMove(CAnimGraph& graph, uchar parts, CAnimFragMove* below) override;
  CAnimFragNode* SetupSolve(CAnimGraph& graph, CAnimFragNode* below, CAnimFragBlendInfluence* influence) override;
  void SetActiveAnchor(CChar& chr, uint anchor) override;
  CGraphNodePath* GetAnimPath(int animId, CGraphNodePath& path) const override;

private:
  TRef mChild;
  const CAnimTransMeta* mTransition;
  const CAnim* mNext;
  uint mLoopFlags;
  int x3c_;
  bool mDone;
};
CHECK_SIZEOF(CGraphMetaTransition, 0x48);
