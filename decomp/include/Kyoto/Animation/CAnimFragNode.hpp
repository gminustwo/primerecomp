#pragma once

#include "Kyoto/Animation/CAnimFragData.hpp"
#include "Kyoto/Animation/CGraphNode.hpp"
#include "types.h"

class CAnimFragMem;
class CAnimGraph;
class CAnimGridInst;

// How the graph's nodes get their values into the pose: a tree set up in a CAnimFragMem whenever the graph changes, and
// solved once per frame. A bit for each fragment says which ones a node has. The names of the fields are guesses.
class CAnimFragNodeBase {
public:
  typedef uint (*FSolve)(CAnimFragNodeBase* node, uint done, uint masked); // which ones it did
  typedef uint (*FSetup)(CAnimFragNodeBase* node, const CAnimGraph& graph, CAnimFragMem& mem, uint done,
                         CAnimFragData** to); // which ones it has

  inline CAnimFragNodeBase(uint frags, CAnimFragData** data) : mFrags(frags), mData(data), mSolve(nullptr), mSetup(nullptr) {}

  inline uint GetFrags() const { return mFrags; }
  inline CAnimFragData** GetData() const { return mData; }
  inline void SetFrags(uint frags) { mFrags = frags; }
  inline uint Solve(uint done, uint masked) { return mSolve(this, done, masked); }
  inline uint Setup(const CAnimGraph& graph, CAnimFragMem& mem, uint done, CAnimFragData** to) {
    return mSetup(this, graph, mem, done, to);
  }

protected:
  uint mFrags;
  CAnimFragData** mData;
  FSolve mSolve;
  FSetup mSetup;
};
CHECK_SIZEOF(CAnimFragNodeBase, 0x20);

// The first is what it puts together.
typedef void (*FAnimFragBlend)(CAnimFragData& to, const CAnimFragData& from, const CAnimFragData& other,
                               float blend); // guess

class CAnimFragNode : public CAnimFragNodeBase {
public:
  inline CAnimFragNode(uint frags, CAnimFragData** data) : CAnimFragNodeBase(frags, data) {}
  virtual ~CAnimFragNode() {}
  static inline void* operator new(size_t, void* at) { return at; }

  // Masked ones only take the values that are there.
  uint Blend(uint frags, uint masked, CAnimFragData** from, CAnimFragData** other, float blend,
             const FAnimFragBlend* functions, const FAnimFragBlend* maskedFunctions);
};
CHECK_SIZEOF(CAnimFragNode, 0x28);

// The values of an animation.
class CAnimFragNodeData : public CAnimFragNode {
public:
  inline CAnimFragNodeData(CGraphNode* node, uint frags, CAnimFragData** data) : CAnimFragNode(frags, data), mNode(node) {}
  ~CAnimFragNodeData() override;

  static CAnimFragNodeData* New(CAnimFragMem& mem, CGraphNode* node, uint frags, CAnimFragData** data);

private:
  static uint Solve(CAnimFragNodeBase* node, uint done, uint masked);
  static uint SetupData(CAnimFragNodeBase* node, const CAnimGraph& graph, CAnimFragMem& mem, uint done, CAnimFragData** to);

  rstl::intrusive_ptr< CGraphNode > mNode; // whose they are
};
CHECK_SIZEOF(CAnimFragNodeData, 0x30);

// Something made of two others.
class CAnimFragNodePair : public CAnimFragNode {
public:
  CAnimFragNodePair(CAnimFragNode* a, CAnimFragNode* b);
  ~CAnimFragNodePair() override;

protected:
  static uint SetupData(CAnimFragNodeBase* node, const CAnimGraph& graph, CAnimFragMem& mem, uint done, CAnimFragData** to);
  uint ResolveBlend(uint frags, uint masked, float blend, const FAnimFragBlend* functions,
                    const FAnimFragBlend* maskedFunctions);

  // What both of them have after solving them.
  inline uint SolveBoth(uint done, uint masked, float blend, const FAnimFragBlend* functions,
                        const FAnimFragBlend* maskedFunctions);

