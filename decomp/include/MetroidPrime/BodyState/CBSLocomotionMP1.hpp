#pragma once

#include "Kyoto/Animation/CharacterCommon.hpp"
#include "MetroidPrime/BodyState/CBodyStateMP1.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CActorMP1;
class CAnimDataMP1;
class CPASAnimParmData;
class CPASSearchResult;

// Standing, turning and walking.
class CBSLocomotionMP1 : public CBodyStateMP1 {
public:
  CBSLocomotionMP1();

  bool IsMoving() const override = 0;
  bool CanShoot() const override { return true; }
  void Start(CBodyControllerMP1& bc, CStateManager& mgr) override;
  pas::EAnimationState UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
  void Shutdown(CBodyControllerMP1& bc) override;

  virtual bool IsPitchable() const { return false; }
  virtual float GetLocomotionSpeed(pas::ELocomotionType type, pas::ELocomotionAnim anim) const = 0;
  virtual float ApplyLocomotionPhysics(float dt, CBodyControllerMP1& bc, CStateManager& mgr);
  virtual float UpdateLocomotionAnimation(float dt, float velMag, CBodyControllerMP1& bc,
                                          bool init) = 0;
  virtual pas::EAnimationState GetBodyStateTransition(float dt, CBodyControllerMP1& bc);

  static void FindBestAnimation(const CActorMP1& actor, const CAnimDataMP1& animData,
                                const CPASAnimParmData& parms, CPASSearchResult& result);

protected:
  float GetStartVelocityMagnitude(CBodyControllerMP1& bc, CStateManager& mgr) const;
  void ReStartBodyState(CBodyControllerMP1& bc, CStateManager& mgr, bool maintainVel);
  float ComputeWeightPercentage(const rstl::pair< int, float >& a, const rstl::pair< int, float >& b,
                                float f) const;

  pas::ELocomotionType mLocomotionType;
};
CHECK_SIZEOF(CBSLocomotionMP1, 0x10);

// By the animations for eight ways to move, in fourteen moods, each with its speed.
class CBSBiPedLocomotionMP1 : public CBSLocomotionMP1 {
public:
  explicit CBSBiPedLocomotionMP1(CActorMP1& actor);

  bool IsMoving() const override { return mAnim != pas::kLA_Idle; }
  pas::ELocomotionAnim LookupLocomotionAnim() const override { return mAnim; }
  void Start(CBodyControllerMP1& bc, CStateManager& mgr) override;
  pas::EAnimationState UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
  float GetLocomotionSpeed(pas::ELocomotionType type, pas::ELocomotionAnim anim) const override;
  float UpdateLocomotionAnimation(float dt, float velMag, CBodyControllerMP1& bc,
                                  bool init) override;
  virtual bool IsStrafing(CBodyControllerMP1& bc) const;

  static const float skMinMoveVelocity;
  static const float skMinWalkPercent;
  static const float skMaxWalkPercent;
  static const float skMinStateTime;

protected:
  typedef rstl::pair< int, float > TAnim; // the animation's id and its speed

  float UpdateRun(float vel, CBodyControllerMP1& bc, pas::ELocomotionAnim anim);
  float UpdateWalk(float vel, CBodyControllerMP1& bc, pas::ELocomotionAnim anim);
  float UpdateStrafe(float vel, CBodyControllerMP1& bc, pas::ELocomotionAnim anim);
  const TAnim& GetLocoAnimation(pas::ELocomotionType type, pas::ELocomotionAnim anim) const;

  rstl::reserved_vector< rstl::reserved_vector< TAnim, 8 >, 14 > mAnims;
  pas::ELocomotionAnim mAnim;
  float mPrimeTime;
};
CHECK_SIZEOF(CBSBiPedLocomotionMP1, 0x3d0);

class CBSWallWalkerLocomotionMP1 : public CBSBiPedLocomotionMP1 {
public:
  explicit CBSWallWalkerLocomotionMP1(CActorMP1& actor);
  float ApplyLocomotionPhysics(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
};
CHECK_SIZEOF(CBSWallWalkerLocomotionMP1, 0x3d0);

class CBSAiMovedFlyerLocomotionMP1 : public CBSBiPedLocomotionMP1 {
public:
  explicit CBSAiMovedFlyerLocomotionMP1(CActorMP1& actor);
  float ApplyLocomotionPhysics(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
  float UpdateLocomotionAnimation(float dt, float velMag, CBodyControllerMP1& bc,
                                  bool init) override;
};
CHECK_SIZEOF(CBSAiMovedFlyerLocomotionMP1, 0x3d0);

class CBSFlyerLocomotionMP1 : public CBSBiPedLocomotionMP1 {
public:
  CBSFlyerLocomotionMP1(CActorMP1& actor, bool pitchable);

  bool IsPitchable() const override { return mPitchable; }
  float ApplyLocomotionPhysics(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
  virtual bool IsBackPedal(CBodyControllerMP1& bc) const { return false; }

  static const float skMinEffectivePitch;

private:
  bool mPitchable;
};
CHECK_SIZEOF(CBSFlyerLocomotionMP1, 0x3d8);

// One animation for each mood, which doesn't change with the speed.
class CBSRestrictedLocomotionMP1 : public CBSLocomotionMP1 {
public:
  explicit CBSRestrictedLocomotionMP1(CActorMP1& actor);

  bool IsMoving() const override { return false; }
  float GetLocomotionSpeed(pas::ELocomotionType type, pas::ELocomotionAnim anim) const override {
    return 0.f;
  }
  float UpdateLocomotionAnimation(float dt, float velMag, CBodyControllerMP1& bc,
                                  bool init) override;

private:
  rstl::reserved_vector< int, 14 > mAnims;
  pas::ELocomotionAnim mAnim;
};
CHECK_SIZEOF(CBSRestrictedLocomotionMP1, 0x50);

class CBSFloaterLocomotionMP1 : public CBSRestrictedLocomotionMP1 {
public:
  explicit CBSFloaterLocomotionMP1(CActorMP1& actor);
  float ApplyLocomotionPhysics(float dt, CBodyControllerMP1& bc, CStateManager& mgr) override;
};
CHECK_SIZEOF(CBSFloaterLocomotionMP1, 0x50);
