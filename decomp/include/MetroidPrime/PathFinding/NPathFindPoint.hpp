#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class CPFArea;

// Single points and ways between them, next to the regions.
namespace NPathFindPoint {

class CPFPoint {
public:
  CPFPoint(CInputStream& in);

  void Fixup(const CPFArea& area); // from places in the area's lists to pointers

  // The names are guesses.
  inline const CVector3f& GetPos() const { return mPosition; }
  inline uint GetFlags() const { return mFlags; }
  inline int GetNumLinks() const { return mNumLinks; }
  inline bool IsSpecial() const { return x30_; }
  inline int GetLink(int index) const { return mLinks[index]; }
  inline float GetLinkCost(int index) const { return mLinkCosts[index]; }

private:
  CVector3f mPosition;
  CVector3f xc_;
  uint mFlags;
  int mNumLinks;
  int* mLinks;
  float* mLinkCosts;
  bool x30_;
};
CHECK_SIZEOF(CPFPoint, 0x38);

// What a search keeps about a point. The fields' names are guesses.
struct CPFPointSearchNode {
  inline CPFPointSearchNode()
  : mIndex(-1), mParent(nullptr), mCost(0.f), mHeuristic(0.f), mDiscovered(false), mClosed(false) {}

  int mIndex;
  CPFPointSearchNode* mParent;
  float mCost;
  float mHeuristic;
  bool mDiscovered : 1;
  bool mClosed : 1;
};
CHECK_SIZEOF(CPFPointSearchNode, 0x20);

class CPFPointSearchList {
public:
  explicit CPFPointSearchList(int numPoints);

  void Clear();
  CPFPointSearchNode* SearchNode(int index);
  void Push(CPFPointSearchNode* node);
  CPFPointSearchNode* Pop(); // the cheapest
  void Update(CPFPointSearchNode* node);
  uint GetDataSize();

  inline bool IsEmpty() const { return mOpen.size() == 0; } // the name is a guess

private:
  int mNumPoints;
  rstl::vector< CPFPointSearchNode > mNodes;
  rstl::vector< CPFPointSearchNode* > mOpen; // a heap
};
CHECK_SIZEOF(CPFPointSearchList, 0x28);

} // namespace NPathFindPoint
