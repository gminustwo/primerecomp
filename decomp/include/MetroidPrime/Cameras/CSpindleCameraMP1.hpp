#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

// How one of the spindle camera's values follows another. The names are the GameCube game's.
class CSpindleCameraInterpolantMP1 {
public:
  // What the value follows; the camera works them out in this order.
  enum EInterpolateType {
    kIT_Constant,
    kIT_HintToBallDist,
    kIT_HintToBallVOff,
    kIT_HintBallAngle,
    kIT_HintBallRightAngle,
    kIT_HintBallLeftAngle,
    kIT_HintDeltaDist,
    kIT_HintDeltaVOff
  };
  // Bits: the value turns around at the end of its range.
  enum EInterpolateFlags { kIF_None = 0, kIF_ReflectHigh = 1, kIF_ReflectLow = 2 };

  CSpindleCameraInterpolantMP1(EInterpolateType type, EInterpolateFlags flags, float lowOut, float highOut,
                               float lowIn, float highIn);
  void ConvertToRadians();
  float InterpolateValue(float value) const;

  inline EInterpolateType GetType() const { return mType; }

private:
  EInterpolateFlags mFlags;
  EInterpolateType mType;
  float mLowOut;
  float mHighOut;
  float mLowIn;
  float mHighIn;
};
CHECK_SIZEOF(CSpindleCameraInterpolantMP1, 0x18);

// Circles its camera hint. The names are the GameCube game's.
class CSpindleCameraMP1 : public CGameCameraMP1 {
public:
  CSpindleCameraMP1(const CEntityInfoMP1& info, const CTransform4f& xf, uint flags, float hintToCamDistMin,
                    float hintToCamDistMax, float hintToCamVOffMin, float hintToCamVOffMax, float nearz, float farz,
                    CSpindleCameraInterpolantMP1 targetHintToCamDeltaAngleVel,
                    CSpindleCameraInterpolantMP1 deltaAngleScaleWithCamDist,
                    CSpindleCameraInterpolantMP1 hintToCamDist, CSpindleCameraInterpolantMP1 distOffsetFromBallDist,
                    CSpindleCameraInterpolantMP1 hintBallToCamAzimuth, CSpindleCameraInterpolantMP1 unused,
                    CSpindleCameraInterpolantMP1 maxHintBallToCamAzimuth,
                    CSpindleCameraInterpolantMP1 camLookRelAzimuth, CSpindleCameraInterpolantMP1 lookPosYOffset,
                    CSpindleCameraInterpolantMP1 camPosYOffset,
                    CSpindleCameraInterpolantMP1 clampedAzimuthFromHintDir,
                    CSpindleCameraInterpolantMP1 dampingAzimuthSpeed,
                    CSpindleCameraInterpolantMP1 targetHintToCamDeltaAngleVelRange,
                    CSpindleCameraInterpolantMP1 deleteHintBallDist,
                    CSpindleCameraInterpolantMP1 recoverClampedAzimuthFromHintDir);
  ~CSpindleCameraMP1() override;
  void* TypesMatch(int type) const override;
  void ProcessInput(const CFinalInput& input, CStateManager& mgr) override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void Render(const CStateManager& mgr) const override;
  void Reset(const CTransform4f& xf, CStateManager& mgr) override;

private:
  float GetInterpolant(const CSpindleCameraInterpolantMP1& seg) const;
  float GetAngularConstraint(const CStateManager& mgr) const;

  inline float Interpolate(const CSpindleCameraInterpolantMP1& seg) const {
    return seg.InterpolateValue(GetInterpolant(seg));
  }

  uint mFlags;
  rstl::reserved_vector< float, 8 > mInVars;
  float mHintToCamDistMin;
  float mHintToCamDistMax;
  float mHintToCamVOffMin;
  float mHintToCamVOffMax;
  CSpindleCameraInterpolantMP1 mTargetHintToCamDeltaAngleVel;
  CSpindleCameraInterpolantMP1 mDeltaAngleScaleWithCamDist;
  CSpindleCameraInterpolantMP1 mHintToCamDist;
  CSpindleCameraInterpolantMP1 mDistOffsetFromBallDist;
  CSpindleCameraInterpolantMP1 mHintBallToCamAzimuth;
  CSpindleCameraInterpolantMP1 mUnused;
  CSpindleCameraInterpolantMP1 mMaxHintBallToCamAzimuth;
  CSpindleCameraInterpolantMP1 mCamLookRelAzimuth;
  CSpindleCameraInterpolantMP1 mLookPosYOffset;
  CSpindleCameraInterpolantMP1 mCamPosYOffset;
  CSpindleCameraInterpolantMP1 mClampedAzimuthFromHintDir;
  CSpindleCameraInterpolantMP1 mDampingAzimuthSpeed;
  CSpindleCameraInterpolantMP1 mTargetHintToCamDeltaAngleVelRange;
  CSpindleCameraInterpolantMP1 mDeleteHintBallDist;
  CSpindleCameraInterpolantMP1 mRecoverClampedAzimuthFromHintDir;
  float mMaxAzimuthInterpTimer;
  bool mOutsideClampedAzimuth : 1;
  CVector3f mLookDir;
  bool mInResetThink : 1;
  bool mNarrowNearPoints : 1; // guess: set for one hint of the game only

  friend struct SSpindleCameraMP1Layout;
};
CHECK_SIZEOF(CSpindleCameraMP1, 0x480);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SSpindleCameraMP1Layout {
  CHECK_OFFSETOF(CSpindleCameraMP1, mFlags, 0x28c);
  CHECK_OFFSETOF(CSpindleCameraMP1, mHintToCamDistMin, 0x2b4);
  CHECK_OFFSETOF(CSpindleCameraMP1, mTargetHintToCamDeltaAngleVel, 0x2c4);
  CHECK_OFFSETOF(CSpindleCameraMP1, mMaxAzimuthInterpTimer, 0x42c);
  CHECK_OFFSETOF(CSpindleCameraMP1, mLookDir, 0x434);
};
#pragma clang diagnostic pop
