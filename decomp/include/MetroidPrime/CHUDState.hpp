#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CSimpleGeomSceneNodeCreateData;
class CStateManager;

namespace NGameInstanceState {
// The camera the head-up display is drawn with.
struct SHUDCameraState {
  inline SHUDCameraState()
  : mTransform(CTransform4f::skIdentity), x30_(CTransform4f::skIdentity), mVerticalFov(0.f) {}

  CTransform4f mTransform;
  CTransform4f x30_;
  float mVerticalFov;
};

// What the game keeps for the head-up display. Only what the components use; the names of the fields are guesses.
class CHUDState {
public:
  CHUDState();
  ~CHUDState();

  // False while another one waits.
  bool RequestPreUIScreenShotCapture(const CStateManager& mgr,
                                     const rstl::ncrc_ptr< CSimpleGeomSceneNodeCreateData >& data);
  void RequestScreenShotRelease(const CStateManager& mgr);
  bool ConsumePreUIScreenShotRequest(const CStateManager& mgr, rstl::ncrc_ptr< CSimpleGeomSceneNodeCreateData >& data);
  bool ConsumeScreenShotReleaseRequest(const CStateManager& mgr);
  void SetIsScreenShotReady(const CStateManager& mgr, bool ready);
  void SetIsScreenShotError(const CStateManager& mgr, bool error);
  void SetIsScreenShotWaiting(const CStateManager& mgr, bool waiting);

  inline void ChangeSuppressors(int by) { mSuppressors += by; }
  inline bool IsSuppressed() const { return mSuppressors > 0; }
  inline const SHUDCameraState& GetCamera() const { return mCamera; }
  inline void SetCameraTransform(const CTransform4f& xf) { mCamera.mTransform = xf; }
  inline void SetCameraVerticalFov(float degrees) { mCamera.mVerticalFov = degrees; }
  inline const CTransform4f& GetNormalizedToWorld() const { return mNormalizedToWorld; }
  inline const CTransform4f& GetFlippedNormalizedToWorld() const { return mFlippedNormalizedToWorld; }
  inline void SetNormalizedToWorld(const CTransform4f& xf, const CTransform4f& flipped) {
    mNormalizedToWorld = xf;
    mFlippedNormalizedToWorld = flipped;
  }
  inline bool IsScreenShotReady() const { return mScreenShotReady; }
  inline bool IsScreenShotError() const { return mScreenShotError; }
  inline bool IsScreenShotWaiting() const { return mScreenShotWaiting; }

private:
  CTransform4f mNormalizedToWorld;        // from the user interface camera's -1 to 1
  CTransform4f mFlippedNormalizedToWorld; // the same with y going down
  SHUDCameraState mCamera;
  rstl::ncrc_ptr< CSimpleGeomSceneNodeCreateData > mScreenShotRequest; // for a picture without the menus
  bool mScreenShotReleaseRequested;
  bool mScreenShotReady;
  bool mScreenShotError;
  bool mScreenShotWaiting;
  int mSuppressors; // the head-up display is hidden while there are any
};
CHECK_SIZEOF(CHUDState, 0xe0);

// Names of the fields are guesses.
class CPauseState {
public:
  inline CPauseState() : mPaused(false), mShouldDraw(false), mPauses(0) {}

  void SetShouldDraw(const CStateManager& mgr, bool draw);
  void ReleasePause();

  inline void RequestPause() { ++mPauses; }
  inline bool CanPause() const { return mPauses == 0; }
  inline bool GetIsPaused() const { return mPaused; }
  inline void SetIsPaused(bool paused) { mPaused = paused; }
  inline bool GetShouldDraw() const { return mShouldDraw; }

private:
  bool mPaused; // by the pause menu
  bool mShouldDraw;
  int mPauses; // the player can't pause the game while there are any
};
} // namespace NGameInstanceState
