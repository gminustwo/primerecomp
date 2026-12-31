#include "MetroidPrime/PathFinding/CPFRegionMP1.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/PathFinding/CPFAreaMP1.hpp"

#include <float.h>

CPFNodeMP1::CPFNodeMP1(CInputStream& in) : mPosition(CVector3f(in)), mNormal(CVector3f(in)) {
  mPosition = ConvertFromMP1(mPosition);
  mNormal = ConvertFromMP1(mNormal);
}

CPFLinkMP1::CPFLinkMP1(CInputStream& in)
: mNode(in.ReadInt32()), mRegion(in.ReadInt32()), m2dWidth(in.ReadReal32()), mOO2dWidth(in.ReadReal32()) {}

CPFRegionDataMP1::CPFRegionDataMP1()
: mBestPointDistSq(0.f)
, mBestPoint(CVector3f::skZeroVector)
, mCookie(-1)
, mCost(0.f)
, mG(0.f)
, mH(0.f)
, mParent(nullptr)
, mOpenLess(nullptr)
, mOpenMore(nullptr)
, mParentLink(0) {}

CPFRegionMP1::CPFRegionMP1(CPFAreaMP1& area, CInputStream& in)
: mNumNodes(in.ReadInt32())
, mStartNode(reinterpret_cast< const CPFNodeMP1* >(long(in.ReadInt32())))
, mNumLinks(in.ReadInt32())
, mStartLink(reinterpret_cast< const CPFLinkMP1* >(long(in.ReadInt32())))
, mFlags(in.ReadUint32())
, mHeight(in.ReadReal32())
, mNormal(CVector3f(in))
, mRegionIdx(in.ReadInt32())
, mCentroid(in)
, mBounds(in)
, mData(reinterpret_cast< CPFRegionDataMP1* >(long(in.ReadInt32()))) {
  mStartNode = area.LoadedNode(int(reinterpret_cast< long >(mStartNode)));
  if (mNumLinks != 0) {
    mStartLink = area.LoadedLink(int(reinterpret_cast< long >(mStartLink)));
  }
  mData = area.LoadedRegionData(mRegionIdx);
  mNormal = ConvertFromMP1(mNormal);
  mCentroid = ConvertFromMP1(mCentroid);
  mBounds = ConvertFromMP1(mBounds);
}

CPFRegionMP1::CPFRegionMP1()
: mNumNodes(0)
, mStartNode(nullptr)
, mNumLinks(0)
, mStartLink(nullptr)
, mFlags(0)
, mHeight(0.f)
, mNormal(CVector3f::skZeroVector)
, mRegionIdx(0)
, mCentroid(CVector3f::skZeroVector)
, mBounds(CAABox::skInvertedBox)
, mData(nullptr) {}

bool CPFRegionMP1::IsPointInside(const CVector3f& point) const {
  bool inside = false;
  if (mBounds.PointInside(point)) {
    int i;
    for (i = 0; i < GetNumNodes(); ++i) {
      const CPFNodeMP1& node = GetNode(i);
      const CVector3f delta = point - node.GetPos();
      if (CVector3f::Dot(delta, node.GetNormal()) < 0.f) {
        break;
      }
    }
    if (i == GetNumNodes()) {
      CVector3f delta = point - GetNode(0).GetPos();
      if (CVector3f::Dot(delta, GetNormal()) >= 0.f) {
        const CVector3f height = GetHeight() * CVector3f::skUpVector;
        delta -= height;
        if (CVector3f::Dot(delta, GetNormal()) <= 0.f) {
          inside = true;
        }
      }
    }
  }
  return inside;
}

float CPFRegionMP1::PointHeight(const CVector3f& point) const {
  return CVector3f::Dot(point - GetNode(0).GetPos(), GetNormal());
}

