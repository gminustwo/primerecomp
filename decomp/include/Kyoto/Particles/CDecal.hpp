#pragma once

#include "Kyoto/Graphics/CDecalMaterialOverride.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Particles/CDecalDescription.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/array.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CUnitVector3f;

// One mark that a shot left: a picture on the wall, a model, or both. The names of the members are guesses.
class CDecal {
public:
  typedef rstl::tracked_allocator< IAllocator::ECategory(15), IAllocator::EHint(0), 8 > TAllocator;
  typedef rstl::array< rstl::ncrc_ptr< CDecalMaterialOverride >, 2 > TOverrides; // of both layers

  CDecal(const TToken< CDecalDescription >& desc, uint seed, const CTransform4f& xf, const CUnitVector3f& normal);

  void Update(double dt);
  void UpdateMaterialData(TOverrides& out);

  inline const CDecalDescription& GetDescription() const { return **mDescription; }
  inline const CTransform4f& GetTransform() const { return mTransform; }
  inline const CTransform4f& GetPictureTransform() const { return mPictureTransform; }
  inline const CVector3f& GetPictureSize() const { return mPictureSize; }
  inline const CRelAngle& GetRotation() const { return mRotation; }
  inline bool IsPictureDone() const { return (mDone & kD_Picture) != 0; }
  inline bool IsDone() const { return mDone == (kD_Model | kD_Picture); }

private:
  enum EDone { kD_Model = 1, kD_Picture = 2 };

  TLockedToken< CDecalDescription > mDescription;
  CRandom16 mRandom;
  CTransform4f mTransform;
  CTransform4f mPictureTransform; // turned
  CVector3f mPictureSize;
  int mPictureLifetime;
  int mModelLifetime;
  int mFrame;
  double mTime; // in frames
  CRelAngle mRotation; // of the picture at the start
  uint mDone;          // of EDone
  CVector3f mModelRotation;
  rstl::vector< float, TAllocator > mVariables;
  // For each layer those that were handed out: they are used again when nobody has them anymore.
  rstl::array< rstl::growable_reserved_vector< rstl::ncrc_ptr< CDecalMaterialOverride >, 4, TAllocator >, 2 > mOverrides;
};
CHECK_SIZEOF(CDecal, 0x198);
