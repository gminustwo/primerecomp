#pragma once

#include "types.h"

class CAnimGraph;
class CAnimGridInst;
class CCoordsNoScale;
class CGraphNode;

// Tells how much of a node comes through. The name is a guess.
typedef const float (*FAnimFragMoveBlend)(const CGraphNode* node);

// How far the graph's animations move the character: a tree like the one of CAnimFragNode, from the same kind of memory.
// The names of the fields are guesses.
class CAnimFragMove {
public:
  enum EParts { kP_Rotation = 0x1, kP_Translation = 0x4 }; // guess

  inline CAnimFragMove(uchar parts) : mParts(parts) {}
  virtual uchar SolveMove(CCoordsNoScale* to) = 0; // which parts it has

  static inline void* operator new(size_t, void* at) { return at; }

  inline uchar GetParts() const { return mParts; }

protected:
  uchar mParts;
};
CHECK_SIZEOF(CAnimFragMove, 0x10);

// The movement of an animation.
class CAnimFragMoveData : public CAnimFragMove {
public:
  static CAnimFragMoveData* New(CAnimGraph& graph, const CCoordsNoScale* coords, uchar parts);
  uchar SolveMove(CCoordsNoScale* to) override;

private:
  inline CAnimFragMoveData(const CCoordsNoScale* coords, uchar parts) : CAnimFragMove(parts), mCoords(coords) {}

  const CCoordsNoScale* mCoords;
};
CHECK_SIZEOF(CAnimFragMoveData, 0x18);

// From one to the other.
class CAnimFragMoveBlend : public CAnimFragMove {
public:
  static CAnimFragMoveBlend* New(CAnimGraph& graph, CAnimFragMove* a, CAnimFragMove* b, const CGraphNode* node, FAnimFragMoveBlend blend,
                                 bool blendTranslation, bool blendRotation);
  uchar SolveMove(CCoordsNoScale* to) override;

private:
  inline CAnimFragMoveBlend(CAnimFragMove* a, CAnimFragMove* b, const CGraphNode* node, FAnimFragMoveBlend blend, bool blendTranslation,
                            bool blendRotation)
  : CAnimFragMove(a->GetParts() | b->GetParts())
  , mA(a)
  , mB(b)
  , mNode(node)
  , mBlend(blend)
  , mBlendTranslation(blendTranslation)
  , mBlendRotation(blendRotation) {}

  CAnimFragMove* mA;
  CAnimFragMove* mB;
  const CGraphNode* mNode; // that says how much
  FAnimFragMoveBlend mBlend;
  bool mBlendTranslation;
  bool mBlendRotation;
};
CHECK_SIZEOF(CAnimFragMoveBlend, 0x38);

// The second one added to the first one.
class CAnimFragMoveAdd : public CAnimFragMove {
public:
  static CAnimFragMoveAdd* New(CAnimGraph& graph, CAnimFragMove* a, CAnimFragMove* b, const CGraphNode* node, FAnimFragMoveBlend blend);
  uchar SolveMove(CCoordsNoScale* to) override;

private:
  inline CAnimFragMoveAdd(CAnimFragMove* a, CAnimFragMove* b, const CGraphNode* node, FAnimFragMoveBlend blend)
  : CAnimFragMove(a->GetParts() | b->GetParts()), mA(a), mB(b), mNode(node), mBlend(blend) {}

  CAnimFragMove* mA;
  CAnimFragMove* mB;
  const CGraphNode* mNode;
  FAnimFragMoveBlend mBlend; // null: all of it
};
CHECK_SIZEOF(CAnimFragMoveAdd, 0x30);

// Between the animations of a grid.
class CAnimFragMoveGrid : public CAnimFragMove {
public:
  CAnimFragMoveGrid(CAnimGridInst* grid);
  static CAnimFragMoveGrid* New(CAnimGraph& graph, CAnimGridInst* grid);
  uchar SolveMove(CCoordsNoScale* to) override;

private:
  CAnimGridInst* mGrid;
};
CHECK_SIZEOF(CAnimFragMoveGrid, 0x18);
