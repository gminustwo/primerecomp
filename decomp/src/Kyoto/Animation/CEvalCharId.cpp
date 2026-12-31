#include "Kyoto/Animation/CAnimCollisionPrim.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/CEvalId.hpp"
#include "Kyoto/Animation/CEvalMemBuilder.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/IPrimitiveShape.hpp"

float get_uniform_scale(const CChar* chr, CTransform4f* xf);
float get_uniform_actor_scale(const CChar* chr, CTransform4f* xf);
float get_uniform_scale_none(const CChar* chr, CTransform4f* xf);
CVector3f get_vector_scale(const CChar* chr, CTransform4f* xf);
CVector3f get_vector_actor_scale(const CChar* chr, CTransform4f* xf);
CVector3f get_vector_scale_none(const CChar* chr, CTransform4f* xf);

typedef float (*TUniformScaleFunc)(const CChar* chr, CTransform4f* xf);
typedef CVector3f (*TVectorScaleFunc)(const CChar* chr, CTransform4f* xf);

// Weak: the game reads the tables, our compiler would call their functions directly.
extern const TUniformScaleFunc sUniformScaleSet[3];
extern const TVectorScaleFunc sVectorScaleSet[3];
[[gnu::weak]] const TUniformScaleFunc sUniformScaleSet[3] = {
    get_uniform_scale, get_uniform_actor_scale, get_uniform_scale_none};
[[gnu::weak]] const TVectorScaleFunc sVectorScaleSet[3] = {
    get_vector_scale, get_vector_actor_scale, get_vector_scale_none};

template < typename T >
static inline const T& DataAt(CAnimCollisionPrimInst* inst, int idx) {
  return *reinterpret_cast< const T* >(reinterpret_cast< const uint* >(inst->GetData()) + idx);
}

template < typename T >
static inline const T& PartOf(CAnimCollisionPrimInst* inst, uint idx) {
  return DataAt< T >(inst, idx & 0xfff);
}

void CEvalCharId::UpdateSphere(uint idx, CAnimCollisionPrimInst* inst, const CChar* chr) {
  const NEval::CEvalSpherePrimData& data = PartOf< NEval::CEvalSpherePrimData >(inst, idx);
  CTransform4f xf = chr->GetTransform(data.mNode);
  CSphereShape* const shape = static_cast< CSphereShape* >(inst->GetShape());
  const CVector3f center = xf * DataAt< CVector3f >(inst, data.mCenter);
  const float radius = DataAt< float >(inst, data.mRadius);
  const float scale = sUniformScaleSet[data.mScale](chr, &xf);
  shape->mOffset = center;
  shape->mRadius = radius * scale;
}

void CEvalCharId::UpdateAABox(uint idx, CAnimCollisionPrimInst* inst, const CChar* chr) {
  const NEval::CEvalAABoxPrimData& data = PartOf< NEval::CEvalAABoxPrimData >(inst, idx);
  CTransform4f xf = chr->GetTransform(data.mNode);
  CBoxShape* const shape = static_cast< CBoxShape* >(inst->GetShape());
  const float scale = sUniformScaleSet[data.mScale](chr, &xf);
  shape->mOffset = xf * DataAt< CVector3f >(inst, data.mCenter);
  shape->mMin = scale * DataAt< CVector3f >(inst, data.mMin);
  shape->mMax = scale * DataAt< CVector3f >(inst, data.mMax);
}

void CEvalCharId::UpdateOBBox(uint idx, CAnimCollisionPrimInst* inst, const CChar* chr) {
  const NEval::CEvalOBBoxData& data = PartOf< NEval::CEvalOBBoxData >(inst, idx);
  COBBoxShape* const shape = static_cast< COBBoxShape* >(inst->GetShape());
  sPrimSet[data.mTransform.mType](data.mTransform.mIdx, inst, chr);
  const CVector3f scale = sVectorScaleSet[data.mScale](chr, &shape->mBox.mTransform);
  shape->mBox.mExtents =
      CVector3f::ByElementMultiply(scale, DataAt< CVector3f >(inst, data.mExtents));
}

void CEvalCharId::UpdateOOBoxTransform_Std(uint idx, CAnimCollisionPrimInst* inst,
                                           const CChar* chr) {
  const NEval::CEvalOBBoxTransformData& data = PartOf< NEval::CEvalOBBoxTransformData >(inst, idx);
  CTransform4f& xf = static_cast< COBBoxShape* >(inst->GetShape())->mBox.mTransform;
  xf = chr->GetTransform(data.mNode);
  xf.SetTranslation(xf * DataAt< CVector3f >(inst, data.mTranslation));
  if (data.mRotation >= 0) {
    xf = xf * DataAt< CQuaternion >(inst, data.mRotation).BuildTransform4f();
  }
}

