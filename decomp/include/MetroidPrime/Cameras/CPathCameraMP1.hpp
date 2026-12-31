#pragma once

#include "MetroidPrime/Cameras/CCameraSplineMP1.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "types.h"

// Follows the player along a path. The names are the GameCube game's where it has the field.
class CPathCameraMP1 : public CGameCameraMP1 {
public:
  enum EInitialSplinePosition { kISP_BallCamBasis, kISP_Negative, kISP_Positive, kISP_ClampBasis };

  CPathCameraMP1(const CEntityInfoMP1& info, const CTransform4f& xf, uint flags, float lengthExtent,
                 float filterMag, float filterProportion, EInitialSplinePosition initPos, float minEaseDist,
                 float maxEaseDist, float nearz, float farz, bool easeAtEnds, float startLength, float endLength);
  ~CPathCameraMP1() override;
  void* TypesMatch(int type) const override;
  void ProcessInput(const CFinalInput& input, CStateManager& mgr) override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void Render(const CStateManager& mgr) const override;
  void Reset(const CTransform4f& xf, CStateManager& mgr) override;

  CTransform4f MoveAlongSpline(float dt, CStateManager& mgr);
  void AvoidDoorCollisions(CStateManager& mgr);

private:
  CCameraSplineMP1 mSpline;
  float mPos;
  float mTime;
  float mLengthExtent;
  float mFilterMag;
  float mFilterProportions;
  EInitialSplinePosition mInitialPosition;
  uint mFlags;
  float mMinEaseDist;
  float mMaxEaseDist;
  bool mEaseAtEnds;   // guess, as the next two
  float mStartLength;
  float mEndLength;

  friend struct SPathCameraMP1Layout;
};
CHECK_SIZEOF(CPathCameraMP1, 0x340);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SPathCameraMP1Layout {
  CHECK_OFFSETOF(CPathCameraMP1, mSpline, 0x290);
  CHECK_OFFSETOF(CPathCameraMP1, mFlags, 0x2f8);
  CHECK_OFFSETOF(CPathCameraMP1, mEndLength, 0x30c);
};
#pragma clang diagnostic pop
