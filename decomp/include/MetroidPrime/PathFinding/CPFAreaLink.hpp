#pragma once

#include "Kyoto/CStringCRC32.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/fixed_allocator.hpp"
#include "rstl/red_black_tree.hpp"
#include "types.h"

class CPFAreaLink;
class CPFAreaManager;

// What a search through several areas keeps about a link.
class CPFAreaLinkData {
public:
  CPFAreaLinkData();

  void Setup(CPFAreaLink* parent, const CVector3f& point, float g, float h);

  inline float GetCost() const { return mCost; }
  inline float GetG() const { return mG; }
  inline const CVector3f& GetPoint() const { return mPoint; }
  inline CPFAreaLink* GetParent() const { return mParent; }
  inline CPFAreaLink* GetNext() const { return mNext; } // the names are guesses
  inline void SetNext(CPFAreaLink* link) { mNext = link; }

private:
  float mCost;
  float mG;
  float mH;
  CVector3f mPoint;
  CPFAreaLink* mParent;
  CPFAreaLink* mNext; // on the way found
  CPFAreaLink* mOpenPrevious;
  CPFAreaLink* mOpenNext;

  friend class CPFAreaLinkOpenList;
};
CHECK_SIZEOF(CPFAreaLinkData, 0x38);

// From one area to the next. The points are in their area's space.
class CPFAreaLink {
public:
  inline CPFAreaLink(int id, const CStringCRC32& name, int sourceArea, int targetArea, const CVector3f& sourcePoint,
                     const CVector3f& targetPoint, int x28, int x2c, float width, float height, float length, float cost,
                     bool isJump, bool isLongJump, bool x42, bool x43)
  : mId(id)
  , mName(name)
  , mSourceArea(sourceArea)
  , mTargetArea(targetArea)
  , mSourcePoint(sourcePoint)
  , mTargetPoint(targetPoint)
  , x28_(x28)
  , x2c_(x2c)
  , mWidth(width)
  , mHeight(height)
  , mLength(length)
  , mCost(cost)
  , mIsJump(isJump)
  , mIsLongJump(isLongJump)
  , x42_(x42)
  , x43_(x43) {}
  inline CPFAreaLink()
  : mId(-1)
  , mName(CStringCRC32::Empty())
  , mSourceArea(-1)
  , mTargetArea(-1)
  , mSourcePoint(CVector3f::skZeroVector)
  , mTargetPoint(CVector3f::skZeroVector)
  , x28_(-1)
  , x2c_(-1)
  , mWidth(0.f)
  , mHeight(0.f)
  , mLength(0.f)
  , mCost(0.f)
  , mIsJump(false)
  , mIsLongJump(false)
  , x42_(false)
  , x43_(false) {}

  CVector3f GetSourcePointWR(const CPFAreaManager& areas) const;
  CVector3f GetTargetPointWR(const CPFAreaManager& areas) const;

  inline int GetId() const { return mId; }
  inline int GetSourceArea() const { return mSourceArea; }
  inline int GetTargetArea() const { return mTargetArea; }
  inline const CStringCRC32& GetName() const { return mName; }
  inline float GetWidth() const { return mWidth; }
  inline float GetHeight() const { return mHeight; }
  inline float GetLength() const { return mLength; }
  inline float GetCost() const { return mCost; }
  inline bool IsJump() const { return mIsJump; }
  inline bool IsLongJump() const { return mIsLongJump; }
  inline bool GetX42() const { return x42_; }
  inline void SetX42(bool x42) { x42_ = x42; }
  inline bool GetX43() const { return x43_; }
  inline CPFAreaLinkData& Data() { return mData; }

private:
  int mId;
  CStringCRC32 mName;
  int mSourceArea;
  int mTargetArea;
  CVector3f mSourcePoint;
  CVector3f mTargetPoint;
  int x28_;
  int x2c_;
  float mWidth; // the names are guesses
  float mHeight;
  float mLength;
  float mCost; // of one with x42_
  bool mIsJump;
  bool mIsLongJump;
  bool x42_; // such a link doesn't count as one to its area
  bool x43_;
  CPFAreaLinkData mData;

  friend class CPFAreaLinkOpenList;
};
CHECK_SIZEOF(CPFAreaLink, 0x80);

// The links a search has yet to look at, the cheapest first.
class CPFAreaLinkOpenList {
public:
  CPFAreaLinkOpenList();

  void Clear();
  void Push(CPFAreaLink* link);
  CPFAreaLink* Pop(); // null when it is empty
  void Pop(CPFAreaLink* link);
  bool Test(const CPFAreaLink* link);

private:
  typedef rstl::fixed_allocator< 128, 32 > TAllocator;

  rstl::red_black_tree< int, int, false, rstl::identity< int, true >, rstl::less< int >, TAllocator > mIds;
  TAllocator::memory mMemory;
  CPFAreaLink mLink; // the ring's beginning and end
};
CHECK_SIZEOF(CPFAreaLinkOpenList, 0x14b0);
