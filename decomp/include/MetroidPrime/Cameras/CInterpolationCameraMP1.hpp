#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "types.h"

// Flies from where the view was to another camera. The names are the GameCube game's.
class CInterpolationCameraMP1 : public CGameCameraMP1 {
public:
  CInterpolationCameraMP1(const CEntityInfoMP1& info, const CTransform4f& xf, float nearz, float farz);
  ~CInterpolationCameraMP1() override;

  void ProcessInput(const CFinalInput& input, CStateManager& mgr) override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void Render(const CStateManager& mgr) const override;
  void Reset(const CTransform4f& xf, CStateManager& mgr) override;

  bool InterpolateTransform(const CStateManager& mgr, CTransform4f& xf, const CVector3f& targetOrigin,
                            const CVector3f& lookPos, float positionSpeed, float rotationSpeed, float dt,
                            float maxTime, float curTime);
  bool CollideCamera(const CStateManager& mgr, const CVector3f& from, const CVector3f& to);
  bool InterpolateTransformByTime(const CStateManager& mgr, CTransform4f& xf, const CVector3f& targetOrigin,
                                  CVector3f lookPos, float maxTime, float curTime);
  void SetupInterpolation(const CTransform4f& xf, CVector3f lookPos, TUniqueId targetId, bool sinusoidal,
                          float maxTime, float positionSpeed, float rotationSpeed, CStateManager& mgr);
  void EndInterpolation(CStateManager& mgr);

private:
  TUniqueId mTargetId;
  float mTime;
  float mMaxTime;
  CTransform4f mStartTransform;
  CVector3f mLookPos;
  float mPositionSpeed;
  float mRotationSpeed;
  bool mSinusoidal : 1;
  float mCloseInAngle;

  friend struct SInterpolationCameraMP1Layout;
};
CHECK_SIZEOF(CInterpolationCameraMP1, 0x300);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SInterpolationCameraMP1Layout {
  CHECK_OFFSETOF(CInterpolationCameraMP1, mTargetId, 0x28c);
  CHECK_OFFSETOF(CInterpolationCameraMP1, mLookPos, 0x2c8);
  CHECK_OFFSETOF(CInterpolationCameraMP1, mCloseInAngle, 0x2e0);
};
#pragma clang diagnostic pop