bool CPFRegionMP1::FindClosestPointOnPolygon(const rstl::vector< CVector3f >& polyPoints,
                                             const CVector3f& normal, const CVector3f& point,
                                             bool excludePolyPoints) const {
  bool found = false;
  const int numPoints = polyPoints.size();
  int i;
  for (i = 0; i < numPoints; ++i) {
    const CVector3f delta = point - polyPoints[i];
    const CVector3f edge = polyPoints[(i + 1) % numPoints] - polyPoints[i];
    const CVector3f edgeNormal = CVector3f::Cross(edge, normal);
    if (CVector3f::Dot(delta, edgeNormal) < 0.f) {
      break;
    }
  }

  if (i == numPoints) {
    const CVector3f delta = polyPoints[0] - point;
    const float distance = CVector3f::Dot(delta, normal);
    const float distanceSq = distance * distance;
    if (distanceSq < Data()->GetBestDistanceSquared()) {
      found = true;
      Data()->SetBestDistanceSquared(distanceSq);
      Data()->SetBestPoint(point + normal * distance);
    }
  } else {
    bool projected = false;
    for (i = 0; i < numPoints; ++i) {
      CVector3f delta = point - polyPoints[(i + 1) % numPoints];
      CVector3f edge = polyPoints[(i + 1) % numPoints] - polyPoints[i];
      const CVector3f edgeNormal = CVector3f::Cross(edge, normal);
      if (CVector3f::Dot(delta, edgeNormal) < 0.f && CVector3f::Dot(delta, edge) <= 0.f) {
        delta += edge;
        if (CVector3f::Dot(delta, edge) >= 0.f) {
          projected = true;
          edge.Normalize();
          delta -= CVector3f::Dot(delta, edge) * edge;
          const float distanceSq = delta.MagSquared();
          if (distanceSq < Data()->GetBestDistanceSquared()) {
            found = true;
            Data()->SetBestDistanceSquared(distanceSq);
            Data()->SetBestPoint(point - delta);
          }
          break;
        }
      }
    }
    if (!projected && !excludePolyPoints) {
      for (i = 0; i < numPoints; ++i) {
        const CVector3f delta = point - polyPoints[i];
        const float distanceSq = delta.MagSquared();
        if (distanceSq < Data()->GetBestDistanceSquared()) {
          found = true;
          Data()->SetBestDistanceSquared(distanceSq);
          Data()->SetBestPoint(polyPoints[i]);
        }
      }
    }
  }
  return found;
}

bool CPFRegionMP1::FindBestPoint(rstl::vector< CVector3f >& polyPoints, const CVector3f& point, uint flags,
                                 float paddingSq) const {
  bool found = false;
  Data()->SetBestDistanceSquared(paddingSq);
  if (!(flags & 2)) {
    for (int i = 0; i < GetNumNodes(); ++i) {
      const CPFNodeMP1& node = GetNode(i);
      const CPFNodeMP1& nextNode = GetNode((i + 1) % GetNumNodes());
      polyPoints.clear();
      polyPoints.push_back(node.GetPos());
      polyPoints.push_back(node.GetPos());
      polyPoints.back()[1] += GetHeight();
      polyPoints.push_back(nextNode.GetPos());
      polyPoints.back()[1] += GetHeight();
      polyPoints.push_back(nextNode.GetPos());
      found |= FindClosestPointOnPolygon(polyPoints, node.GetNormal(), point, true);
    }
  }
  polyPoints.clear();
  for (int i = 0; i < GetNumNodes(); ++i) {
    polyPoints.push_back(GetNode(i).GetPos());
  }
  found |= FindClosestPointOnPolygon(polyPoints, GetNormal(), point, false);
  if (!(flags & 2)) {
    polyPoints.clear();
    for (int i = GetNumNodes() - 1; i >= 0; --i) {
      polyPoints.push_back(GetNode(i).GetPos());
      polyPoints.back()[1] += GetHeight();
    }
    found |= FindClosestPointOnPolygon(polyPoints, -GetNormal(), point, false);
  }
  return found;
}

void CPFRegionMP1::SetLinkTo(int index) const {
  for (int i = 0; i < GetNumLinks(); ++i) {
    if (GetLink(i)->GetRegion() == index) {
      Data()->SetPathLink(i);
      return;
    }
  }
}