  CAnimFragNode* mA;
  CAnimFragNode* mB;
};
CHECK_SIZEOF(CAnimFragNodePair, 0x38);

// From one to the other.
class CAnimFragNodeBlend : public CAnimFragNodePair {
public:
  typedef const float (*FBlend)(const CGraphNode* node); // guess

  CAnimFragNodeBlend(CAnimFragNode* a, CAnimFragNode* b, const CGraphNode* node, FBlend blend);

  static CAnimFragNodeBlend* New(CAnimFragMem& mem, CAnimFragNode* a, CAnimFragNode* b, const CGraphNode* node, FBlend blend);

private:
  static uint Solve(CAnimFragNodeBase* node, uint done, uint masked);

  const CGraphNode* mNode; // that says how much
  FBlend mBlend;
};
CHECK_SIZEOF(CAnimFragNodeBlend, 0x48);

// How much of something comes through: the product of all of them.
class CAnimFragBlendInfluence {
public:
  static inline void* operator new(size_t, void* at) { return at; }
  static CAnimFragBlendInfluence* New(CAnimFragMem& mem, const CGraphNode* node, CAnimFragNodeBlend::FBlend blend,
                                      CAnimFragBlendInfluence* next);
  float GetBlendValue();

private:
  inline CAnimFragBlendInfluence(const CGraphNode* node, CAnimFragNodeBlend::FBlend blend, CAnimFragBlendInfluence* next)
  : mBlend(blend), mNode(node), mNext(next) {}

  CAnimFragNodeBlend::FBlend mBlend;
  const CGraphNode* mNode;
  CAnimFragBlendInfluence* mNext;
};
CHECK_SIZEOF(CAnimFragBlendInfluence, 0x18);

// The second one over the first one.
class CAnimFragNodeReplace : public CAnimFragNodePair {
public:
  CAnimFragNodeReplace(CAnimFragNode* a, CAnimFragNode* b, CAnimFragBlendInfluence* influence);

  static CAnimFragNodeReplace* New(CAnimFragMem& mem, CAnimFragNode* a, CAnimFragNode* b, CAnimFragBlendInfluence* influence);

private:
  static uint Solve(CAnimFragNodeBase* node, uint done, uint masked);
  static uint SetupData(CAnimFragNodeBase* node, const CAnimGraph& graph, CAnimFragMem& mem, uint done, CAnimFragData** to);

  CAnimFragBlendInfluence* mInfluence; // null: all of it
};
CHECK_SIZEOF(CAnimFragNodeReplace, 0x40);

// The second one added to the first one.
class CAnimFragNodeAdd : public CAnimFragNodePair {
public:
  CAnimFragNodeAdd(CAnimFragNode* a, CAnimFragNode* b, CAnimFragBlendInfluence* influence);

  static CAnimFragNodeAdd* New(CAnimFragMem& mem, CAnimFragNode* a, CAnimFragNode* b, CAnimFragBlendInfluence* influence);

private:
  static uint Solve(CAnimFragNodeBase* node, uint done, uint masked);

  CAnimFragBlendInfluence* mInfluence;
};
CHECK_SIZEOF(CAnimFragNodeAdd, 0x40);

// Between the animations of a grid.
class CAnimFragNodeGrid : public CAnimFragNode {
public:
  CAnimFragNodeGrid(CAnimGridInst* grid);
  ~CAnimFragNodeGrid() override;

  static CAnimFragNodeGrid* New(CAnimFragMem& mem, CAnimGridInst* grid);

private:
  static uint Solve(CAnimFragNodeBase* node, uint done, uint masked);
  static uint SetupData(CAnimFragNodeBase* node, const CAnimGraph& graph, CAnimFragMem& mem, uint done, CAnimFragData** to);
  uint SolveSinglePoint(uint frags, uint masked, CAnimFragData** from);

  CAnimGridInst* mGrid;
};
CHECK_SIZEOF(CAnimFragNodeGrid, 0x30);
