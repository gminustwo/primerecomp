#pragma once

#include "types.h"

class CGraphNode;

// The nodes from the root of an animation graph to where the work is. The names of the fields are guesses.
class CGraphNodePath {
public:
  // The game inlines these; the names are guesses.
  inline CGraphNodePath(const CGraphNode** nodes, int maxDepth)
  : mDepth(0), x2_(-1), mMaxDepth(maxDepth), mFadingDepth(0), mOwned(false), mSkipping(false), mNodes(nodes) {}
  inline ~CGraphNodePath() {
    if (mOwned) {
      FreeOwned();
    }
  }
  inline void Push(const CGraphNode* node) {
    if (mDepth >= mMaxDepth) {
      IncreaseMaxDepth();
    }
    mNodes[mDepth++] = node;
  }
  inline void Pop() { --mDepth; }
  inline int GetDepth() const { return mDepth; }
  inline CGraphNode* GetNode(int depth) const { return const_cast< CGraphNode* >(mNodes[depth]); }
  inline int Find(const CGraphNode* node) const {
    for (int i = 0; i < mDepth; ++i) {
      if (mNodes[i] == node) {
        return i;
      }
    }
    return -1;
  }
  inline void EnterFading() { ++mFadingDepth; }
  inline void LeaveFading() { --mFadingDepth; }
  inline bool IsFading() const { return mFadingDepth != 0; }
  inline bool IsSkipping() const { return mSkipping; }
  inline void SetSkipping(bool skipping) { mSkipping = skipping; }

  void IncreaseMaxDepth();
  void FreeOwned();

  static int sPathAllocDepth; // how much room the next ones start with

private:
  short mDepth;
  short x2_;
  short mMaxDepth;
  signed char mFadingDepth; // how many blends there are on the way of which this is the old side
  uchar mOwned : 7;
  uchar mSkipping : 1;
  const CGraphNode** mNodes; // the caller's, or its own once there are more
};
CHECK_SIZEOF(CGraphNodePath, 0x10);
