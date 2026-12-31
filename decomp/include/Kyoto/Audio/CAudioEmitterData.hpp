#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

namespace NAudioManager {
enum EEmitterCategory : int;
}

// Where sounds come from, and what is between them and the listener. The names of the fields are guesses.
class CAudioEmitterData {
public:
  enum EObstructionType { kOT_Clear, kOT_Obstructed }; // the names are guesses
  static const int kMaxProbes = 9;

  // The opening through which the sound comes.
  struct SPortal {
    inline SPortal(const CVector3f& position, float distance) : mPosition(position), mDistance(distance) {}

    CVector3f mPosition;
    float mDistance;
  };

  inline CAudioEmitterData(uint id, const CObjectId& area, const CVector3f& position, float radius,
                           NAudioManager::EEmitterCategory category)
  : mId(id)
  , mRefCount(1)
  , mArea(area)
  , mPosition(position)
  , mOwnRadius(radius)
  , mRadius(radius)
  , mCategory(category)
  , mUsed(false)
  , mCheckObstruction(false)
  , mCheckArea(false)
  , mObstructionStarted(false)
  , mObstruction(0.f)
  , mAreaFactor(0.f)
  , mStep(0)
  , mTowardsListener(CTransform4f::skIdentity) {}

  void IncludeSphere(const CVector3f& position, float radius);
  void SetPortal(const CVector3f& position);
  void ClearPortal();
  void StartAreaObstruction(const CVector3f& listener);
  bool StepAreaObstruction(); // false when that was the last one
  CVector3f GetAreaObstructionProbe() const;
  void SetAreaObstructionStatus(EObstructionType type);
  float GetAreaObstruction() const;

  // The game inlines these; the names are guesses.
  inline int GetProbeCount() const { return mClear.size(); } // 0: straight to the position
  inline void SetProbeCount(int count);
  inline void ResetUse() {
    mRadius = mOwnRadius;
    mUsed = false;
    mCheckObstruction = false;
    mCheckArea = false;
  }
  inline void Use(bool checkObstruction, bool checkArea) {
    if (!mUsed) {
      mUsed = true;
      mCheckObstruction = checkObstruction;
      mCheckArea = checkArea;
    } else {
      mCheckObstruction = checkObstruction ? true : mCheckObstruction;
      mCheckArea = checkArea ? true : mCheckArea;
    }
  }

  uint mId;
  int mRefCount;
  CObjectId mArea;
  CVector3f mPosition;
  float mOwnRadius;
  float mRadius; // with the sounds that are around it now
  NAudioManager::EEmitterCategory mCategory;
  bool mUsed; // a sound that can be heard comes from it
  bool mCheckObstruction;
  bool mCheckArea;
  bool mObstructionStarted;
  float mObstruction;
  float mAreaFactor; // 0 when nothing keeps the sound from the listener's area
  rstl::reserved_vector< float, kMaxProbes > mClear; // for each probe its weight, or 0 when something is in its way
  rstl::reserved_vector< float, kMaxProbes > mWeights;
  int mStep;
  CTransform4f mTowardsListener;
  rstl::optional_object< SPortal > mPortal;
};
CHECK_SIZEOF(CAudioEmitterData, 0xd4);
CHECK_OFFSETOF(CAudioEmitterData, mCategory, 0x2c);
CHECK_OFFSETOF(CAudioEmitterData, mClear, 0x3c);
CHECK_OFFSETOF(CAudioEmitterData, mStep, 0x8c);
CHECK_OFFSETOF(CAudioEmitterData, mPortal, 0xc0);
