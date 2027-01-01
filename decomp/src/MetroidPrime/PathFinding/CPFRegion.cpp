#include "MetroidPrime/PathFinding/CPFRegion.hpp"

#include "Collision/COBBox.hpp"
#include "Kyoto/Math/CLineSeg.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/PathFinding/CPFArea.hpp"

#include <float.h>

const TUniqueId kInvalidPFGameUniqueId(uint(-1));

static inline CVector2f DropY(const CVector3f& v) { return CVector2f(v.GetX(), v.GetZ()); }

static inline CVector2f Subtract(const CVector2f& a, const CVector2f& b) {
  return CVector2f(a.GetX() - b.GetX(), a.GetY() - b.GetY());
}

CPFNodeData::CPFNodeData(CInputStream& in)
: mNode(nullptr), mStaticRadius(in.ReadReal32()), mDynamicRadius(0.f), mObstructedBy(TUniqueId(uint(-1))), mObstructionCounts() {
  if (mStaticRadius == FLT_MAX || !CMath::IsFinite(mStaticRadius)) {
    mStaticRadius = 1000.f;
  }
  mDynamicRadius = mStaticRadius;
}

CPFNodeData::CPFNodeData(CPFNode* node, bool exterior)
: mNode(node)
, mStaticRadius(exterior ? 0.f : 1000.f)
, mDynamicRadius(exterior ? 0.f : 1000.f)
, mObstructedBy(TUniqueId(uint(-1)))
, mObstructionCounts() {}

CPFNodeData::CPFNodeData(const CPFNodeData& other)
: mNode(nullptr)
, mStaticRadius(other.mStaticRadius)
, mDynamicRadius(other.mStaticRadius)
, mObstructedBy(TUniqueId(uint(-1)))
, mObstructionCounts() {}

void CPFNodeData::SetObstructionCount(EPathFindObstructions obstruction, signed char count) {
  mObstructionCounts[obstruction] = count;
}

signed char CPFNodeData::GetObstructionCount(EPathFindObstructions obstruction) const {
  return mObstructionCounts[obstruction];
}

CPFNode::CPFNode(CInputStream& in)
: mPosition(CVector3f(in)), mNormal(CVector3f(in)), mDataIndex(in.ReadInt32()), mData(nullptr) {}

CPFNode::CPFNode(const CVector3f& position)
: mPosition(position), mNormal(CVector3f::skZeroVector), mDataIndex(-1), mData(nullptr) {}

CPFNode::CPFNode(const CPFNode& other)
: mPosition(other.mPosition), mNormal(other.mNormal), mDataIndex(other.mDataIndex), mData(nullptr) {}

void CPFNode::SetDynamicRadiusToExterior(float radius) {
  if (mData) {
    mData->SetDynamicRadius(radius);
  }
}

bool CPFNode::HasAnyObstruction() const {
  if (mData) {
    for (int i = 0; i < kPFO_Max; ++i) {
      if (mData->mObstructionCounts[i] > 0) {
        return true;
      }
    }
  }
  return false;
}

bool CPFNode::HasAnyObstruction(TPathFindObstructions ignore, const SPathFindObstructionEntityIdSet& entities) const {
  if (mData) {
    for (int i = 0; i < kPFO_Max; ++i) {
      if (mData->mObstructionCounts[i] > 0 && !ignore.Has(EPathFindObstructions(i)) &&
          !entities.Contains(mData->mObstructedBy)) {
        return true;
      }
    }
  }
  return false;
}

void CPFNode::ModifyObstructionCount(CPFArea& area, EPathFindObstructions obstruction, signed char delta) {
  if (delta == 0 || !mData) {
    return;
  }
  const signed char before = mData->mObstructionCounts[obstruction];
  const signed char after = before + delta;
  mData->mObstructionCounts[obstruction] = after;
  if (mData->mStaticRadius > FLT_EPSILON) {
    if (before > 0 && after <= 0) {
      area.NotifyInteriorNodeConstraintRemoved(*this);
    } else if (before <= 0 && after > 0) {
      mData->SetDynamicRadius(0.f);
      area.NotifyInteriorNodeConstraintAdded(*this);
    }
  }
}

void CPFNode::SetObstructedByEntityId(TUniqueId id) {
  if (mData) {
    mData->SetObstructedBy(id);
  }
}

CPFLink::CPFLink(CInputStream& in)
: mNode(in.ReadInt32())
, mRegion(in.ReadInt32())
, m2dWidth(in.ReadReal32())
, mOO2dWidth(in.ReadReal32())
, mType(ELinkType(in.ReadInt32())) {}

CPFLink::CPFLink(int node, int region, float width, ELinkType type)
: mNode(node), mRegion(region), m2dWidth(width), mOO2dWidth(width > 0.f ? 1.f / width : 0.f), mType(type) {}

CPFRegionData::CPFRegionData()
: mBestPointDistSq(0.f)
, mBestPoint(CVector3f::skZeroVector)
, x10_(0)
, mCookie(-1)
, mCost(0.f)
, mG(0.f)
, mH(0.f)
, mPoint(CVector3f::skZeroVector)
, mParent(nullptr)
, mNext(nullptr)
, mOpenPrevious(nullptr)
, mOpenNext(nullptr)
, mParentLink(-1)
, mAvoidanceFlags(0) {}

void CPFRegionData::Setup(CPFRegion* parent, int link, const CVector3f& point, float g, float h) {
  mParent = parent;
  mParentLink = link;
  mPoint = point;
  mG = g;
  mH = h;
  mCost = mG + mH;
}

void CPFRegionData::Setup(CPFRegion* parent, const CVector3f& point, float g) {
  mParent = parent;
  mPoint = point;
  mG = g;
  mCost = mG + mH;
}

CPFRegion::CPFRegion(CPFArea& area, CInputStream& in)
: mNumNodes(in.ReadInt32())
, mStartNode(reinterpret_cast< CPFNode* >(long(in.ReadInt32())))
, mNumOffMeshNodes(in.ReadInt32())
, mOffMeshNodes(reinterpret_cast< CPFNode* >(long(in.ReadInt32())))
, mNumLinks(in.ReadInt32())
, mStartLink(reinterpret_cast< CPFLink* >(long(in.ReadInt32())))
, mFlags(in.ReadUint32())
, mHeight(in.ReadReal32())
, mDepth(in.ReadReal32())
, mNormal(CVector3f(in))
, mRegionIdx(in.ReadInt32())
, x5c_(mRegionIdx >> 16)
, mCentroid(in)
, mBounds(in)
, mObstructionCounts()
, mObstructedBy(TUniqueId(uint(-1)))
, mData(nullptr) {
  mRegionIdx &= 0xffff;
  mData = reinterpret_cast< CPFRegionData* >(long(in.ReadInt32()));
  mStartNode = area.LoadedNodes() + int(reinterpret_cast< long >(mStartNode));
  mOffMeshNodes = mNumOffMeshNodes > 0 ? area.LoadedNodes() + int(reinterpret_cast< long >(mOffMeshNodes)) : nullptr;
  if (mNumLinks != 0) {
    mStartLink = area.LoadedLinks() + int(reinterpret_cast< long >(mStartLink));
  }
  mData = area.LoadedRegionData() + mRegionIdx;
}

