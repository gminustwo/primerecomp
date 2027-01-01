#pragma once

#include "Kyoto/CDataEnumBitField.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCinematicCameraSettings.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// The camera of a cinematic's shot.
class CCinematicCamera : public CGameCamera {
public:
  enum EPreviouslyViewed { kPV_No, kPV_Yes };               // names are guesses
  enum ESnapCinematicActorPosition { kSCAP_No, kSCAP_Yes }; // names are guesses

  COMPONENT_CASTS(CCinematicCamera);

  CCinematicCamera(SGOComponentInfo& info, const SCameraState& state, const SLdrCameraFlags& flags,
                   const SLdrCinematicCameraSettings& settings, TUniqueId hintId, const TBehaviors& behaviors,
                   const NCameraInterpolation::SInterpolationData& to,
                   const NCameraInterpolation::SInterpolationData& from, EPreviouslyViewed previouslyViewed);
  ~CCinematicCamera() override;
  void* TypesMatch(int type) const override;

  void SetCinematicData(TUniqueId cinematicId, TUniqueId shotId, const rstl::vector< TUniqueId >& actorIds,
                        ESnapCinematicActorPosition snap);
  TUniqueId GetCinematicId() const;
  TUniqueId GetCinematicShotId() const;
  const rstl::vector< TUniqueId >& GetCinematicActorIds() const;
  bool GetShouldSnapCinematicActorPosition() const;
  bool TryGetAnimName(rstl::string& name) const;
  // How long it is until the shot ends by itself; the longest time there is if nobody knows.
  bool TryGetRemainingTime(float& time) const;

  // The game inlines these; the names are guesses.
  inline const SLdrCinematicCameraSettings& GetSettings() const { return mSettings; }
  inline const CDataEnumBitField& GetFactions() const { return mFactions; }
  inline bool IsAudioListener() const { return mSettings.x72_; }
  inline bool HasListenerOffset() const { return mSettings.x73_; }
  inline bool IsAlwaysSkippable() const { return mSettings.x6d_; }
  inline bool IsSkippable() const { return mSettings.x6d_ || mSettings.x6c_; } // the second only once seen
  inline bool KeepsExplosions() const { return mSettings.x6f_; }               // they end when it starts otherwise
  inline bool IsPreviouslyViewed() const { return mPreviouslyViewed; }

private:
  // Ends the shot when its time is up or its hint is gone.
  class CCinematicCameraBehavior : public CCameraBehavior {
  public:
    CCinematicCameraBehavior(CCinematicCamera& camera);
    ~CCinematicCameraBehavior() override;
    void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
    void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                   SCameraState& state) override;
    void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;
    bool TryGetDurationRemaining(float& time) const;

  private:
    CCinematicCamera& mCamera;
    float mDurationRemaining;
  };
  static_assert(sizeof(CCinematicCameraBehavior) == 0x20, "wrong size of a behavior");

  SLdrCinematicCameraSettings mSettings;
  CDataEnumBitField mFactions;
  TUniqueId mCinematicId;
  TUniqueId mCinematicShotId;
  rstl::vector< TUniqueId > mCinematicActorIds;
  bool mShouldSnapCinematicActorPosition;
  bool mPreviouslyViewed;

  friend struct SCinematicCameraLayout;
};
CHECK_SIZEOF(CCinematicCamera, 0x880);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SCinematicCameraLayout {
  CHECK_OFFSETOF(CCinematicCamera, mSettings, 0x770);
  CHECK_OFFSETOF(CCinematicCamera, mFactions, 0x7e8);
  CHECK_OFFSETOF(CCinematicCamera, mCinematicId, 0x850);
  CHECK_OFFSETOF(CCinematicCamera, mPreviouslyViewed, 0x869);
};
#pragma clang diagnostic pop
