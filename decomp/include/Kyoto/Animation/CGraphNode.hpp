#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Animation/CAnimTypes.hpp"
#include "Kyoto/Animation/CAnimValues.hpp"
#include "Kyoto/Animation/CGraphNodePath.hpp"
#include "Kyoto/Animation/CTime32.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "rstl/new.hpp"
#include "types.h"

class CAnimFragBlendInfluence;
class CAnimFragMove;
class CAnimFragNode;
class CAnimGraph;
class CChar;
class CEventData;
class CGraphAnim;
class CGraphFade;
class CGraphNode;
class CNodeIdList;

// How to get from a node to the ones below it. The names of the values are guesses.
enum EGraphNodeStructureType {
  kGNS_Anim,
  kGNS_Child,
  kGNS_Pair,
  kGNS_Sequence,
};

class CGraphNodeStructure {
public:
  virtual CGraphNode* FindNodeById(const CGraphNode* node, int id) const = 0;
  // The animation that was started last; of a sequence itself, or the one that it plays now.
  virtual CGraphAnim* FindRightMostAnim(const CGraphNode* node, bool sequence) const = 0;
  virtual CGraphAnim* FindRightMostWithAnimId(const CGraphNode* node, int animId) const = 0;
  virtual void BuildAnimNodeIds(const CGraphNode* node, CNodeIdList& ids) const = 0;
  virtual CGraphAnim* FindMostSignificantAnim(const CGraphNode* node, float* weight) const = 0;
  virtual bool IsAdditive(const CGraphNode* node) const = 0;
  virtual bool SkipMovement(CGraphNode* node) const = 0;

  // The game inlines it; the name is a guess.
  static inline const CGraphNodeStructure& Of(const CGraphNode* node);

  static const CGraphNodeStructure* const sStructureTable[4];
};

class CGraphNodeStructureAnim : public CGraphNodeStructure {
public:
  CGraphNode* FindNodeById(const CGraphNode* node, int id) const override;
  CGraphAnim* FindRightMostAnim(const CGraphNode* node, bool sequence) const override;
  CGraphAnim* FindRightMostWithAnimId(const CGraphNode* node, int animId) const override;
  void BuildAnimNodeIds(const CGraphNode* node, CNodeIdList& ids) const override;
  CGraphAnim* FindMostSignificantAnim(const CGraphNode* node, float* weight) const override;
  bool IsAdditive(const CGraphNode* node) const override;
  bool SkipMovement(CGraphNode* node) const override;
};

class CGraphNodeStructureChild : public CGraphNodeStructure {
public:
  CGraphNodeStructureChild(int offset);
  CGraphNode* FindNodeById(const CGraphNode* node, int id) const override;
  CGraphAnim* FindRightMostAnim(const CGraphNode* node, bool sequence) const override;
  CGraphAnim* FindRightMostWithAnimId(const CGraphNode* node, int animId) const override;
  void BuildAnimNodeIds(const CGraphNode* node, CNodeIdList& ids) const override;
  CGraphAnim* FindMostSignificantAnim(const CGraphNode* node, float* weight) const override;
  bool IsAdditive(const CGraphNode* node) const override;
  bool SkipMovement(CGraphNode* node) const override;

protected:
  inline CGraphNode* GetChild(const CGraphNode* node) const {
    return *reinterpret_cast< CGraphNode* const* >(reinterpret_cast< const char* >(node) + mOffset);
  }

  int mOffset; // of the pointer to the child in the node
};

class CGraphNodeStructurePair : public CGraphNodeStructure {
public:
  CGraphNode* FindNodeById(const CGraphNode* node, int id) const override;
  CGraphAnim* FindRightMostAnim(const CGraphNode* node, bool sequence) const override;
  CGraphAnim* FindRightMostWithAnimId(const CGraphNode* node, int animId) const override;
  void BuildAnimNodeIds(const CGraphNode* node, CNodeIdList& ids) const override;
  CGraphAnim* FindMostSignificantAnim(const CGraphNode* node, float* weight) const override;
  bool IsAdditive(const CGraphNode* node) const override;
  bool SkipMovement(CGraphNode* node) const override;
};