CPFRegion::CPFRegion(CPFArea& area, const CPFRegion& other, const CPFArea& otherArea)
: mNumNodes(other.mNumNodes)
, mStartNode(other.mStartNode)
, mNumOffMeshNodes(other.mNumOffMeshNodes)
, mOffMeshNodes(other.mOffMeshNodes)
, mNumLinks(other.mNumLinks)
, mStartLink(other.mStartLink)
, mFlags(other.mFlags)
, mHeight(other.mHeight)
, mDepth(other.mDepth)
, mNormal(other.mNormal)
, mRegionIdx(other.mRegionIdx & 0xffff)
, x5c_(other.x5c_)
, mCentroid(other.mCentroid)
, mBounds(other.mBounds)
, mObstructionCounts()
, mObstructedBy(TUniqueId(uint(-1)))
, mData(nullptr) {
  mStartNode = area.LoadedNodes() + int(mStartNode - otherArea.LoadedNodes());
  mOffMeshNodes = mNumOffMeshNodes > 0 ? area.LoadedNodes() + int(mOffMeshNodes - otherArea.LoadedNodes()) : nullptr;
  if (mNumLinks != 0) {
    mStartLink = area.LoadedLinks() + int(mStartLink - otherArea.LoadedLinks());
  }
  mData = area.LoadedRegionData() + mRegionIdx;
}

CPFRegion::CPFRegion()
: mNumNodes(0)
, mStartNode(nullptr)
, mNumOffMeshNodes(0)
, mOffMeshNodes(nullptr)
, mNumLinks(0)
, mStartLink(nullptr)
, mFlags(0)
, mHeight(0.f)
, mDepth(0.f)
, mNormal(CVector3f::skZeroVector)
, mRegionIdx(0)
, x5c_(0)
, mCentroid(CVector3f::skZeroVector)
, mBounds(CAABox::skInvertedBox)
, mObstructionCounts()
, mObstructedBy(TUniqueId(uint(-1)))
, mData(nullptr) {}

CPFRegion::~CPFRegion() {
  if (mDynamicData && mRegionIdx <= -10000) {
    delete mData;
    mData = nullptr;
  }
}

bool CPFRegion::IsPointInside(const CVector3f& point) const {
  const float epsilon = 0.0001f;
  if (point.GetX() >= mBounds.GetMinPoint().GetX() - epsilon && point.GetX() <= mBounds.GetMaxPoint().GetX() + epsilon &&
      point.GetY() >= mBounds.GetMinPoint().GetY() - epsilon && point.GetY() <= mBounds.GetMaxPoint().GetY() + epsilon &&
      point.GetZ() >= mBounds.GetMinPoint().GetZ() - epsilon && point.GetZ() <= mBounds.GetMaxPoint().GetZ() + epsilon) {
    int i;
    for (i = 0; i < GetNumNodes(); ++i) {
      const CPFNode& node = GetNode(i);
      const float distance = CVector3f::Dot(point - node.GetPos(), node.GetNormal());
      if (distance < 0.f && !close_enough(distance, 0.f, epsilon)) {
        break;
      }
    }
    if (i == GetNumNodes()) {
      const float height = PointHeight(point);
      return height >= -epsilon - mDepth && height <= mHeight + epsilon;
    }
  }
  return false;
}

float CPFRegion::PointHeight(const CVector3f& point) const { return CVector3f::Dot(point - mCentroid, mNormal); }

void CPFRegion::DropToGround(CVector3f& point) const {
  if (__builtin_fabsf(mNormal.GetY()) < 0.00001f) {
    point[1] = mCentroid.GetY();
  } else {
    point[1] -= CVector3f::Dot(point - mCentroid, mNormal) / mNormal.GetY();
  }
}

const CPFNode& CPFRegion::GetLeftLinkNode(const CPFLink& link) const {
  return link.IsOffMesh() ? GetOffMeshNode(link.GetNode()) : GetNode(link.GetNode());
}

const CPFNode& CPFRegion::GetRightLinkNode(const CPFLink& link) const {
  if (link.GetType() == CPFLink::kLT_OffMeshEdge) {
    return GetOffMeshNode((link.GetNode() + 1) % GetNumOffMeshNodes());
  }
  if (link.GetType() == CPFLink::kLT_OffMeshPoint) {
    return GetOffMeshNode(link.GetNode());
  }
  return GetNode((link.GetNode() + 1) % GetNumNodes());
}

const CPFLink* CPFRegion::GetLinkForNode(int node) const {
  for (int i = 0; i < GetNumLinks(); ++i) {
    const CPFLink& link = GetLink(i);
    if (!link.IsOffMesh() && link.GetNode() == node) {
      return &link;
    }
  }
  return nullptr;
}

const CPFLink* CPFRegion::GetLinkForOffMeshNode(int node) const {
  for (int i = 0; i < GetNumLinks(); ++i) {
    const CPFLink& link = GetLink(i);
    if (link.IsOffMesh() && link.GetNode() == node) {
      return &link;
    }
  }
  return nullptr;
}

int CPFRegion::GetLinkToRegion(int region) const {
  for (int i = 0; i < GetNumLinks(); ++i) {
    if (GetLink(i).GetRegion() == region) {
      return i;
    }
  }
  return -1;
}

