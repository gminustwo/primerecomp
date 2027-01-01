#include "Collision/CCollisionInfoList.hpp"

#include "Collision/CEdge.hpp"
#include "Kyoto/Math/CAABox.hpp"

CCollisionInfo::CCollisionInfo() : mFirstImpact(-1), mLastImpact(-1) {}

void CCollisionInfo::AddImpact(int impact) {
  if (mFirstImpact == -1) {
    mFirstImpact = impact;
    mLastImpact = impact;
  } else {
    mFirstImpact = mFirstImpact < impact ? mFirstImpact : impact;
    mLastImpact = mLastImpact > impact ? mLastImpact : impact;
  }
}

const CCollisionImpact& CCollisionInfo::GetImpact(const CCollisionInfoList& list, int i) const {
  return list.GetImpact(mFirstImpact + i);
}

void CCollisionInfo::Clear() {
  mFirstImpact = -1;
  mLastImpact = -1;
}

const CVector3f& CCollisionContact::GetCollisionPoint(const CCollisionInfoList& list) const {
  return list.GetPoint(mFirstPoint);
}

const CVector3f& CCollisionContact::GetContactPoint(const CCollisionInfoList& list, int i) const {
  return list.GetPoint(mFirstPoint + i);
}

CEdge CCollisionContact::GetCollisionEdge(const CCollisionInfoList& list) const {
  return CEdge(list.GetPoint(mFirstPoint), list.GetPoint(mLastPoint));
}

CAABox CCollisionContact::GetCollisionArea(const CCollisionInfoList& list) const {
  CAABox area = CAABox::skInvertedBox;
  for (int i = mFirstPoint; i <= mLastPoint; ++i) {
    area.AccumulateBounds(list.GetPoint(i));
  }
  return area;
}

CCollisionInfoList::CCollisionInfoList(const CCollisionInfoList& other)
: mInfos(other.mInfos)
, mImpacts(other.mImpacts)
, mPoints(other.mPoints)
, mPhysicsObjectId(other.mPhysicsObjectId) {}

CCollisionInfoList& CCollisionInfoList::operator=(const CCollisionInfoList& other) {
  mInfos = other.mInfos;
  mImpacts = other.mImpacts;
  mPoints = other.mPoints;
  mPhysicsObjectId = other.mPhysicsObjectId;
  return *this;
}

int CCollisionInfoList::AddCollisionPointToPool(const CVector3f& point) {
  const int index = mPoints.size();
  mPoints.reserve_by_double_for_push_back_if_overflowed();
  mPoints.push_back(point);
  return index;
}

int CCollisionInfoList::AddCollisionImpactToPool(const CCollisionImpact& impact) {
  const int index = mImpacts.size();
  mImpacts.reserve_by_double_for_push_back_if_overflowed();
  mImpacts.push_back(impact);
  return index;
}

void CCollisionInfoList::AddCollisionInfo(const CCollisionInfo& info) {
  if (info.GetImpactCount() != 0) {
    mInfos.reserve_by_double_for_push_back_if_overflowed();
    mInfos.push_back(info);
  }
}
