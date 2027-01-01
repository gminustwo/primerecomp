#include "Kyoto/Animation/CAnimCollisionPrim.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CEvalMemBuilder.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/CCRC32.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "rstl/new.hpp"

CAnimCollisionPrim::CAnimCollisionPrim() : mDataSize(0), mShape(IPrimitiveShape::EShape(-1)), mId(CGuid::skInvalidGuidBase) {}

CAnimCollisionPrim::~CAnimCollisionPrim() {}

CAnimCollisionPrim* CAnimCollisionPrim::New(CInputStream& in) {
  const int dataSize = in.ReadInt32();
  CAnimCollisionPrim* const prim =
      ::new (CMemory::Alloc(dataSize + sizeof(CAnimCollisionPrim), IAllocator::kHI_None, IAllocator::kSC_Default, 8,
                            "NA", "uint8")) CAnimCollisionPrim();
  prim->mDataSize = dataSize;
  prim->mName = CStringHashedCase(in);
  prim->mShape = IPrimitiveShape::EShape(in.ReadInt32());
  prim->mEval = CEvalId(in);
  prim->mId = CGuid(in);
  NEval::CEvalMemBuilder::SerializeInData(in, prim->GetData(), prim->mDataSize);
  return prim;
}

CAnimCollisionPrim* CAnimCollisionPrim::New(int dataSize, const CStringHashedCase& name, const CGuid& id,
                                            IPrimitiveShape::EShape shape, const CEvalId& eval) {
  CAnimCollisionPrim* const prim =
      ::new (CMemory::Alloc(dataSize + sizeof(CAnimCollisionPrim), IAllocator::kHI_None, IAllocator::kSC_Default, 8,
                            "NA", "uint8")) CAnimCollisionPrim();
  prim->mDataSize = dataSize;
  prim->mName = name;
  prim->mShape = shape;
  prim->mEval = eval;
  prim->mId = id;
  return prim;
}

rstl::ncrc_ptr< CAnimCollisionPrimInst > CAnimCollisionPrim::CreateInst() const {
  IPrimitiveShape* shape = nullptr;
  switch (mShape) {
  case IPrimitiveShape::kST_Sphere:
    shape = NEW CSphereShape(0.f, CVector3f::skZeroVector, IPrimitiveShape::kOS_Local);
    break;
  case IPrimitiveShape::kST_AABox:
    shape = NEW CAABoxShape(CVector3f::skZeroVector, CVector3f::skZeroVector, CVector3f::skZeroVector, IPrimitiveShape::kOS_Local);
    break;
  case IPrimitiveShape::kST_OBBox:
    shape = NEW COBBoxShape(CVector3f::skZeroVector, CVector3f::skZeroVector, CVector3f::skZeroVector, IPrimitiveShape::kOS_Local);
    break;
  case IPrimitiveShape::kST_Capsule:
    shape = NEW CCapsuleShape(CVector3f::skZeroVector, CVector3f::skZeroVector, CTransform4f::skIdentity, 0.f,
                              IPrimitiveShape::kOS_Local);
    break;
  case IPrimitiveShape::kST_CappedCylinder:
    shape = NEW CCappedCylinderShape(CVector3f::skZeroVector, CVector3f::skZeroVector, CTransform4f::skIdentity, 0.f,
                                     IPrimitiveShape::kOS_Local);
    break;
  }
  void* const memory = CMemory::Alloc(mDataSize + sizeof(CAnimCollisionPrimInst), IAllocator::kHI_None,
                                      IAllocator::kSC_Default, 8, "NA", "uint8");
  return rstl::ncrc_ptr< CAnimCollisionPrimInst >(::new (memory) CAnimCollisionPrimInst(this, shape));
}

CAnimCollisionPrimInst::CAnimCollisionPrimInst(const CAnimCollisionPrim* prim, IPrimitiveShape* shape)
: mType(prim->mShape), mIdHash(CalcIdHash(prim->mId)), mShape(shape), mEval(prim->mEval) {
  CBasics::FastMemCopy(GetData(), prim->GetData(), prim->mDataSize);
}

uint CAnimCollisionPrimInst::CalcIdHash(const CGuid& id) { return CCRC32::CalculateOnGuid(id); }

CAnimCollisionPrimInst::~CAnimCollisionPrimInst() {}