// The other region's link lies along one of its own, and enough of it does.
int CPFRegion::GetOverlappingLink(const CPFLink& link, const CPFRegion& region, float radius) {
  for (int i = 0; i < GetNumLinks(); ++i) {
    const CPFLink& own = GetLink(i);
    const CVector3f ownLeft = GetLeftLinkNode(own).GetPos();
    const CVector3f ownRight = GetRightLinkNode(own).GetPos();
    const CVector3f left = region.GetLeftLinkNode(link).GetPos();
    const CVector3f right = region.GetRightLinkNode(link).GetPos();
    const float x = right.GetX() - left.GetX();
    const float z = right.GetZ() - left.GetZ();
    if (!(__builtin_fabsf(z * (ownLeft.GetX() - left.GetX()) - x * (ownLeft.GetZ() - left.GetZ())) < 0.001f) ||
        !(__builtin_fabsf(z * (ownRight.GetX() - left.GetX()) - x * (ownRight.GetZ() - left.GetZ())) < 0.001f)) {
      continue;
    }
    if (link.GetType() == CPFLink::kLT_OffMeshPoint) {
      if (link.Get2dWidth() >= radius) {
        return i;
      }
      continue;
    }
    const CLineSeg segment(left, right);
    const CVector3f start = segment.GetClosestPoint(ownLeft);
    const CVector3f end = segment.GetClosestPoint(ownRight);
    if (!close_enough(start, end, 0.0001f) && (end - start).MagSquared() >= radius * radius) {
      return i;
    }
  }
  return -1;
}

CVector3f CPFRegion::GetLinkMidPoint(const CPFLink& link) const {
  return (GetLeftLinkNode(link).GetPos() + GetRightLinkNode(link).GetPos()) * 0.5f;
}

float CPFRegion::GetLinkHeightDelta(const CPFLink& link) const {
  return GetRightLinkNode(link).GetPos().GetY() - GetLeftLinkNode(link).GetPos().GetY();
}

// How near a node one may walk; the name is a guess.
static inline float RadiusOf(const CPFNode& node) {
  return node.Data() ? CMath::FastMin(node.Data()->GetDynamicRadius(), node.Data()->GetStaticRadius()) : 0.f;
}

// At the exterior, or where nothing is known; the name is a guess.
static inline bool HasNoRadius(const CPFNode& node) { return !node.Data() || node.Data()->GetStaticRadius() <= 0.f; }

void CPFRegion::GetAdjustedLinkPoints(const CPFLink& link, CVector3f& left, CVector3f& right, float radius,
                                      TPathFindObstructions ignore,
                                      const SPathFindObstructionEntityIdSet& entities) const {
  if (link.GetType() == CPFLink::kLT_OffMeshPoint) {
    const CPFNode& node = GetOffMeshNode(link.GetNode());
    left = node.GetPos();
    right = node.GetPos();
    return;
  }
  const CPFNode& leftNode = GetLeftLinkNode(link);
  const CPFNode& rightNode = GetRightLinkNode(link);
  left = leftNode.GetPos();
  right = rightNode.GetPos();
  if (radius > 0.f) {
    radius = CMath::FastMin(radius, link.Get2dWidth());
    float leftOffset = radius;
    if (!leftNode.HasAnyObstruction(ignore, entities)) {
      leftOffset -= RadiusOf(leftNode);
    }
    float rightOffset = radius;
    if (!rightNode.HasAnyObstruction(ignore, entities)) {
      rightOffset -= RadiusOf(rightNode);
    }
    const CVector3f direction = (rightNode.GetPos() - leftNode.GetPos()) * link.GetOO2dWidth();
    if (leftOffset > 0.f) {
      left += direction * leftOffset;
    }
    if (rightOffset > 0.f) {
      right -= direction * rightOffset;
    }
    if (leftOffset + rightOffset > link.Get2dWidth()) {
      right = (left + right) * 0.5f;
      left = right;
    }
  }
}

bool CPFRegion::CanFitThroughLink(const CPFArea& area, const CPFLink& link, float radius, TPathFindObstructions ignore,
                                  const SPathFindObstructionEntityIdSet& entities) const {
  if (radius <= 0.f) {
    return true;
  }
  if (link.GetType() == CPFLink::kLT_OffMeshPoint) {
    return link.Get2dWidth() >= radius;
  }
  const CPFNode& leftNode = GetLeftLinkNode(link);
  const CPFNode& rightNode = GetRightLinkNode(link);
  const bool leftBlocked = HasNoRadius(leftNode) || leftNode.HasAnyObstruction(ignore, entities);
  const bool rightBlocked = HasNoRadius(rightNode) || rightNode.HasAnyObstruction(ignore, entities);
  if (leftBlocked && rightBlocked) {
    float width = link.Get2dWidth();
    if (HasNoRadius(leftNode)) {
      width += area.GetX14a7c() * 0.6f;
    }
    if (HasNoRadius(rightNode)) {
      width += area.GetX14a7c() * 0.6f;
    }
    return width * 0.5f >= radius;
  }
  float leftRadius = RadiusOf(leftNode);
  float rightRadius = RadiusOf(rightNode);
  // What stands there and may be ignored doesn't make it narrower.
  bool ignored = HasAnyObstruction() && !HasAnyObstruction(ignore, entities);
  if (!ignored) {
    const CPFRegion* region = area.GetRegion(link.GetRegion());
    ignored = region && region->HasAnyObstruction() && !region->HasAnyObstruction(ignore, entities);
  }
  if (ignored) {
    leftRadius = leftNode.Data() ? leftNode.Data()->GetStaticRadius() : 0.f;
    rightRadius = rightNode.Data() ? rightNode.Data()->GetStaticRadius() : 0.f;
  }
  const float width = link.Get2dWidth();
  return CMath::FastMin(CMath::FastMin(leftRadius + width, rightRadius + width),
                        (rightRadius + (leftRadius + width)) * 0.5f) >= radius;
}

bool CPFRegion::HasAnyObstruction() const {
  for (int i = 0; i < kPFO_Max; ++i) {
    if (mObstructionCounts[i] > 0) {
      return true;
    }
  }
  return false;
}

bool CPFRegion::HasAnyObstruction(const TPathFindObstructions& ignore,
                                  const SPathFindObstructionEntityIdSet& entities) const {
  for (int i = 0; i < kPFO_Max; ++i) {
    if (mObstructionCounts[i] > 0 && !ignore.Has(EPathFindObstructions(i)) && !entities.Contains(mObstructedBy)) {
      return true;
    }
  }
  return false;
}

