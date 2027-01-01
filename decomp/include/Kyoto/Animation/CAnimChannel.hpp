#pragma once

#include "Kyoto/Animation/CGraphNode.hpp"
#include "types.h"

class CAnimParms;

// A place where a character plays animations over those of the channels before it. The names of the fields are guesses.
class CAnimChannel : public CGraphNode {
public:
  enum EAllowFade { kAF_No, kAF_Yes }; // the names of the values are guesses

  CAnimChannel(int idx, NAnim::EGraphNodeType type, EAllowFade fade);
  ~CAnimChannel() override;

  bool SetLooping(CAnimValues::ELoopFlags flags, CAnimValues::ELoopFlags mask) override;
  bool IsAtEnd() const override;
  CGraphNode* RootNode() override;
  virtual bool PlayAnim(CChar& chr, const CAnimParms& parms) = 0;

  CGraphNode* PrevActive(CAnimGraph& graph);
  // Takes it out of the graph's list; previous is the one before it there.
  void CollapseChannel(CChar& chr, CAnimChannel* previous);
  void SetRoot(CChar& chr, CGraphNode* root);
  // Without a previous one it's the first.
  void RemoveNode(CChar& chr, CGraphNode* previous, CGraphNode* node);
  void InsertNode(CChar& chr, CGraphNode* previous, CGraphNode* node);
  CGraphNode* ReplaceNode(CChar& chr, CGraphNode* previous, CGraphNode* node, CGraphNode* with);
  CGraphNode* ChannelFadeOut(CChar& chr, CGraphNode* previous, CGraphNode* node); // the next one to look at
  bool SetRate(float rate);

  // The game inlines these; the names are guesses.
  inline CGraphNode* GetRoot() const { return mRoot.get(); }
  inline uchar GetIdx() const { return mIdx; }
  inline bool IsActive() const { return mActive; }
  inline bool AllowsFade() const { return mAllowFade != kAF_No; }
  inline float GetRate() const { return mRate; }
  inline CAnimChannel* GetNextChannel() const { return static_cast< CAnimChannel* >(GetNext()); }

protected:
  TRef mRoot;
  uchar mIdx;
  bool mActive;
  uchar mAllowFade; // EAllowFade
  float mRate;
};
CHECK_SIZEOF(CAnimChannel, 0x30);

// One animation at a time, with a transition from each to the next.
class CAnimChannelTree : public CAnimChannel {
public:
  CAnimChannelTree(int idx, EAllowFade fade);
  ~CAnimChannelTree() override;

  CTime32 GetAdvanceTime(const CChar& chr, const CTime32& time) const override;
  bool Advance(CChar& chr, float dt, CGraphNodePath& path) override;
  bool IsAnimOver(const CChar& chr, int animId, float time) const override;
  bool ReachedAnimEnd(CChar& chr, CGraphNodePath& path) override;
  void Solve() override;
  CGraphNode* Simplify(CChar& chr, CGraphNode* previous, bool& remove) override;
  bool UpdateParams(const CChar& chr) override;
  CAnimFragMove* SetupMove(CAnimGraph& graph, uchar parts, CAnimFragMove* below) override;
  CAnimFragNode* SetupSolve(CAnimGraph& graph, CAnimFragNode* below, CAnimFragBlendInfluence* influence) override;
  CAnimFragNode* SetupEvent(CEventData& events, CAnimFragNode* node) override;
  void SetActiveAnchor(CChar& chr, uint anchor) override;
  CGraphNodePath* GetAnimPath(int animId, CGraphNodePath& path) const override;
  bool AddNode(CChar& chr, CGraphNode* node) override;
  int GetStructureCount() const override;
  bool ReversedStructure(int count, CGraphNode** nodes) override;
  bool PlayAnim(CChar& chr, const CAnimParms& parms) override;
};
CHECK_SIZEOF(CAnimChannelTree, 0x30);

// Several animations, each one over the one before it.
class CAnimChannelChain : public CAnimChannel {
public:
  CAnimChannelChain(int idx, EAllowFade fade);
  ~CAnimChannelChain() override;

  CTime32 GetAdvanceTime(const CChar& chr, const CTime32& time) const override;
  bool Advance(CChar& chr, float dt, CGraphNodePath& path) override;
  bool IsAnimOver(const CChar& chr, int animId, float time) const override;
  bool ReachedAnimEnd(CChar& chr, CGraphNodePath& path) override;
  void Solve() override;
  CGraphNode* Simplify(CChar& chr, CGraphNode* previous, bool& remove) override;
  bool UpdateParams(const CChar& chr) override;
  CAnimFragMove* SetupMove(CAnimGraph& graph, uchar parts, CAnimFragMove* below) override;
  CAnimFragNode* SetupSolve(CAnimGraph& graph, CAnimFragNode* below, CAnimFragBlendInfluence* influence) override;
  CAnimFragNode* SetupEvent(CEventData& events, CAnimFragNode* node) override;
  void SetActiveAnchor(CChar& chr, uint anchor) override;
  CGraphNodePath* GetAnimPath(int animId, CGraphNodePath& path) const override;
  bool AddNode(CChar& chr, CGraphNode* node) override;
  int GetStructureCount() const override;
  bool ReversedStructure(int count, CGraphNode** nodes) override;
  bool PlayAnim(CChar& chr, const CAnimParms& parms) override;
};
CHECK_SIZEOF(CAnimChannelChain, 0x30);