class CGraphNodeStructureSequence : public CGraphNodeStructureChild {
public:
  CGraphNodeStructureSequence();
  CGraphAnim* FindRightMostAnim(const CGraphNode* node, bool sequence) const override;
  CGraphAnim* FindRightMostWithAnimId(const CGraphNode* node, int animId) const override;
  CGraphAnim* FindMostSignificantAnim(const CGraphNode* node, float* weight) const override;
  bool IsAdditive(const CGraphNode* node) const override;
  bool SkipMovement(CGraphNode* node) const override;
};

// A part of what a character plays: an animation, or something that combines or changes others. The nodes of a channel
// are a list, each with its own ones below it. Returned nodes replace the node, null means that nothing changes.
class CGraphNode {
public:
  typedef rstl::intrusive_ptr< CGraphNode > TRef; // guess

  enum EFlags { // the names are guesses
    kF_NoFade = 0x800,
    kF_FadeOutAtEnd = 0x1000,
    kF_AtEnd = 0x2000,
  };

  CGraphNode(NAnim::EGraphNodeType type, EGraphNodeStructureType structure);
  virtual ~CGraphNode();

  // How far it can go on without something new to start, at most the given time.
  virtual CTime32 GetAdvanceTime(const CChar& chr, const CTime32& time) const = 0;
  virtual bool Advance(CChar& chr, float dt, CGraphNodePath& path) = 0;
  virtual bool SetLooping(CAnimValues::ELoopFlags flags, CAnimValues::ELoopFlags mask) = 0;
  virtual bool IsAnimOver(const CChar& chr, int animId, float time) const = 0;
  virtual bool IsAtEnd() const = 0;
  virtual bool ReachedAnimEnd(CChar& chr, CGraphNodePath& path);
  virtual void Solve();
  virtual CGraphNode* Simplify(CChar& chr, CGraphNode* previous, bool& remove);
  virtual bool UpdateParams(const CChar& chr);
  virtual CAnimFragMove* SetupMove(CAnimGraph& graph, uchar parts, CAnimFragMove* below) = 0;
  virtual CAnimFragNode* SetupSolve(CAnimGraph& graph, CAnimFragNode* below, CAnimFragBlendInfluence* influence) = 0;
  virtual CAnimFragNode* SetupEvent(CEventData& events, CAnimFragNode* node);
  virtual CGraphNode* FadeOut(CChar& chr);
  virtual CGraphNode* FadeIn(CChar& chr, CGraphFade* fade) { return nullptr; }
  virtual void SetActiveAnchor(CChar& chr, uint anchor) = 0;
  virtual CGraphNodePath* GetAnimPath(int animId, CGraphNodePath& path) const = 0; // null if it isn't there
  virtual bool AddNode(CChar& chr, CGraphNode* node);
  virtual CGraphNode* RootNode() { return nullptr; }
  virtual int GetStructureCount() const { return 0; }
  virtual bool ReversedStructure(int count, CGraphNode** nodes) { return false; }

  CGraphNode* FindPrev(CGraphNode* first); // in the list that starts with that one

  static inline void intrusive_add_ref(CGraphNode* node) { ++node->mRefCount; }
  static void intrusive_dec_ref(CGraphNode* node);

  // The nodes come from the pool.
  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, (IAllocator::ECategory)10, nullptr);
  }
  static inline void* operator new(size_t, void* at) { return at; }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

  // The game inlines these; the names are guesses.
  inline uint GetId() const { return mId; }
  inline NAnim::EGraphNodeType GetType() const { return NAnim::EGraphNodeType(mId >> 28); }
  inline EGraphNodeStructureType GetStructureType() const { return EGraphNodeStructureType(mFlags & 0xf); }
  inline CGraphNode* GetNext() const { return mNext.get(); }
  inline TRef& Next() { return mNext; }
  inline bool HasFlag(uint flag) const { return (mFlags & flag) != 0; }
  inline void SetFlag(uint flag) { mFlags |= flag; }
  inline void ClearFlag(uint flag) { mFlags &= ~flag; }
  inline CGraphAnim* FindRightMostAnim(bool sequence) const;

protected:
  int mRefCount;
  uint mId; // the type is in the top 4 bits
  TRef mNext;
  uint mFlags; // the structure is in the low 4 bits
};
CHECK_SIZEOF(CGraphNode, 0x20);

inline const CGraphNodeStructure& CGraphNodeStructure::Of(const CGraphNode* node) {
  return *sStructureTable[node->GetStructureType()];
}

inline CGraphAnim* CGraphNode::FindRightMostAnim(bool sequence) const {
  return CGraphNodeStructure::Of(this).FindRightMostAnim(this, sequence);
}