CVector3f CPFRegion::FitThroughLink2d(const CVector3f& source, const CPFLink& link, const CVector3f& destination,
                                      float radius) const {
  if (link.GetType() == CPFLink::kLT_OffMeshPoint) {
    return GetOffMeshNode(link.GetNode()).GetPos();
  }
  const CPFNode& node = GetLeftLinkNode(link);
  const CPFNode& nextNode = GetRightLinkNode(link);
  const CVector3f edge = nextNode.GetPos() - node.GetPos();
  float t = 0.5f;
  if (radius < link.Get2dWidth() * 0.5f) {
    CVector2f edge2d = DropY(edge);
    edge2d *= link.GetOO2dWidth();
    const CVector3f sourceDelta = source - node.GetPos();
    const float sourceDistance = CVector3f::Dot(sourceDelta, node.GetNormal());
    const CVector3f destinationDelta = destination - node.GetPos();
    const float destinationDistance = CMath::FastMax(-CVector3f::Dot(destinationDelta, node.GetNormal()), 0.f);
    const float distance = sourceDistance + destinationDistance;
    if (distance > FLT_EPSILON) {
      const float sourceAlong = CVector2f::Dot(edge2d, DropY(sourceDelta));
      const float destinationAlong = CVector2f::Dot(edge2d, DropY(destinationDelta));
      t = (1.f / distance) * (destinationDistance * sourceAlong + sourceDistance * destinationAlong);
      t = CMath::Clamp(radius, t, link.Get2dWidth() - radius);
      t *= link.GetOO2dWidth();
    }
  }
  return node.GetPos() + edge * t;
}

CVector3f CPFRegion::FitThroughLink3d(const CVector3f& source, const CPFLink& link, const CVector3f& destination,
                                      float radius, float height, float halfHeight) const {
  CVector3f result = FitThroughLink2d(source, link, destination, radius);
  const CPFNode& node = GetLeftLinkNode(link);
  const float destinationDistance = CMath::FastMax(CVector3f::Dot(node.GetPos() - destination, node.GetNormal()), 0.f);
  if (halfHeight < height * 0.5f) {
    const float distance = CVector3f::Dot(source - node.GetPos(), node.GetNormal()) + destinationDistance;
    const float sourceDistance = CVector3f::Dot(source - node.GetPos(), node.GetNormal());
    float y;
    if (distance > FLT_EPSILON) {
      y = (1.f / distance) * (sourceDistance * destination.GetY() + destinationDistance * source.GetY());
    } else {
      y = (source.GetY() + destination.GetY()) * 0.5f;
    }
    result[1] = CMath::Clamp(result.GetY() + halfHeight, y, result.GetY() + height - halfHeight);
  } else {
    result[1] = (source.GetY() + destination.GetY()) * 0.5f;
  }
  return result;
}

bool CPFRegion::HasIntersectionWithLink(const CVector3f& source, const CVector2f& direction, const CPFLink& link) const {
  if (link.GetType() == CPFLink::kLT_OffMeshPoint) {
    return false;
  }
  CVector3f point = CVector3f::skZeroVector;
  return GetIntersectionWithLineSegment(source, direction, GetLeftLinkNode(link), GetRightLinkNode(link), point);
}

bool CPFRegion::GetIntersectionWithLineSegment(const CVector3f& source, const CVector2f& direction,
                                               const CPFNode& start, const CPFNode& end, CVector3f& point) const {
  const CVector2f a = DropY(start.GetPos());
  const CVector2f b = DropY(end.GetPos());
  const CVector2f edge = Subtract(b, a);
  const float along = edge.GetY() * direction.GetX();
  const float across = edge.GetX() * direction.GetY();
  if (__builtin_fabsf(along - across) < 0.00001f) {
    return false;
  }
  const float t = -((edge.GetY() * source.GetX() - edge.GetX() * source.GetZ()) -
                    (a.GetX() * edge.GetY() - a.GetY() * edge.GetX())) / (along - across);
  if (!(t >= -0.0001f)) {
    return false;
  }
  const CVector2f way = direction * t;
  const CVector2f hit(source.GetX() + way.GetX(), source.GetZ() + way.GetY());
  if (!(CVector2f::Dot(Subtract(hit, a), Subtract(hit, b)) <= 0.00001f)) {
    return false;
  }
  point = CVector3f(hit.GetX(), 0.f, hit.GetY());
  DropToGround(point);
  return true;
}

bool CPFRegion::GetIntersectionWithLink(const CVector3f& source, const CVector2f& direction, const CPFLink& link,
                                        CVector3f& point) const {
  if (link.GetType() == CPFLink::kLT_OffMeshPoint) {
    return false;
  }
  const CPFNode& node = GetLeftLinkNode(link);
  CVector3f hit = point;
  if (GetIntersectionWithLineSegment(source, direction, node, GetRightLinkNode(link), hit)) {
    const CVector2f delta = Subtract(DropY(hit), DropY(source));
    if (CVector2f::Dot(delta, delta) > 0.0001f || CVector2f::Dot(DropY(node.GetNormal()), direction) < 0.f) {
      point = hit;
      return true;
    }
  }
  return false;
}

bool CPFRegion::GetFirstRegionIntersectionPoint(const CVector3f& source, const CVector2f& direction,
                                                CVector3f& point) const {
  const int count = GetNumNodes();
  if (count < 3) {
    return false;
  }
  float closest = FLT_MAX;
  const CPFNode* node = &GetNode(0);
  for (int i = 1; i <= count; ++i) {
    const CPFNode* nextNode = &GetNode(i == count ? 0 : i);
    CVector3f hit = point;
    if (GetIntersectionWithLineSegment(source, direction, *node, *nextNode, hit)) {
      const CVector2f delta = Subtract(DropY(hit), DropY(source));
      const float distanceSq = CVector2f::Dot(delta, delta);
      if (distanceSq < closest && distanceSq > 0.0001f) {
        closest = distanceSq;
        point = hit;
      }
    }
    node = nextNode;
  }
  return closest < FLT_MAX;
}

bool CPFRegion::GetFirstRegionIntersectionPoint(const CVector3f& source, const CVector2f& direction,
                                                EEdgeIntersectionBehavior behavior, CVector3f& point, int& edge) const {
  const int count = GetNumNodes();
  if (count < 3) {
    return false;
  }
  float closest = FLT_MAX;
  const CPFNode* node = &GetNode(0);
  for (int i = 1; i <= count; ++i) {
    const CPFNode* nextNode = &GetNode(i == count ? 0 : i);
    CVector3f hit = point;
    if (GetIntersectionWithLineSegment(source, direction, *node, *nextNode, hit)) {
      const CVector2f delta = Subtract(DropY(hit), DropY(source));
      const float distanceSq = CVector2f::Dot(delta, delta);
      if (distanceSq < closest && (behavior != kEI_NotAtStart || distanceSq > 0.0001f)) {
        closest = distanceSq;
        point = hit;
        edge = i - 1;
      }
    }
    node = nextNode;
  }
  return closest < FLT_MAX;
}

void CPFRegion::ModifyObstructionCount(CPFArea& area, EPathFindObstructions obstruction, signed char delta) {
  if (HasChildren()) {
    for (int i = 0; i < mDynamicData->mChildren.size(); ++i) {
      mDynamicData->mChildren[i]->ModifyObstructionCount(area, obstruction, delta);
    }
    return;
  }
  mObstructionCounts[obstruction] += delta;
  if (delta != 0) {
    for (int i = 0; i < GetNumNodes(); ++i) {
      Node(i).ModifyObstructionCount(area, obstruction, delta);
    }
  }
}

