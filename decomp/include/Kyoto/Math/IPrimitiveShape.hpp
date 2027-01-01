#pragma once

#include "Collision/COBBox.hpp"
#include "Kyoto/Math/CCapsule.hpp"
#include "Kyoto/Math/CCappedCylinder.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"

class CAABox;

// A shape around an object, such as the area a component looks at. Fields and the enums' values are guesses.
class IPrimitiveShape {
public:
  enum EShape { kST_Sphere, kST_AABox, kST_OBBox, kST_Capsule, kST_CappedCylinder };
  typedef EShape EShapeType;
  // Whether the shape's offset turns with the object.
  enum EOffsetSpace { kOS_World, kOS_Local };

  virtual ~IPrimitiveShape() {}
  virtual EShapeType GetShapeType() const = 0;
  virtual void PutTo(COutputStream& out) const = 0;
  virtual CAABox BuildBounds() const = 0;
};
CHECK_SIZEOF(IPrimitiveShape, 0x8);

class CSphereShape : public IPrimitiveShape {
public:
  CSphereShape(CInputStream& in);
  CSphereShape(float radius, const CVector3f& offset, EOffsetSpace space);
  EShapeType GetShapeType() const override { return kST_Sphere; }
  void PutTo(COutputStream& out) const override;
  CAABox BuildBounds() const override;

  inline float GetRadius() const { return mRadius; }
  inline const CVector3f& GetOffset() const { return mOffset; }

private:
  friend class CEvalCharId; // moves the shapes of characters

  float mRadius;
  CVector3f mOffset;
  bool mLocalOffset;
};
CHECK_SIZEOF(CSphereShape, 0x20);

class CBoxShape : public IPrimitiveShape {
public:
  CBoxShape(CInputStream& in);
  CBoxShape(const CVector3f& offset, const CVector3f& min, const CVector3f& max, EOffsetSpace space);
  void PutTo(COutputStream& out) const override;
  CAABox BuildBounds() const override;

  inline const CVector3f& GetOffset() const { return mOffset; }
  inline const CVector3f& GetMin() const { return mMin; }
  inline const CVector3f& GetMax() const { return mMax; }

private:
  friend class CEvalCharId; // moves the shapes of characters

  CVector3f mOffset;
  CVector3f mMin;
  CVector3f mMax;
  bool mLocalOffset;
};
CHECK_SIZEOF(CBoxShape, 0x30);

class CAABoxShape : public CBoxShape {
public:
  CAABoxShape(CInputStream& in);
  CAABoxShape(const CVector3f& offset, const CVector3f& min, const CVector3f& max, EOffsetSpace space);
  EShapeType GetShapeType() const override { return kST_AABox; }
};
CHECK_SIZEOF(CAABoxShape, 0x30);

class COBBoxShape : public IPrimitiveShape {
public:
  COBBoxShape(CInputStream& in);
  // The rotation is in degrees, around X, Y and Z.
  COBBoxShape(const CVector3f& offset, const CVector3f& rotation, const CVector3f& size, EOffsetSpace space);
  EShapeType GetShapeType() const override { return kST_OBBox; }
  void PutTo(COutputStream& out) const override;
  CAABox BuildBounds() const override;

  inline const COBBox& GetBox() const { return mBox; }

private:
  friend class CEvalCharId; // moves the shapes of characters

  COBBox mBox;
  bool mLocalOffset;
};
CHECK_SIZEOF(COBBoxShape, 0x48);

class CCapsuleShape : public IPrimitiveShape {
public:
  CCapsuleShape(CInputStream& in);
  CCapsuleShape(const CVector3f& a, const CVector3f& b, const CTransform4f& xf, float radius, EOffsetSpace space);
  EShapeType GetShapeType() const override { return kST_Capsule; }
  void PutTo(COutputStream& out) const override;
  CAABox BuildBounds() const override;

  inline const CCapsule& GetCapsule() const { return mCapsule; }
  inline CCapsule& Capsule() { return mCapsule; } // the names are guesses
  inline void SetTransform(const CTransform4f& xf) { mTransform = xf; }
  inline const CTransform4f& GetTransform() const { return mTransform; }
  inline bool HasLocalOffset() const { return mLocalOffset; } // the name is a guess

private:
  friend class CEvalCharId; // moves the shapes of characters

  CCapsule mCapsule;
  CTransform4f mTransform;
  bool mLocalOffset;
};
CHECK_SIZEOF(CCapsuleShape, 0x58);

class CCappedCylinderShape : public IPrimitiveShape {
public:
  CCappedCylinderShape(CInputStream& in);
  CCappedCylinderShape(const CVector3f& a, const CVector3f& b, const CTransform4f& xf, float radius,
                       EOffsetSpace space);
  EShapeType GetShapeType() const override { return kST_CappedCylinder; }
  void PutTo(COutputStream& out) const override;
  CAABox BuildBounds() const override;

  inline const CCappedCylinder& GetCylinder() const { return mCylinder; }
  inline CCappedCylinder& Cylinder() { return mCylinder; } // the names are guesses
  inline void SetTransform(const CTransform4f& xf) { mTransform = xf; }
  inline const CTransform4f& GetTransform() const { return mTransform; }
  inline bool HasLocalOffset() const { return mLocalOffset; } // the name is a guess

private:
  friend class CEvalCharId; // moves the shapes of characters

  CCappedCylinder mCylinder;
  CTransform4f mTransform;
  bool mLocalOffset;
};
CHECK_SIZEOF(CCappedCylinderShape, 0x60);
