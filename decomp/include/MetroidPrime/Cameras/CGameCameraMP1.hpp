#pragma once

#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "types.h"

class CFinalInput;

// What all cameras share: the lens, and who they look at. The names are the GameCube game's.
class CGameCameraMP1 : public CActorMP1 {
public:
  CGameCameraMP1(const CEntityInfoMP1& info, const CTransform4f& xf, float fovy, float nearz,
                 float farz, float aspect, TUniqueId watched, bool disableInput, int controller,
                 bool x);
  ~CGameCameraMP1() override;
  void* TypesMatch(int type) const override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void SetActive(bool active) override;
  virtual void ProcessInput(const CFinalInput& input, CStateManager& mgr) = 0;
  virtual void Reset(const CTransform4f& xf, CStateManager& mgr) = 0;

  const CMatrix4f& GetPerspectiveMatrix() const;
  CTransform4f ValidateCameraTransform(const CTransform4f& xf, const CTransform4f& old);
  void ResetFOV();
  void InterpolateFOV(float from, float to, float time, float delay);
  void UpdateFOV(float dt);

  // The cosine from which two directions count as the same.
  static const float skParallelCosine;

  inline TUniqueId GetWatchedObject() const { return mWatchedId; }
  inline float GetFov() const { return mFov; }
  inline float GetNearClipDistance() const { return mNear; }
  inline float GetFarClipDistance() const { return mFar; }
  inline float GetAspectRatio() const { return mAspect; }
  inline bool GetDisableInput() const { return mDisableInput; }
  inline int GetControllerNumber() const { return mControllerIdx; }
  inline bool HasMorphballShadow() const { return mMorphballShadow; }
  inline void SetFov(float fov) {
    mFov = fov;
    mPerspectiveDirty = true;
  }
  inline void SetNearClipDistance(float distance) {
    mNear = distance;
    mPerspectiveDirty = true;
  }
  inline void SetFarClipDistance(float distance) {
    mFar = distance;
    mPerspectiveDirty = true;
  }

private:
  TUniqueId mWatchedId;
  mutable CMatrix4f mPerspective;
  CTransform4f mOriginalTransform;
  float mFov;
  float mNear;
  float mFar;
  float mAspect;
  int mControllerIdx; // guess
  mutable bool mPerspectiveDirty : 1;
  bool mDisableInput : 1;
  float x274_;
  float x278_;
  float x27c_;
  float x280_;
  float x284_;
  bool mMorphballShadow; // guess

  friend struct SGameCameraMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SGameCameraMP1Layout {
  CHECK_OFFSETOF(CGameCameraMP1, mWatchedId, 0x1e8);
  CHECK_OFFSETOF(CGameCameraMP1, mOriginalTransform, 0x22c);
  CHECK_OFFSETOF(CGameCameraMP1, mNear, 0x260);
  CHECK_OFFSETOF(CGameCameraMP1, mMorphballShadow, 0x288);
};
#pragma clang diagnostic pop