void CEvalCharId::UpdateCapsule(uint idx, CAnimCollisionPrimInst* inst, const CChar* chr) {
  const NEval::CEvalCapsulePrimData& data = PartOf< NEval::CEvalCapsulePrimData >(inst, idx);
  sPrimSet[data.mTransform.mType](data.mTransform.mIdx, inst, chr);
  CCapsuleShape* const shape = static_cast< CCapsuleShape* >(inst->GetShape());
  const CVector3f scale = sVectorScaleSet[data.mScale](chr, &shape->mTransform);
  shape->mCapsule =
      CCapsule(CVector3f::ByElementMultiply(scale, DataAt< CVector3f >(inst, data.mStart)),
               CVector3f::ByElementMultiply(scale, DataAt< CVector3f >(inst, data.mEnd)),
               scale.GetX() * DataAt< float >(inst, data.mRadius));
}

static inline void MoveTransform(CTransform4f& xf, CAnimCollisionPrimInst* inst, int translation,
                                 int rotation) {
  if (translation >= 0) {
    xf.SetTranslation(xf * DataAt< CVector3f >(inst, translation));
  }
  if (rotation >= 0) {
    xf = xf * DataAt< CQuaternion >(inst, rotation).BuildTransform4f();
  }
}

void CEvalCharId::UpdateCapsuleTransform_Std(uint idx, CAnimCollisionPrimInst* inst,
                                             const CChar* chr) {
  const NEval::CEvalCapsuleTransformData& data =
      PartOf< NEval::CEvalCapsuleTransformData >(inst, idx);
  CTransform4f& xf = static_cast< CCapsuleShape* >(inst->GetShape())->mTransform;
  xf = chr->GetTransform(data.mNode);
  MoveTransform(xf, inst, data.mTranslation, data.mRotation);
}

void CEvalCharId::UpdateCylinder(uint idx, CAnimCollisionPrimInst* inst, const CChar* chr) {
  const NEval::CEvalCylinderPrimData& data = PartOf< NEval::CEvalCylinderPrimData >(inst, idx);
  sPrimSet[data.mTransform.mType](data.mTransform.mIdx, inst, chr);
  CCappedCylinderShape* const shape = static_cast< CCappedCylinderShape* >(inst->GetShape());
  const CVector3f scale = sVectorScaleSet[data.mScale](chr, &shape->mTransform);
  shape->mCylinder = CCappedCylinder::FromEndPoints(
      CVector3f::ByElementMultiply(scale, DataAt< CVector3f >(inst, data.mStart)),
      CVector3f::ByElementMultiply(scale, DataAt< CVector3f >(inst, data.mEnd)),
      scale.GetX() * DataAt< float >(inst, data.mRadius));
}

void CEvalCharId::UpdateCylinderTransform_Std(uint idx, CAnimCollisionPrimInst* inst,
                                              const CChar* chr) {
  const NEval::CEvalCylinderTransformData& data =
      PartOf< NEval::CEvalCylinderTransformData >(inst, idx);
  CTransform4f& xf = static_cast< CCappedCylinderShape* >(inst->GetShape())->mTransform;
  xf = chr->GetTransform(data.mNode);
  MoveTransform(xf, inst, data.mTranslation, data.mRotation);
}

[[gnu::weak]] const CEvalCharId::TPrimFunc CEvalCharId::sPrimSet[8] = {
    UpdateSphere,  UpdateAABox,                UpdateOBBox,    UpdateOOBoxTransform_Std,
    UpdateCapsule, UpdateCapsuleTransform_Std, UpdateCylinder, UpdateCylinderTransform_Std,
};

float get_uniform_scale_none(const CChar*, CTransform4f*) { return 1.f; }

float get_uniform_scale(const CChar*, CTransform4f* xf) {
  const CVector3f x = xf->GetColumn(0);
  return CMath::SqrtF(x.GetX() * x.GetX() + x.GetY() * x.GetY() + x.GetZ() * x.GetZ());
}

float get_uniform_actor_scale(const CChar* chr, CTransform4f*) {
  return chr->GetPose().GetObjectInfo().mScale.GetX();
}

CVector3f get_vector_scale(const CChar*, CTransform4f* xf) {
  return xf->ExtractAndRemoveAxisScale();
}

CVector3f get_vector_actor_scale(const CChar* chr, CTransform4f* xf) {
  xf->Orthonormalize();
  return chr->GetPose().GetObjectInfo().mScale;
}

CVector3f get_vector_scale_none(const CChar*, CTransform4f* xf) {
  xf->Orthonormalize();
  return CVector3f::skOneVector;
}