void CPFRegionMP1::DropToGround(CVector3f& point) const {
  point[1] -= CVector3f::Dot(point - GetNode(0).GetPos(), GetNormal()) / GetNormal().GetY();
}

CVector3f CPFRegionMP1::GetLinkMidPoint(const CPFLinkMP1& link) const {
  const CPFNodeMP1& node = GetNode(link.GetNode());
  const CPFNodeMP1& nextNode = GetNode((link.GetNode() + 1) % GetNumNodes());
  return (node.GetPos() + nextNode.GetPos()) * 0.5f;
}

static inline CVector2f DropY(const CVector3f& v) { return CVector2f(v.GetX(), v.GetZ()); }

CVector3f CPFRegionMP1::FitThroughLink2d(const CVector3f& source, const CPFLinkMP1& link,
                                         const CVector3f& destination, float radius) const {
  const CPFNodeMP1& node = GetNode(link.GetNode());
  const CPFNodeMP1& nextNode = GetNode((link.GetNode() + 1) % GetNumNodes());
  const CVector3f edge = nextNode.GetPos() - node.GetPos();
  float t = 0.5f;
  if (radius < 0.5f * link.Get2dWidth()) {
    CVector2f edge2d = DropY(edge);
    edge2d *= link.GetOO2dWidth();
    const CVector3f sourceDelta = source - node.GetPos();
    const float sourceDistance = CVector3f::Dot(sourceDelta, node.GetNormal());
    const float sourceAlong = CVector2f::Dot(edge2d, DropY(sourceDelta));
    const CVector3f destinationDelta = destination - node.GetPos();
    const float destinationDistance = -CVector3f::Dot(destinationDelta, node.GetNormal());
    const float destinationAlong = CVector2f::Dot(edge2d, DropY(destinationDelta));
    const float distance = sourceDistance + destinationDistance;
    if (distance > FLT_EPSILON) {
      t = (1.f / distance) * (destinationDistance * sourceAlong + sourceDistance * destinationAlong);
      t = CMath::Clamp(radius, t, link.Get2dWidth() - radius);
      t *= link.GetOO2dWidth();
    }
  }
  return node.GetPos() + edge * t;
}

CVector3f CPFRegionMP1::FitThroughLink3d(const CVector3f& source, const CPFLinkMP1& link, float height,
                                         const CVector3f& destination, float radius, float halfHeight) const {
  const CPFNodeMP1& node = GetNode(link.GetNode());
  const CPFNodeMP1& nextNode = GetNode((link.GetNode() + 1) % GetNumNodes());
  const CVector3f edge = nextNode.GetPos() - node.GetPos();
  const float sourceDistance = CVector3f::Dot(source - node.GetPos(), node.GetNormal());
  const float destinationDistance = CVector3f::Dot(node.GetPos() - destination, node.GetNormal());
  const float distance = sourceDistance + destinationDistance;
  float t = 0.5f;
  if (radius < 0.5f * link.Get2dWidth()) {
    CVector2f edge2d = DropY(edge);
    edge2d *= link.GetOO2dWidth();
    const float sourceAlong = CVector2f::Dot(edge2d, DropY(source - node.GetPos()));
    const float destinationAlong = CVector2f::Dot(edge2d, DropY(destination - node.GetPos()));
    if (distance > FLT_EPSILON) {
      // The GameCube game works this out, too, but never uses it.
      t = (1.f / distance) * (destinationDistance * sourceAlong + sourceDistance * destinationAlong);
      t = CMath::Clamp(radius, t, link.Get2dWidth() - radius);
      t *= link.GetOO2dWidth();
    }
  }
  CVector3f result = node.GetPos() + edge * t;
  if (halfHeight < 0.5f * height) {
    float y = 0.5f * (source.GetY() + destination.GetY());
    if (distance > FLT_EPSILON) {
      y = (1.f / distance) * (destinationDistance * source.GetY() + sourceDistance * destination.GetY());
    }
    result[1] = CMath::Clamp(halfHeight + result.GetY(), y, height + result.GetY() - halfHeight);
  } else {
    result[1] = 0.5f * (source.GetY() + destination.GetY());
  }
  return result;
}
