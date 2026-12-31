#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/NGOCIter.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CColor4f;
class CEntityMP1;
class CIncludeExcludeCollisionFilterMP1;
class CStateManager;

// A camera's path through a row of waypoints.
class CCameraSplineMP1 {
public:
  typedef NGOCIter::TConnections TConnections;

  CCameraSplineMP1(bool closed);
  virtual ~CCameraSplineMP1();

  void Initialise(const CEntityMP1& entity, const TConnections& connections, CStateManager& mgr);
  void CalculateKnots(const CEntityMP1& entity, const TConnections& connections, CStateManager& mgr);
  float CalculateSplineLength();
  void ClearKnots(uint capacity);
  void AddKnot(CVector3f position, CVector3f direction);
  float GetKnotLength(int index) const;
  CVector3f GetKnotPosition(int index) const;
  void SetKnotPosition(int index, CVector3f position);
  // The points around one: the one before, itself and the next two.
  bool FindSplinePoints(int index, rstl::reserved_vector< CVector3f, 4 >& positions,
                        rstl::reserved_vector< CVector3f, 4 >& directions) const;
  float FindClosestSplineEnd(CVector3f position, bool inSight, const CIncludeExcludeCollisionFilterMP1& filter,
                             CStateManager& mgr);
  CVector3f GetInterpolatedSplinePointByTime(float time, float maxTime) const;
  float ValidateLength(float length) const;
  CTransform4f GetInterpolatedSplinePointByLength(float length) const;
  float FindClosestLengthOnSpline(float length, CVector3f position) const;
  void Draw(const CStateManager& mgr, int x, CColor4f color) const;

  inline int GetKnotCount() const { return mPositions.size(); }
  inline float GetLength() const { return mLength; }
  inline bool IsClosed() const { return mClosed; }
  inline void UpdateLength() { mLength = CalculateSplineLength(); } // guess

private:
  rstl::vector< CVector3f > mPositions;
  rstl::vector< TUniqueId > mWaypoints; // only while the path is built
  rstl::vector< float > mKnotLengths;   // from the start up to each knot
  rstl::vector< CVector3f > mDirections;
  float mLength;
  bool mClosed;
};
CHECK_SIZEOF(CCameraSplineMP1, 0x50);
