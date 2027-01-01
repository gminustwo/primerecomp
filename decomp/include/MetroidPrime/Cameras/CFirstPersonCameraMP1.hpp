#pragma once

#include "Kyoto/Input/CIIRFilter.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// Looks through Samus's eyes. The names are the GameCube game's where it has the field.
class CFirstPersonCameraMP1 : public CGameCameraMP1 {
public:
  CFirstPersonCameraMP1(const CEntityInfoMP1& info, const CTransform4f& xf, TUniqueId watched,
                        float orbitCameraSpeed, float fov, float nearz, float farz, float aspect);
  ~CFirstPersonCameraMP1() override;

  void* TypesMatch(int type) const override;
  void ProcessInput(const CFinalInput& input, CStateManager& mgr) override;
  void PreThink(float dt, CStateManager& mgr) override;
  void Think(float dt, CStateManager& mgr) override;
  void Render(const CStateManager& mgr) const override;
  void Reset(const CTransform4f& xf, CStateManager& mgr) override;

  void UpdateElevation(CStateManager& mgr, float dt);
  void UpdateTerrainElevation(CStateManager& mgr, float dt);
  float CalculateTerrainPitchAngle(CStateManager& mgr) const;
  void UpdateTransform(CStateManager& mgr, float dt);
  void SetupCinematicOffset(const CVector3f& pos, CStateManager& mgr);
  void CancelCinematicOffset();
  const CTransform4f& GetGunFollowTransform() const;
  inline void DeferBallTransitionProcessing() { mDeferBallTransitionProcessing = true; }
  inline void SetLockCamera(bool lock) { mLockCamera = lock; }
  inline float GetPitch() const { return mPitch; }
  inline TUniqueId GetPitchId() const { return mPitchId; }
  inline void SetPitchId(TUniqueId id) { mPitchId = id; }

private:
  float mOrbitCameraSpeed;
  bool mLockCamera;
  CTransform4f mGunFollowXf;
  float mPitch;
  TUniqueId mPitchId;
  bool mDeferBallTransitionProcessing : 1;
  CVector3f mCinematicOffset; // guesses, like the next one
  float mCinematicOffsetTimer;
  rstl::single_ptr< CIIRFilter > mTerrainPitchFilter; // guess
  bool x2e8_;

  friend struct SFirstPersonCameraMP1Layout;
};
CHECK_SIZEOF(CFirstPersonCameraMP1, 0x300);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SFirstPersonCameraMP1Layout {
  CHECK_OFFSETOF(CFirstPersonCameraMP1, mGunFollowXf, 0x294);
  CHECK_OFFSETOF(CFirstPersonCameraMP1, mCinematicOffset, 0x2d0);
  CHECK_OFFSETOF(CFirstPersonCameraMP1, x2e8_, 0x2e8);
};
#pragma clang diagnostic pop
