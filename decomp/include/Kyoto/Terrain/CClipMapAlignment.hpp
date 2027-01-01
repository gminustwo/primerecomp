#pragma once

#include "Kyoto/Math/CVector2f.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Where one level of the terrain is, which moves in steps of two of its elements.
class CClipMapAlignmentLOD {
public:
  // The reciprocal is 1 / elemDistance.
  CClipMapAlignmentLOD(const CVector2f& position, int level, float elemDistance, float reciprocal);
  ~CClipMapAlignmentLOD();

  void PositionClipLevel(float elemDistance, float reciprocal);
  // Whether the level has moved.
  bool Update(const CVector2f& position, float elemDistance, float reciprocal, bool parentMoved);

  inline const CVector2f& GetCenterPosition() const { return mCenter; }
  inline const CVector2f& GetCurrentPosition() const { return mCurrent; }
  inline bool GetFillRight() const { return mFillRight; }
  inline bool GetFillTop() const { return mFillTop; }

private:
  CVector2f mCenter;
  CVector2f mCurrent; // the center of the level inside it
  int mStep;
  bool mFillTop : 1; // on which sides there is one more element
  bool mFillRight : 1;
  bool mMoved : 1;
};
CHECK_SIZEOF(CClipMapAlignmentLOD, 0x18);

// Where the levels of the terrain's mesh are, all around the camera.
class CClipMapAlignment {
public:
  CClipMapAlignment();
  CClipMapAlignment(const CVector2f& position, float elemDistance, int levelCount,
                    float heightfieldDim, float traversableDim);
  ~CClipMapAlignment();

  void ComputeCenterPositionAndDeltas(float elemDistance);
  // Whether anything has moved.
  bool Update(const CVector2f& position, float elemDistance);
  bool UpdateClipLevels(float elemDistance);

  const CVector2f& GetCenterPosition(int level) const;
  const CVector2f& GetCurrentPosition(int level) const;
  bool GetFillRight(int level) const;
  bool GetFillTop(int level) const;
  float GetHeightfieldDim() const;
  float GetTraversableDim() const;

  inline const CVector2f& GetPosition() const { return mPosition; }
  inline const CVector2f& GetCenter() const { return mCenter; }

private:
  CVector2f mCenter;
  CVector2f mPosition;
  CVector2f mDeltas; // from the center to the position, in elements
  int mLevelCount;
  float mHeightfieldDim;
  float mTraversableDim;
  rstl::vector< CClipMapAlignmentLOD > mLevels;
};
CHECK_SIZEOF(CClipMapAlignment, 0x38);