void CPFRegion::SetObstructedByEntityId(TUniqueId id) {
  mObstructedBy = id;
  for (int i = 0; i < GetNumNodes(); ++i) {
    Node(i).SetObstructedByEntityId(id);
  }
}

void CPFRegion::TransferObstructedByEntityId(TUniqueId from, TUniqueId to) {
  if (mDynamicData) {
    for (int i = 0; i < mDynamicData->mChildren.size(); ++i) {
      mDynamicData->mChildren[i]->TransferObstructedByEntityId(from, to);
    }
  }
  if (mObstructedBy == from) {
    SetObstructedByEntityId(to);
  }
}

int CPFRegion::GetObstructionCount(EPathFindObstructions obstruction) const { return mObstructionCounts[obstruction]; }

bool CPFRegion::HasObstruction(EPathFindObstructions obstruction) const { return mObstructionCounts[obstruction] > 0; }

void CPFRegion::ClearAllObstructions(CPFArea& area) {
  for (int i = 0; i < kPFO_Max; ++i) {
    if (mObstructionCounts[i] > 0) {
      ModifyObstructionCount(area, EPathFindObstructions(i), -mObstructionCounts[i]);
    }
  }
  mObstructedBy = TUniqueId(uint(-1));
}

bool CPFRegion::IsContainedBy(const COBBox& box) const {
  for (int i = 0; i < GetNumNodes(); ++i) {
    if (!box.PointInside(GetNode(i).GetPos(), 0.0001f)) {
      return false;
    }
  }
  return true;
}

bool CPFRegion::HasNodeAtPosition(const CVector3f& position) {
  for (int i = 0; i < GetNumNodes(); ++i) {
    if (close_enough(GetNode(i).GetPos(), position, 0.0001f)) {
      return true;
    }
  }
  return false;
}

void CPFRegion::GetLeafRegions(rstl::vector< rstl::ncrc_ptr< CPFRegion > >& regions) const {
  if (mDynamicData) {
    for (int i = 0; i < mDynamicData->mChildren.size(); ++i) {
      rstl::ncrc_ptr< CPFRegion > child = mDynamicData->mChildren[i];
      if (child->IsLeaf()) {
        regions.push_back(child);
      } else {
        child->GetLeafRegions(regions);
      }
    }
  }
}

rstl::ncrc_ptr< CPFRegion > CPFRegion::GetLeafRegionAtPoint(const CVector3f& point) const {
  if (mDynamicData) {
    for (const rstl::ncrc_ptr< CPFRegion >& child : mDynamicData->mChildren) {
      if (child->IsLeaf() && child->IsPointInside(point)) {
        return child;
      }
      rstl::ncrc_ptr< CPFRegion > leaf = child->GetLeafRegionAtPoint(point);
      if (leaf) {
        return leaf;
      }
    }
  }
  return rstl::ncrc_ptr< CPFRegion >();
}

rstl::ncrc_ptr< CPFRegion > CPFRegion::CreateDynamicRegion(CPFArea& area, const CPFRegion& region) {
  rstl::ncrc_ptr< CPFRegion > result = rstl::make_ncrc_ptr< CPFRegion >();
  result->mFlags = region.mFlags;
  result->mHeight = region.mHeight;
  result->mDepth = region.mDepth;
  result->mNormal = region.mNormal;
  result->mRegionIdx = area.AllocateDynamicRegionId();
  result->x5c_ = region.x5c_;
  const int& staticRegion = region.mDynamicData ? region.mDynamicData->mStaticRegion : region.mRegionIdx;
  result->mDynamicData = rstl::make_ncrc_ptr< SPFDynamicRegionData >(staticRegion);
  return result;
}

void CPFRegion::CalculateCentroidForDynamicRegion() {
  if (mDynamicData) {
    CVector3f centroid = CVector3f::skZeroVector;
    float area = 0.f;
    for (int i = 0; i < mDynamicData->mNodes.size() - 2; ++i) {
      const CVector3f& corner = mDynamicData->mNodes[0].GetPos();
      const CVector3f a = mDynamicData->mNodes[i + 1].GetPos() - corner;
      const CVector3f b = mDynamicData->mNodes[i + 2].GetPos() - corner;
      const float size = CVector3f::Cross(a, b).Magnitude();
      area += size;
      centroid += size * ((a + b) * 0.3333f + mDynamicData->mNodes[0].GetPos());
    }
    mCentroid = centroid / area;
  }
}

void CPFRegion::CalculateBoundsForDynamicRegion() {
  if (mDynamicData) {
    for (int i = 0; i < mDynamicData->mNodes.size(); ++i) {
      const CPFNode& node = mDynamicData->mNodes[i];
      mBounds.AccumulateBounds(node.GetPos());
      mBounds.AccumulateBounds(node.GetPos() + mHeight * CVector3f::skUpVector);
    }
    mBounds.AccumulateBounds(mCentroid - mDepth * mNormal);
  }
}

void CPFRegion::CalculateNodeNormalsForDynamicRegion() {
  if (mDynamicData) {
    for (int i = 0; i < mDynamicData->mNodes.size(); ++i) {
      CPFNode& node = mDynamicData->mNodes[i];
      CVector3f edge = mDynamicData->mNodes[(i + 1) % mDynamicData->mNodes.size()].GetPos() - node.GetPos();
      if (edge.IsNormalizable()) {
        edge.Normalize();
        node.SetNormal(CVector3f::Cross(edge, CVector3f::skUpVector).AsNormalized());
      } else {
        node.SetNormal(CVector3f::skUpVector);
      }
    }
  }
}

void CPFRegion::CalculateLinkWidthsForDynamicRegion() {
  if (mDynamicData) {
    for (int i = 0; i < mDynamicData->mLinks.size(); ++i) {
      CPFLink& link = mDynamicData->mLinks[i];
      if (!link.IsOffMesh()) {
        const CPFNode& node = mDynamicData->mNodes[link.GetNode()];
        const CPFNode& nextNode = mDynamicData->mNodes[(link.GetNode() + 1) % mDynamicData->mNodes.size()];
        const float width = Subtract(DropY(nextNode.GetPos()), DropY(node.GetPos())).Magnitude();
        link.Set2dWidth(width > 0.f ? width : 1.f);
      }
    }
  }
}

