#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Animation/CCharSolver.hpp"
#include "Kyoto/Animation/NRagdoll.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Turns a space pirate's neck and head toward a place. The names of the fields are guesses.
class CSpacePirateHeadAim : public CCharSolver {
public:
  enum EFadeMode { kFM_Off, kFM_In, kFM_Out };

  CSpacePirateHeadAim();
  ~CSpacePirateHeadAim() override;
  static rstl::intrusive_ptr< CCharSolver > Create(const CChar* chr);
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }
  bool Init(const CChar* chr);
  bool Process(CChar& chr) override;
  bool Start() override;
  bool Stop(bool now) override;
  void Enable(bool enable) override;

  bool Update(CChar& chr, float dt); // in frames
  void SetAimLocationLocal(const CVector3f& location);
  void SetAimLocationWorld(const CChar& chr, const CVector3f& location);

  static const CStringHashedCase skStaticName;

private:
  // A joint that turns.
  struct SAimNode {
    SAimNode();
    bool Init(int bone, const CVector3f& axis, const CQuaternion& offset);
    bool InitLimits(float maxAngle, float maxAngleLost, float limitAngle, float speed, float p5);
    bool InitPrevTarget(const CSpacePirateHeadAim& aim);
    bool Process(CSpacePirateHeadAim& aim, CChar& chr, float dt);

    int mBone;
    CVector3f mAxis; // where it looks, seen from the offset
    CQuaternion mOffset;
    CVector3f mPrevTarget;
    float mMaxAngle;
    float mMaxAngleLost;
    float mLimitAngle;
    float mSpeed; // degrees a frame
    float x3c_;
  };
  CHECK_SIZEOF(SAimNode, 0x40);

  EFadeMode DetermineFadeMode();
  void UpdateFadeMode();
  bool ProcessLooking(CChar& chr, float dt);
  bool ProcessBlends(CChar& chr);
  bool ProcessDeps(CChar& chr);
  inline void SetFadeMode(EFadeMode mode);
  inline void StorePrevious();

  bool mAimAtCamera;
  CVector3f mAimLocation; // seen from the character
  NRagdoll::SSkelInfo mSkeleton;
  rstl::vector< NRagdoll::SBoneNode > mBones;
  SAimNode mNeck;
  SAimNode mHead;
  float mFadeTime;
  float mFadeLeft;
  float xf0_;
  bool mStarting;
  bool mStopping;
  bool mLost; // the target is out of reach
  bool mFirst; // nothing is known of the frame before
  EFadeMode mFadeMode;
  CQuaternion mPrevRotations[3];
};
CHECK_SIZEOF(CSpacePirateHeadAim, 0x130);
