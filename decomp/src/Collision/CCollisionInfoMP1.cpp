#include "Collision/CCollisionInfoMP1.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"

CCollisionInfoMP1::CCollisionInfoMP1(const CVector3f& point, const CMaterialListMP1& left,
                                     const CMaterialListMP1& right, const CVector3f& normal)
: mPoint(point)
, mExtentX(CVector3f::skZeroVector)
, mExtentY(CVector3f::skZeroVector)
, mExtentZ(CVector3f::skZeroVector)
, mValid(true)
, mHasExtents(false)
, mMaterialLeft(right)
, mMaterialRight(left)
, mNormalLeft(normal)
, mNormalRight(-normal) {}

CCollisionInfoMP1::CCollisionInfoMP1(const CVector3f& point, const CMaterialListMP1& left,
                                     const CMaterialListMP1& right, const CVector3f& leftNormal,
                                     const CVector3f& rightNormal)
: mPoint(point)
, mExtentX(CVector3f::skZeroVector)
, mExtentY(CVector3f::skZeroVector)
, mExtentZ(CVector3f::skZeroVector)
, mValid(true)
, mHasExtents(false)
, mMaterialLeft(right)
, mMaterialRight(left)
, mNormalLeft(leftNormal)
, mNormalRight(rightNormal) {}

CCollisionInfoMP1::CCollisionInfoMP1(const CAABox& box, const CMaterialListMP1& left, const CMaterialListMP1& right,
                                     const CVector3f& leftNormal, const CVector3f& rightNormal)
: mPoint(box.GetMinPoint())
, mExtentX(box.GetMaxPoint().GetX() - box.GetMinPoint().GetX(), 0.f, 0.f)
, mExtentY(0.f, box.GetMaxPoint().GetY() - box.GetMinPoint().GetY(), 0.f)
, mExtentZ(0.f, 0.f, box.GetMaxPoint().GetZ() - box.GetMinPoint().GetZ())
, mValid(true)
, mHasExtents(true)
, mMaterialLeft(right)
, mMaterialRight(left)
, mNormalLeft(leftNormal)
, mNormalRight(rightNormal) {}

CCollisionInfoMP1::CCollisionInfoMP1(const CCollisionInfoMP1& other, ESwapMaterials)
: mPoint(other.mPoint)
, mExtentX(other.mExtentX)
, mExtentY(other.mExtentY)
, mExtentZ(other.mExtentZ)
, mValid(other.mValid)
, mHasExtents(other.mHasExtents)
, mMaterialLeft(other.mMaterialRight)
, mMaterialRight(other.mMaterialLeft)
, mNormalLeft(other.mNormalRight)
, mNormalRight(other.mNormalLeft) {}

CCollisionInfoMP1::CCollisionInfoMP1(EInvalid)
: mPoint(0.f, 0.f, 0.f)
, mExtentX(0.f, 0.f, 0.f)
, mExtentY(0.f, 0.f, 0.f)
, mExtentZ(0.f, 0.f, 0.f)
, mValid(false)
, mHasExtents(false)
, mNormalLeft(0.f, 0.f, 0.f)
, mNormalRight(0.f, 0.f, 0.f) {}

CAABox CCollisionInfoMP1::MakeBoundingBox() const {
  if (mHasExtents) {
    return CAABox(mPoint, CVector3f(mPoint.GetX() + mExtentX.GetX(), mPoint.GetY() + mExtentY.GetY(),
                                    mPoint.GetZ() + mExtentZ.GetZ()));
  }
  CAABox box = CAABox::skInvertedBox;
  for (int i = 0; i < 8; ++i) {
    CVector3f point = mPoint;
    if ((i & 1) != 0) {
      point += mExtentX;
    }
    if ((i & 2) != 0) {
      point += mExtentY;
    }
    if ((i & 4) != 0) {
      point += mExtentZ;
    }
    box.AccumulateBounds(point);
  }
  return box;
}

CVector3f CCollisionInfoMP1::GetExtreme() const { return mPoint + mExtentX + mExtentY + mExtentZ; }

void CCollisionInfoMP1::Swap() {
  const CMaterialListMP1 material = mMaterialLeft;
  mMaterialLeft = mMaterialRight;
  mMaterialRight = material;
  mNormalLeft = -mNormalLeft;
  mNormalRight = -mNormalRight;
}

void CCollisionInfoMP1::Transform(const CTransform4f& xf) {
  mPoint = xf * mPoint;
  mExtentX = xf.Rotate(mExtentX);
  mExtentY = xf.Rotate(mExtentY);
  mExtentZ = xf.Rotate(mExtentZ);
  mHasExtents = false;
  mNormalLeft = xf.Rotate(mNormalLeft);
  mNormalRight = xf.Rotate(mNormalRight);
}