void CPFRegion::RevertToStaticRegion(CPFArea& area) {
  RemoveDynamicRegions(area);
  mDynamicData = rstl::ncrc_ptr< SPFDynamicRegionData >();
  area.NotifyRevertedToStatic(*this);
}

void CPFRegion::RemoveDynamicRegions(CPFArea& area) {
  if (mDynamicData) {
    area.RemoveDynamicRegion(this);
    for (rstl::ncrc_ptr< CPFRegion >& child : mDynamicData->mChildren) {
      child->RemoveDynamicRegions(area);
    }
  }
}

SPFDynamicRegionData::~SPFDynamicRegionData() {}

void SPFDynamicRegionData::AddNode(const CPFNode& node, const CPFRegion& region, int index) {
  const int count = mNodes.size();
  mNodes.reserve_by_double_for_push_back_if_overflowed();
  mNodes.push_back(node);
  for (int i = 0; i < region.GetNumLinks(); ++i) {
    const CPFLink& link = region.GetLink(i);
    if (!link.IsOffMesh() && link.GetNode() == index) {
      const CPFLink copy(count, link.GetRegion(), 100.f, CPFLink::kLT_Edge);
      mLinks.reserve_by_double_for_push_back_if_overflowed();
      mLinks.push_back(copy);
      break;
    }
  }
}

void SPFDynamicRegionData::AddOffMeshNode(const CPFNode& node, const CPFRegion& region, int index) {
  const int count = mOffMeshNodes.size();
  mOffMeshNodes.reserve_by_double_for_push_back_if_overflowed();
  mOffMeshNodes.push_back(node);
  if (const CPFLink* link = region.GetLinkForOffMeshNode(index)) {
    const CPFLink copy(count, link->GetRegion(), link->Get2dWidth(), link->GetType());
    mLinks.reserve_by_double_for_push_back_if_overflowed();
    mLinks.push_back(copy);
  }
}

// The best one so far is in the region's data. False when it is still the best.
bool CPFRegion::FindClosestPointOnPolygon(const rstl::vector< CVector3f >& polyPoints, const CVector3f& normal,
                                          const CVector3f& point, bool excludePolyPoints) {
  const int count = polyPoints.size();
  int inside = 0;
  for (; inside < count; ++inside) {
    const CVector3f& start = polyPoints[inside];
    const CVector3f edge = polyPoints[(inside + 1) % count] - start;
    if (CVector3f::Dot(point - start, CVector3f::Cross(edge, normal)) < 0.f) {
      break;
    }
  }
  if (inside == count) { // above or below it
    const float distance = CVector3f::Dot(polyPoints[0] - point, normal);
    if (!(distance * distance < mData->mBestPointDistSq) && mData->x10_ != 0) {
      return false;
    }
    mData->mBestPointDistSq = distance * distance;
    mData->mBestPoint = point + normal * distance;
    mData->x10_ = 1;
    return true;
  }
  if (mData->x10_ != 0) {
    return false;
  }
  for (int i = 0; i < count; ++i) {
    const CVector3f& start = polyPoints[i];
    const CVector3f& end = polyPoints[i == count - 1 ? 0 : i + 1];
    CVector3f edge = end - start;
    const CVector3f fromEnd = point - end;
    if (!(CVector3f::Dot(fromEnd, CVector3f::Cross(edge, normal)) < 0.f) || !(CVector3f::Dot(fromEnd, edge) <= 0.f)) {
      continue;
    }
    const CVector3f fromStart = fromEnd + edge;
    if (!(CVector3f::Dot(edge, fromStart) >= 0.f)) {
      continue;
    }
    edge.Normalize();
    const CVector3f across = fromStart - edge * CVector3f::Dot(edge, fromStart);
    const float distanceSq = across.MagSquared();
    if (!(distanceSq < mData->mBestPointDistSq)) {
      return false;
    }
    mData->mBestPointDistSq = distanceSq;
    mData->mBestPoint = point - across;
    return true;
  }
  bool found = false;
  if (!excludePolyPoints) {
    for (int i = 0; i < count; ++i) {
      const float distanceSq = (point - polyPoints[i]).MagSquared();
      if (distanceSq < mData->mBestPointDistSq) {
        mData->mBestPointDistSq = distanceSq;
        mData->mBestPoint = polyPoints[i];
        found = true;
      }
    }
  }
  return found;
}

// Of the region's floor, and for what swims or flies also of its walls and its ceiling.
bool CPFRegion::FindBestPoint(rstl::vector< CVector3f >& polyPoints, const CVector3f& point, uint flags, bool a,
                              float paddingSq) {
  mData->mBestPointDistSq = paddingSq;
  mData->x10_ = 0;
  const bool onlyFloor = (flags & 6) == 0 || !a;
  bool found = false;
  if (!onlyFloor) {
    for (int i = 0; i < GetNumNodes(); ++i) {
      const CPFNode& start = GetNode(i);
      const CPFNode& end = GetNode((i + 1) % GetNumNodes());
      polyPoints.clear();
      polyPoints.push_back(start.GetPos());
      polyPoints.push_back(start.GetPos());
      polyPoints.back()[1] = mCentroid.GetY() + mHeight;
      polyPoints.push_back(end.GetPos());
      polyPoints.back()[1] = mCentroid.GetY() + mHeight;
      polyPoints.push_back(end.GetPos());
      found |= FindClosestPointOnPolygon(polyPoints, start.GetNormal(), point, true);
    }
  }
  polyPoints.clear();
  for (int i = 0; i < GetNumNodes(); ++i) {
    polyPoints.push_back(GetNode(i).GetPos());
  }
  found |= FindClosestPointOnPolygon(polyPoints, mNormal, point, false);
  if (!onlyFloor) {
    polyPoints.clear();
    for (int i = GetNumNodes() - 1; i >= 0; --i) {
      polyPoints.push_back(GetNode(i).GetPos());
      polyPoints.back()[1] = mCentroid.GetY() + mHeight;
    }
    found |= FindClosestPointOnPolygon(polyPoints, -mNormal, point, false);
  }
  return found;
}

bool CPFRegion::IsClippedBy(const COBBox& box, const rstl::reserved_vector< CLineSeg, 4 >& edges) const {
  for (const CLineSeg& edge : edges) {
    CVector3f hit = CVector3f::skZeroVector;
    CVector3f start = edge.GetStartPoint();
    DropToGround(start);
    if (box.PointInside(start, 0.0001f) &&
        GetFirstRegionIntersectionPoint(start, DropY(edge.GetNormal()).AsNormalizedOrZero(), hit) &&
        (IsPointInside(start) || box.PointInside(hit, 0.0001f))) {
      return true;
    }
  }
  return false;
}

