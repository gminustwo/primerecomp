#pragma once

#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

class CAABox;
class CTransform4f;

// One collision as the GameCube game described it.
class CCollisionInfoMP1 {
public:
  enum EInvalid { kI_Invalid };
  enum ESwapMaterials { kSM_Swap };

  CCollisionInfoMP1(const CVector3f& point, const CMaterialListMP1& left,
                    const CMaterialListMP1& right, const CVector3f& normal);
  CCollisionInfoMP1(const CVector3f& point, const CMaterialListMP1& left,
                    const CMaterialListMP1& right, const CVector3f& leftNormal,
                    const CVector3f& rightNormal);
  CCollisionInfoMP1(const CAABox& box, const CMaterialListMP1& left, const CMaterialListMP1& right,
                    const CVector3f& leftNormal, const CVector3f& rightNormal);
  CCollisionInfoMP1(const CCollisionInfoMP1& other, ESwapMaterials);
  CCollisionInfoMP1(EInvalid);

  CAABox MakeBoundingBox() const;
  CVector3f GetExtreme() const;
  void Swap();
  void Transform(const CTransform4f& xf);

  inline bool IsValid() const { return mValid; }
  inline const CMaterialListMP1& GetMaterialLeft() const { return mMaterialLeft; }
  inline const CMaterialListMP1& GetMaterialRight() const { return mMaterialRight; }
  inline const CVector3f& GetNormalLeft() const { return mNormalLeft; }
  inline const CVector3f& GetNormalRight() const { return mNormalRight; }
  inline const CVector3f& GetPoint() const { return mPoint; }
  inline void SetPoint(const CVector3f& point) { mPoint = point; }
  inline void SetMaterialLeft(const CMaterialListMP1& list) { mMaterialLeft = list; }
  inline void SetNormalLeft(const CVector3f& normal) { mNormalLeft = normal; }
  inline void SetNormalRight(const CVector3f& normal) { mNormalRight = normal; }

private:
  CVector3f mPoint;
  CVector3f mExtentX;
  CVector3f mExtentY;
  CVector3f mExtentZ;
  bool mValid;
  bool mHasExtents;
  CMaterialListMP1 mMaterialLeft;
  CMaterialListMP1 mMaterialRight;
  CVector3f mNormalLeft;
  CVector3f mNormalRight;
};
CHECK_SIZEOF(CCollisionInfoMP1, 0x60);
