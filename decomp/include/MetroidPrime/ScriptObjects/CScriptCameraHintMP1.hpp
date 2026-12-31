#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/Cameras/CCameraOverrideInfoMP1.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

// The names are the GameCube game's.
class CScriptCameraHintMP1 : public CActorMP1 {
public:
  CScriptCameraHintMP1(const CEntityInfoMP1& info, const CTransform4f& xf, int priority,
                       CBallCameraMP1::EBallCameraBehaviour behavior, uint overrideFlags, float minDist,
                       float maxDist, float backwardsDist, const CVector3f& lookAtOffset,
                       const CVector3f& chaseLookAtOffset, const CVector3f& ballToCam, float fov,
                       float attitudeRange, float azimuthRange, float anglePerSecond, float clampVelRange,
                       float clampRotRange, float elevation, float interpolateTime, float clampVelTime,
                       float controlInterpDur, bool x258, bool x2bc);
  ~CScriptCameraHintMP1() override;
  void* TypesMatch(int type) const override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

  TUniqueId GetSenderId() const;
  void ClearSenders();
  void AddSender(TUniqueId id);
  void RemoveSender(TUniqueId id, CStateManager& mgr);
  void CheckLegacyConnections(CStateManager& mgr);

  inline int GetPriority() const { return mPriority; }
  inline const CCameraOverrideInfoMP1& GetInfo() const { return mOverrideInfo; }
  inline uint GetOverrideFlags() const { return mOverrideInfo.mOverrideFlags; }
  inline CBallCameraMP1::EBallCameraBehaviour GetBehaviorType() const { return mOverrideInfo.mBehavior; }
  inline TUniqueId GetDelegatedCameraId() const { return mDelegatedCameraId; }
  inline const CTransform4f& GetOriginalTransform() const { return mOriginalTransform; }
  inline int GetSenderCount() const { return mSenders.size(); }
  inline bool GetInactive() const { return mInactive; }
  inline bool ShouldSnapLookAt() const { return mSnapLookAt; }
  inline void SetInactive(bool inactive) { mInactive = inactive; }

private:
  int mPriority;
  CCameraOverrideInfoMP1 mOverrideInfo;
  rstl::reserved_vector< TUniqueId, 8 > mSenders;
  TUniqueId mDelegatedCameraId;
  bool mInactive;
  CTransform4f mOriginalTransform;
  bool mSnapLookAt; // guess

  friend struct SScriptCameraHintMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SScriptCameraHintMP1Layout {
  CHECK_OFFSETOF(CScriptCameraHintMP1, mPriority, 0x1e8);
  CHECK_OFFSETOF(CScriptCameraHintMP1, mOverrideInfo, 0x1f0);
  CHECK_OFFSETOF(CScriptCameraHintMP1, mSenders, 0x260);
  CHECK_OFFSETOF(CScriptCameraHintMP1, mDelegatedCameraId, 0x284);
  CHECK_OFFSETOF(CScriptCameraHintMP1, mOriginalTransform, 0x28c);
  CHECK_OFFSETOF(CScriptCameraHintMP1, mSnapLookAt, 0x2bc);
};
#pragma clang diagnostic pop
