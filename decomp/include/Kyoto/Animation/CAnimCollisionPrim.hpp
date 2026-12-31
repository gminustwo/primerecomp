#pragma once

#include "Kyoto/Animation/CEvalId.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/Math/IPrimitiveShape.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CInputStream;

// A shape that follows a node of a character; what its function needs comes after it. The names of the fields are
// guesses.
class CAnimCollisionPrim {
public:
  CAnimCollisionPrim();
  ~CAnimCollisionPrim();

  static CAnimCollisionPrim* New(CInputStream& in);
  static CAnimCollisionPrim* New(int dataSize, const CStringHashedCase& name, const CGuid& id,
                                 IPrimitiveShape::EShape shape, const CEvalId& eval);
  rstl::ncrc_ptr< CAnimCollisionPrimInst > CreateInst() const;

  inline uchar* GetData() { return reinterpret_cast< uchar* >(this + 1); }
  inline const uchar* GetData() const { return reinterpret_cast< const uchar* >(this + 1); }
  inline const CStringHashedCase& GetName() const { return mName; }
  inline const CGuid& GetId() const { return mId; }

private:
  friend class CAnimCollisionPrimInst;

  int mDataSize;
  CStringHashedCase mName;
  IPrimitiveShape::EShape mShape;
  CEvalId mEval;
  CGuid mId;
};
CHECK_SIZEOF(CAnimCollisionPrim, 0x40);

// One of a certain character's. The names of the fields are guesses.
class CAnimCollisionPrimInst {
public:
  CAnimCollisionPrimInst(const CAnimCollisionPrim* prim, IPrimitiveShape* shape);
  ~CAnimCollisionPrimInst();

  static uint CalcIdHash(const CGuid& id);

  inline void Update(const CChar* chr) { CEvalCharId::sPrimSet[mEval.mType](mEval.mIdx, this, chr); }
  inline IPrimitiveShape* GetShape() const { return mShape.get(); }
  inline uchar* GetData() { return reinterpret_cast< uchar* >(this + 1); }

private:
  IPrimitiveShape::EShape mType;
  uint mIdHash;
  rstl::single_ptr< IPrimitiveShape > mShape;
  CEvalId mEval;
};
CHECK_SIZEOF(CAnimCollisionPrimInst, 0x18);
