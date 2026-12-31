#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"

// The camera while the view goes from one camera to another.
class CInterpolationCamera final : public CGameCamera {
public:
  // The names are guesses.
  enum EInterpolationResult : int {
    kIR_None, // it goes on
    kIR_Finished,
    kIR_Ended, // before its time
  };
  enum EInterpolationEndReason : int {
    kIER_None = -1,
    kIER_Finished,
    kIER_Collision,
    kIER_NoDestination,
    kIER_Distance,
    kIER_Angle,
  };

  CInterpolationCamera(SGOComponentInfo& info, const CGameCamera& from, const SCameraState& state,
                       const CGameCamera& to, const NCameraInterpolation::SInterpolationData& data);
  ~CInterpolationCamera() override;
  TUniqueId GetDestinationCameraId() const override;
  virtual bool AllowGameTimerToRun(const CStateManager& mgr) const;

  void EndInterpolation(EInterpolationEndReason reason);
  // Returns whether it is over.
  bool UpdateCompletionStatus(const CStateManager& mgr);
  EInterpolationResult GetInterpolationResult() const;
  bool ShouldEarlyOut(const CStateManager& mgr) const;

  // The game inlines these; the names are guesses.
  inline TUniqueId GetFromHintId() const { return mFromHintId; }
  inline TUniqueId GetFromCameraId() const { return mFromCameraId; }
  inline TUniqueId GetDestinationHintId() const { return mDestinationHintId; }
  inline bool HasTeleportFilter() const { return (mInterpolationFlags & NCameraInterpolation::kIF_TeleportFilter) != 0; }

private:
  EInterpolationEndReason CheckEarlyOutConditions(const CStateManager& mgr, const CGameCamera& to,
                                                  const CTransform4f& xf,
                                                  const CTransform4f& previous) const;
  inline const CGameCamera* GetDestinationCamera(const CStateManager& mgr) const;

  TUniqueId mFromHintId;
  TUniqueId mFromCameraId;
  TUniqueId mDestinationCameraId;
  TUniqueId mDestinationHintId;
  uint mInterpolationFlags;
  float mEndDistanceSquared;
  CRelAngle mEndAngle;
  EInterpolationResult mResult;

  friend struct SInterpolationCameraLayout;
};
CHECK_SIZEOF(CInterpolationCamera, 0x7c0);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SInterpolationCameraLayout {
  CHECK_OFFSETOF(CInterpolationCamera, mFromHintId, 0x770);
  CHECK_OFFSETOF(CInterpolationCamera, mResult, 0x78c);
};
#pragma clang diagnostic pop
