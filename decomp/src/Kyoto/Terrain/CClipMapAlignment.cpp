#include "Kyoto/Terrain/CClipMapAlignment.hpp"

CClipMapAlignmentLOD::CClipMapAlignmentLOD(const CVector2f& position, int level, float elemDistance,
                                           float reciprocal)
: mCenter(position), mCurrent(position), mStep(1 << level), mMoved(false) {
  PositionClipLevel(elemDistance, reciprocal);
}

static inline int GetCenterElem(int elem, int step) {
  return (elem + step) % (step * 4) == 0 ? elem - step : elem + step;
}

void CClipMapAlignmentLOD::PositionClipLevel(float elemDistance, float reciprocal) {
  const int x = GetCenterElem(int(mCurrent.GetX() * reciprocal), mStep);
  const int y = GetCenterElem(int(mCurrent.GetY() * reciprocal), mStep);
  mCenter = CVector2f(float(x) * elemDistance, float(y) * elemDistance);
  mFillRight = mCurrent.GetX() < mCenter.GetX();
  mFillTop = mCurrent.GetY() < mCenter.GetY();
}

CClipMapAlignmentLOD::~CClipMapAlignmentLOD() {}

bool CClipMapAlignmentLOD::Update(const CVector2f& position, float elemDistance, float reciprocal,
                                  bool parentMoved) {
  mMoved = false;
  if (parentMoved) {
    const int stepsX = int((position.GetX() - mCurrent.GetX()) * reciprocal) / (mStep * 2);
    const int stepsY = int((position.GetY() - mCurrent.GetY()) * reciprocal) / (mStep * 2);
    mCurrent = position;
    if (stepsX != 0 || stepsY != 0) {
      PositionClipLevel(elemDistance, reciprocal);
      mMoved = true;
    }
  }
  return mMoved;
}

CClipMapAlignment::CClipMapAlignment()
: mCenter(0.0f, 0.0f)
, mPosition(0.0f, 0.0f)
, mDeltas(0.0f, 0.0f)
, mLevelCount(0)
, mHeightfieldDim(1.0f)
, mTraversableDim(1.0f) {}

CClipMapAlignment::CClipMapAlignment(const CVector2f& position, float elemDistance, int levelCount,
                                     float heightfieldDim, float traversableDim)
: mCenter(position)
, mPosition(position)
, mLevelCount(levelCount)
, mHeightfieldDim(heightfieldDim)
, mTraversableDim(traversableDim) {
  const float reciprocal = 1.0f / elemDistance;
  ComputeCenterPositionAndDeltas(elemDistance);
  mLevels.reserve(levelCount);
  CVector2f center = mCenter;
  for (int i = 0; i < mLevelCount; ++i) {
    mLevels.push_back(CClipMapAlignmentLOD(center, i, elemDistance, reciprocal));
    center = mLevels[i].GetCenterPosition();
  }
}

static inline int GetOddElem(int elem) { return elem + (elem & 1) - 1; }

void CClipMapAlignment::ComputeCenterPositionAndDeltas(float elemDistance) {
  const float reciprocal = 1.0f / elemDistance;
  const int x = GetOddElem(int(reciprocal * mPosition.GetX()));
  const int y = GetOddElem(int(reciprocal * mPosition.GetY()));
  mCenter = CVector2f(float(x) * elemDistance, float(y) * elemDistance);
  mDeltas = CVector2f(reciprocal * (mPosition.GetX() - mCenter.GetX()),
                      reciprocal * (mPosition.GetY() - mCenter.GetY()));
}

CClipMapAlignment::~CClipMapAlignment() {}

bool CClipMapAlignment::Update(const CVector2f& position, float elemDistance) {
  mPosition = position;
  return UpdateClipLevels(elemDistance);
}

bool CClipMapAlignment::UpdateClipLevels(float elemDistance) {
  const float reciprocal = 1.0f / elemDistance;
  mDeltas = CVector2f(reciprocal * (mPosition.GetX() - mCenter.GetX()),
                      reciprocal * (mPosition.GetY() - mCenter.GetY()));
  const bool outside = mDeltas.GetX() >= 2.0f || mDeltas.GetX() <= -2.0f ||
                       mDeltas.GetY() >= 2.0f || mDeltas.GetY() <= -2.0f;
  if (!outside) {
    return false;
  }
  ComputeCenterPositionAndDeltas(elemDistance);
  bool anyMoved = false;
  bool moved = true;
  CVector2f center = mCenter;
  for (int i = 0; i < mLevelCount; ++i) {
    moved = mLevels[i].Update(center, elemDistance, reciprocal, moved);
    if (moved) {
      center = mLevels[i].GetCenterPosition();
      anyMoved = true;
    }
  }
  return anyMoved;
}

const CVector2f& CClipMapAlignment::GetCenterPosition(int level) const {
  return mLevels[level].GetCenterPosition();
}

const CVector2f& CClipMapAlignment::GetCurrentPosition(int level) const {
  return mLevels[level].GetCurrentPosition();
}

bool CClipMapAlignment::GetFillRight(int level) const { return mLevels[level].GetFillRight(); }

bool CClipMapAlignment::GetFillTop(int level) const { return mLevels[level].GetFillTop(); }

float CClipMapAlignment::GetHeightfieldDim() const { return mHeightfieldDim; }

float CClipMapAlignment::GetTraversableDim() const { return mTraversableDim; }
