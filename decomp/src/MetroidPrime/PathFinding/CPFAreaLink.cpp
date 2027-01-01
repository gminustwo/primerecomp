#include "MetroidPrime/PathFinding/CPFAreaLink.hpp"

#include "MetroidPrime/PathFinding/CPFArea.hpp"
#include "MetroidPrime/PathFinding/CPFAreaManager.hpp"

CPFAreaLinkData::CPFAreaLinkData()
: mCost(0.f), mG(0.f), mH(0.f), mPoint(CVector3f::skZeroVector), mParent(nullptr), mNext(nullptr), mOpenPrevious(nullptr)
, mOpenNext(nullptr) {}

void CPFAreaLinkData::Setup(CPFAreaLink* parent, const CVector3f& point, float g, float h) {
  mParent = parent;
  mPoint = point;
  mG = g;
  mH = h;
  mCost = g + h;
}

CVector3f CPFAreaLink::GetSourcePointWR(const CPFAreaManager& areas) const {
  const CPFArea* const area = areas.FindArea(mSourceArea);
  return area != nullptr ? area->GetTransform() * mSourcePoint : mSourcePoint;
}

CVector3f CPFAreaLink::GetTargetPointWR(const CPFAreaManager& areas) const {
  const CPFArea* const area = areas.FindArea(mTargetArea);
  return area != nullptr ? area->GetTransform() * mTargetPoint : mTargetPoint;
}
