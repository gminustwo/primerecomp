#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Animation/CCharSolver.hpp"
#include "Kyoto/Animation/CResolvableHashedNodeId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

// Aims a space pirate's gun at a place with the two parameters of a grid of animations. The names of the fields are
// guesses.
class CSpacePirateGridAim : public CCharSolver {
public:
  enum EFadeMode { kFM_Off, kFM_In, kFM_Out };

  CSpacePirateGridAim();
  ~CSpacePirateGridAim() override;
  static rstl::intrusive_ptr< CCharSolver > Create(const CChar* chr);
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }
  bool Init(const CChar* chr);
  bool Process(CChar& chr) override;
  bool Start() override;
  bool Stop(bool now) override;

  void SetAimWorldPosition(const CVector3f& position);
  void SetUpdateTime(float seconds);
  bool Update(CChar& chr, float dt); // in frames

  // The game inlines these; the names are guesses.
  inline void SetAimAtCamera(bool atCamera) { mAimAtCamera = atCamera; }
  inline float GetUpdateTime() const { return mUpdateTime; }

  static const CStringHashedCase skStaticName;

private:
  // A node of the skeleton, with its places in the character's.
  struct SNode {
    explicit SNode(uint hash) : mHash(hash), x4_(0x7fffffff), mRelNode(0x7fffffff), mAbsNode(0x7fffffff) {}
    inline bool Solve(const CChar& chr);

    uint mHash;
    int x4_;
    int mRelNode;
    int mAbsNode;
  };

  EFadeMode DetermineFadeMode();
  bool UpdateFadeMode(float dt);
  bool ProcessLooking(CChar& chr, float dt);
  float LimitGridMotion(float from, float to, float dt);
  inline void SetFadeMode(EFadeMode mode, float left);

  bool mAimAtCamera;
  float mUpdateTime; // in frames
  CVector3f mAimWorld;
  CVector3f mAimLocal;
  SNode mGun;
  SNode mElbow;
  SNode mStabilizer;
  CResolvableHashedNodeId mAimX;
  CResolvableHashedNodeId mAimY;
  float mGridX;
  float mGridY;
  float mFadeTime;
  float mFadeLeft;
  float xa8_;
  CVector3f mPrevDirection;
  CVector3f mTarget;
  CVector3f mDirection; // the target with the fade
  bool mStarting;
  bool mStopping;
  bool mLost; // the target is out of reach
  bool xd3_;
  EFadeMode mFadeMode;
  float mMaxAngle;
  float mMaxAngleLost;
  float mLimitAngle;
  float mSpeed; // degrees a frame
  float mMinDistance;
  float mMinDistanceLost;
};
CHECK_SIZEOF(CSpacePirateGridAim, 0xf0);