bool CPFRegion::SplitAlongBoxEdge(CPFArea& area, CLineSeg edge, const COBBox& box) {
  const CUnitVector3f normal(CVector3f::Cross(edge.GetNormal(), CVector3f::skUpVector));
  const CPlane plane(normal, CVector3f::Dot(edge.GetStartPoint(), normal));
  CVector3f hit = CVector3f::skZeroVector;
  CVector3f start = edge.GetStartPoint();
  DropToGround(start);
  int node = 0;
  if (!IsPointInside(start)) {
    if (!GetFirstRegionIntersectionPoint(start, DropY(edge.GetNormal()).AsNormalizedOrZero(), kEI_Unknown0, hit, node)) {
      return false;
    }
    if (CVector2f::Dot(DropY(edge.GetNormal()), Subtract(DropY(edge.GetEndPoint()), DropY(hit))) <= 0.f ||
        !box.PointInside(hit, 0.0001f) || close_enough(DropY(hit), DropY(edge.GetEndPoint()), 0.0001f)) {
      return false;
    }
    start = hit;
  }
  if (!GetFirstRegionIntersectionPoint(start, DropY(edge.GetNormal()).AsNormalizedOrZero(), kEI_NotAtStart, hit, node)) {
    return false;
  }

  // Around the region from where the edge leaves it to where the edge's line comes in, then the rest.
  rstl::ncrc_ptr< CPFRegion > first = CreateDynamicRegion(area, *this);
  rstl::ncrc_ptr< CPFRegion > second = CreateDynamicRegion(area, *this);
  const CPFNode* previous = &GetNode(node);
  first->mDynamicData->AddNode(CPFNode(hit), *this, node);
  second->mDynamicData->AddNode(CPFNode(hit), *this, -1);
  const int count = GetNumNodes();
  int done = 1;
  for (;; ++done) {
    if (done > count) {
      return false;
    }
    node = (node + 1) % count;
    const CPFNode* const next = &GetNode(node);
    const CLineSeg side(previous->GetPos(), next->GetPos());
    if (CVector3f::Dot(previous->GetPos(), normal) >= plane.GetConstant() &&
        !(CVector3f::Dot(next->GetPos(), normal) >= plane.GetConstant())) {
      const CVector3f point = plane.ClipLineSegmentVector(previous->GetPos(), next->GetPos());
      if (close_enough(DropY(point), DropY(previous->GetPos()), 0.0001f)) {
        return false;
      }
      first->mDynamicData->AddNode(CPFNode(point), *this, -1);
      second->mDynamicData->AddNode(CPFNode(point), *this, (node > 0 ? node : count) - 1);
      break;
    }
    const rstl::growable_reserved_vector< CPFNode, 12 >& nodes = first->mDynamicData->mNodes;
    if (!close_enough(DropY(nodes[nodes.size() - 1].GetPos()), DropY(next->GetPos()), 0.0001f)) {
      first->mDynamicData->AddNode(CPFNode(next->GetPos()), *this, node);
    }
    previous = next;
  }
  for (int i = done - 1; i < count; ++i) {
    const CPFNode& rest = GetNode(node);
    bool found = false;
    for (const CPFNode& other : second->mDynamicData->mNodes) {
      if (close_enough(DropY(other.GetPos()), DropY(rest.GetPos()), 0.0001f)) {
        found = true;
        break;
      }
    }
    if (!found) {
      second->mDynamicData->AddNode(CPFNode(rest.GetPos()), *this, node);
    }
    node = (node + 1) % count;
  }
  if (second->mDynamicData->mNodes.size() < 3) {
    return false;
  }
  first->CalculateCentroidForDynamicRegion();
  first->CalculateBoundsForDynamicRegion();
  first->CalculateNodeNormalsForDynamicRegion();
  first->CalculateLinkWidthsForDynamicRegion();
  second->CalculateCentroidForDynamicRegion();
  second->CalculateBoundsForDynamicRegion();
  second->CalculateNodeNormalsForDynamicRegion();
  second->CalculateLinkWidthsForDynamicRegion();
  first->mData = NEW CPFRegionData();
  second->mData = NEW CPFRegionData();
  area.AddDynamicRegion(first.get());
  area.AddDynamicRegion(second.get());
  if (!mDynamicData) {
    mDynamicData = rstl::make_ncrc_ptr< SPFDynamicRegionData >(mRegionIdx);
  }
  mDynamicData->mChildren.push_back(first);
  mDynamicData->mChildren.push_back(second);
  return true;
}

