#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_circular_buffer.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CEntityGOC;
class CPathFindSearch;
class CStateManager;

// Follows a target, as much of it as somebody wants to know. The names of the values and fields are guesses.
class CTargetTracking {
public:
  enum ETargetTracking {
    kTT_Position,
    kTT_PositionOnNavMesh,
    kTT_Area,
    kTT_AveragePosition,
    kTT_Velocity,
    kTT_AverageVelocity,
    kTT_Max,
  };
  typedef rstl::enum_bit_field< ETargetTracking, uchar, kTT_Max > TTracking;

  static const TTracking skTrackAllTargetData;
  static const TTracking skTrackPostionAndAveragePosition;
  static const TTracking skTrackVelocityAndAverageVelocity;

  CTargetTracking(TTracking tracking);

  void Update(const CStateManager& mgr, TUniqueId target, const CPathFindSearch& search);
  void Reset();

  const CTransform4f& GetTargetTransform() const;
  CVector3f GetTargetPosition() const;
  CVector3f GetTargetPositionOnNavmesh() const; // or off it when there is none
  const CVector3f& GetTargetVelocity() const;
  CVector3f CalculateAverageTargetVelocity() const;
  CVector3f CalculateAverageTargetPosition() const;

  // The game inlines these; the names are guesses.
  inline TUniqueId GetTargetId() const { return mTargetId; }
  inline int GetTargetArea() const { return mTargetArea; }
  inline bool IsTargetInSearchArea() const { return mIsTargetInSearchArea; }
  inline void Track(ETargetTracking what) { mTracking.Set(what, true); }

private:
  typedef rstl::reserved_circular_buffer< CVector3f, 30 > THistory;

  void UpdateTargetValues(const CStateManager& mgr, const CPathFindSearch& search);

  // The game inlines it; the name is a guess.
  inline void Clear() {
    mTransform.clear();
    mVelocity.clear();
    if (mVelocities.get() != nullptr) {
      mVelocities->clear();
    }
    if (mPositions.get() != nullptr) {
      mPositions->clear();
    }
  }

  TUniqueId mTargetId;
  int mTargetArea;
  rstl::optional_object< CTransform4f > mTransform;
  rstl::optional_object< CVector3f > mNavMeshPosition;
  rstl::optional_object< CVector3f > mVelocity;
  bool mIsTargetInSearchArea;
  rstl::single_ptr< THistory > mVelocities; // the newest first
  rstl::single_ptr< THistory > mPositions;
  TTracking mTracking;
};
CHECK_SIZEOF(CTargetTracking, 0x78);