// Cuts the box out of the region: what is inside it is obstructed then. False when the box doesn't touch the region.
bool CPFRegion::SplitForDynamicObstruction(CPFArea& area, const COBBox& box,
                                           const rstl::reserved_vector< CLineSeg, 4 >& edges,
                                           EPathFindObstructions obstruction, TUniqueId id) {
  if (mFlags & 0x18) {
    return false;
  }
  if (mDynamicData) {
    if (mDynamicData->mChildren.size() != 0) {
      bool split = false;
      for (int i = 0; i < mDynamicData->mChildren.size(); ++i) {
        split |= mDynamicData->mChildren[i]->SplitForDynamicObstruction(area, box, edges, obstruction, id);
      }
      return split;
    }
    bool covered = true; // only asked for parts
    for (int i = 0; i < GetNumNodes(); ++i) {
      if (!box.PointInside(GetNode(i).GetPos(), 0.0001f)) {
        covered = false;
        break;
      }
    }
    if (covered) {
      ModifyObstructionCount(area, obstruction, 1);
      SetObstructedByEntityId(id);
      return true;
    }
  }

  bool split = false;
  CPFRegion* inside = this;
  CPFRegion* last = nullptr;
  for (const CLineSeg& edge : edges) {
    if (last != nullptr) {
      last->mDynamicData->mChildren[1]->SplitAlongBoxEdge(
          area,
          CLineSeg(edge.GetStartPoint(), -edge.GetNormal(), (edge.GetEndPoint() - edge.GetStartPoint()).Magnitude()),
          box);
    }
    if (inside->SplitAlongBoxEdge(area, edge, box)) {
      split = true;
      last = inside;
      inside = last->mDynamicData->mChildren[0].get();
    } else {
      last = nullptr;
    }
  }
  if (!split) {
    return false;
  }
  CPFRegion* outside = mDynamicData->mChildren[1].get();
  while (outside->mDynamicData && outside->mDynamicData->mChildren.size() > 1) {
    outside = outside->mDynamicData->mChildren[1].get();
  }
  const CLineSeg& lastEdge = edges[edges.size() - 1];
  outside->SplitAlongBoxEdge(area,
                             CLineSeg(lastEdge.GetEndPoint(), lastEdge.GetNormal(),
                                      (lastEdge.GetEndPoint() - lastEdge.GetStartPoint()).Magnitude()),
                             box);

  // Link the parts that share a side.
  rstl::vector< rstl::ncrc_ptr< CPFRegion > > leaves;
  leaves.reserve(9);
  GetLeafRegions(leaves);
  for (const rstl::ncrc_ptr< CPFRegion >& leaf : leaves) {
    for (int i = 0; i < leaf->mDynamicData->mNodes.size(); ++i) {
      const CPFNode& start = leaf->mDynamicData->mNodes[i];
      const CPFNode& end = leaf->mDynamicData->mNodes[(i + 1) % leaf->mDynamicData->mNodes.size()];
      for (const rstl::ncrc_ptr< CPFRegion >& other : leaves) {
        if (other.get() != leaf.get() && other->HasNodeAtPosition(start.GetPos()) &&
            other->HasNodeAtPosition(end.GetPos())) {
          const CPFLink link(i, other->mRegionIdx, Subtract(DropY(end.GetPos()), DropY(start.GetPos())).Magnitude(),
                             CPFLink::kLT_Edge);
          leaf->mDynamicData->mLinks.reserve_by_double_for_push_back_if_overflowed();
          leaf->mDynamicData->mLinks.push_back(link);
        }
      }
    }
  }
  rstl::reserved_vector< rstl::ncrc_ptr< CPFNodeData >, 108 > nodeData;
  SetupNodeDataAndOffMeshLinksForDynamicLeafRegions(area, nodeData);

  // What was in the way of the whole region is in the way of all parts.
  for (int i = 0; i < kPFO_Max; ++i) {
    const signed char obstructions = mObstructionCounts[i];
    if (obstructions > 0) {
      for (const rstl::ncrc_ptr< CPFRegion >& leaf : leaves) {
        leaf->ModifyObstructionCount(area, EPathFindObstructions(i), obstructions);
        leaf->SetObstructedByEntityId(mObstructedBy);
      }
    }
  }
  if (inside != nullptr) {
    inside->ModifyObstructionCount(area, obstruction, 1);
    if (mObstructedBy == TUniqueId(uint(-1))) {
      inside->SetObstructedByEntityId(id);
    }
  }
  return true;
}

// Nodes at the same place share their data.
void CPFRegion::SetupNodeDataAndOffMeshLinksForDynamicLeafRegions(
    CPFArea& area, rstl::reserved_vector< rstl::ncrc_ptr< CPFNodeData >, 108 >& nodeData) {
  if (!mDynamicData) {
    return;
  }
  if (mDynamicData->mChildren.size() == 0) {
    if (const CPFRegion* whole = area.GetRegion(mDynamicData->mStaticRegion)) {
      AddOffMeshLinksForDynamicRegion(*whole);
    }
    for (int i = 0; i < mDynamicData->mNodes.size(); ++i) {
      if (mDynamicData->mNodeData.size() >= mDynamicData->mNodeData.capacity()) {
        break;
      }
      CPFNode& node = mDynamicData->mNodes[i];
      rstl::ncrc_ptr< CPFNodeData > data;
      for (const rstl::ncrc_ptr< CPFNodeData >& other : nodeData) {
        if (other->mNode != nullptr && close_enough(other->mNode->GetPos(), node.GetPos(), 0.0001f)) {
          data = other;
          break;
        }
      }
      if (!data) {
        const CPFLink* const link = GetLinkForNode(i);
        data = rstl::make_ncrc_ptr< CPFNodeData >(&node, link == nullptr);
        if (link != nullptr) {
          area.RequestUpdateInteriorNodeRadiusToExterior(data.get());
        }
        nodeData.push_back(data);
      }
      node.mData = data.get();
      mDynamicData->mNodeData.reserve_by_double_for_push_back_if_overflowed();
      mDynamicData->mNodeData.push_back(data);
    }
  }
  for (int i = 0; i < mDynamicData->mChildren.size(); ++i) {
    const rstl::ncrc_ptr< CPFRegion > child = mDynamicData->mChildren[i];
    child->SetupNodeDataAndOffMeshLinksForDynamicLeafRegions(area, nodeData);
  }
}

// The part of each of the whole region's off-mesh links that lies in this one.
void CPFRegion::AddOffMeshLinksForDynamicRegion(const CPFRegion& whole) {
  if (!mDynamicData) {
    return;
  }
  for (int i = 0; i < whole.GetNumLinks(); ++i) {
    const CPFLink& link = whole.GetLink(i);
    if (link.GetType() == CPFLink::kLT_OffMeshPoint) {
      const CPFNode& node = whole.GetOffMeshNode(link.GetNode());
      if (IsPointInside(node.GetPos())) {
        mDynamicData->AddOffMeshNode(node, *this, link.GetNode());
      }
    } else if (link.GetType() == CPFLink::kLT_OffMeshEdge) {
      const CPFNode& start = whole.GetOffMeshNode(link.GetNode());
      const CPFNode& end = whole.GetOffMeshNode((link.GetNode() + 1) % whole.GetNumOffMeshNodes());
      const CVector2f direction = Subtract(DropY(end.GetPos()), DropY(start.GetPos())).AsNormalizedOrZero();
      CVector3f hit;
      if (IsPointInside(start.GetPos())) {
        if (IsPointInside(end.GetPos())) {
          mDynamicData->AddOffMeshNode(start, whole, link.GetNode());
          mDynamicData->AddOffMeshNode(end, whole, -1);
        } else if (GetFirstRegionIntersectionPoint(start.GetPos(), direction, hit)) {
          mDynamicData->AddOffMeshNode(start, whole, link.GetNode());
          mDynamicData->AddOffMeshNode(CPFNode(hit), whole, -1);
        }
        continue;
      }
      int edge;
      if (!GetFirstRegionIntersectionPoint(start.GetPos(), direction, kEI_Unknown0, hit, edge)) {
        continue;
      }
      if (IsPointInside(end.GetPos())) {
        mDynamicData->AddOffMeshNode(CPFNode(hit), whole, link.GetNode());
        mDynamicData->AddOffMeshNode(end, whole, -1);
        continue;
      }
      CVector3f last;
      if (GetFirstRegionIntersectionPoint(hit, direction, last)) {
        mDynamicData->AddOffMeshNode(CPFNode(hit), whole, link.GetNode());
        mDynamicData->AddOffMeshNode(CPFNode(last), whole, -1);
      }
    }
  }
}
