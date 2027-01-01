#pragma once

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "types.h"

struct SGrenadeVelocityInfoMP1 {
  float mMass;
  float mSpeed;

  SGrenadeVelocityInfoMP1() : mMass(0.f), mSpeed(0.f) {}
  SGrenadeVelocityInfoMP1(float mass, float speed) : mMass(mass), mSpeed(speed) {}
};

class CBouncyGrenadeDataMP1 {
public:
  CBouncyGrenadeDataMP1()
  : mElementGenDescId1(gkInvalidAssetId)
  , mElementGenDescId2(gkInvalidAssetId)
  , mElementGenDescId3(gkInvalidAssetId)
  , mElementGenDescId4(gkInvalidAssetId)
  , mNumBounces(0)
  , mBounceSfxId(gkInvalidAssetId)
  , mExplodeSfxId(gkInvalidAssetId)
  , mOmegaPirate(false) {}
  CBouncyGrenadeDataMP1(const SGrenadeVelocityInfoMP1& velocity, const CDamageInfoMP1& damage,
                        const CObjectId& element1, const CObjectId& element2,
                        const CObjectId& element3, const CObjectId& element4, uint numBounces,
                        const CObjectId& bounceSfx, const CObjectId& explodeSfx, bool omegaPirate)
  : mVelocityInfo(velocity)
  , mDamageInfo(damage)
  , mElementGenDescId1(element1)
  , mElementGenDescId2(element2)
  , mElementGenDescId3(element3)
  , mElementGenDescId4(element4)
  , mNumBounces(numBounces)
  , mBounceSfxId(bounceSfx)
  , mExplodeSfxId(explodeSfx)
  , mOmegaPirate(omegaPirate) {}

  const SGrenadeVelocityInfoMP1& GetVelocityInfo() const { return mVelocityInfo; }
  const CDamageInfoMP1& GetDamageInfo() const { return mDamageInfo; }
  const CObjectId& GetElementGenDescId1() const { return mElementGenDescId1; }
  const CObjectId& GetElementGenDescId2() const { return mElementGenDescId2; }
  const CObjectId& GetElementGenDescId3() const { return mElementGenDescId3; }
  const CObjectId& GetElementGenDescId4() const { return mElementGenDescId4; }
  uint GetNumBounces() const { return mNumBounces; }
  const CObjectId& GetBounceSfxId() const { return mBounceSfxId; }
  const CObjectId& GetExplodeSfxId() const { return mExplodeSfxId; }
  bool IsOmegaPirate() const { return mOmegaPirate; }

private:
  SGrenadeVelocityInfoMP1 mVelocityInfo;
  CDamageInfoMP1 mDamageInfo;
  CObjectId mElementGenDescId1;
  CObjectId mElementGenDescId2;
  CObjectId mElementGenDescId3;
  CObjectId mElementGenDescId4;
  uint mNumBounces;
  CObjectId mBounceSfxId;
  CObjectId mExplodeSfxId;
  bool mOmegaPirate;
};
CHECK_SIZEOF(CBouncyGrenadeDataMP1, 0xa0);

class CEPGrenadeLaunchParmsMP1 {
public:
  CEPGrenadeLaunchParmsMP1() : mVelocityMin(0.f), mVelocityMax(0.f), mAngleMin(0.f), mAngleMax(0.f) {}
  CEPGrenadeLaunchParmsMP1(float velocityMin, float velocityMax, float angleMin, float angleMax)
  : mVelocityMin(velocityMin)
  , mVelocityMax(velocityMax)
  , mAngleMin(angleMin)
  , mAngleMax(angleMax) {}

  float GetVelocityMin() const { return mVelocityMin; }
  float GetVelocityMax() const { return mVelocityMax; }
  float GetAngleMin() const { return mAngleMin; }
  float GetAngleMax() const { return mAngleMax; }

private:
  float mVelocityMin;
  float mVelocityMax;
  float mAngleMin; // in radians
  float mAngleMax;
};

class CEPGrenadeLauncherDataMP1 {
public:
  CEPGrenadeLauncherDataMP1()
  : mGrenadeModelId(gkInvalidAssetId), mShootParticleGenDescId(gkInvalidAssetId), mShootSfxId(gkInvalidAssetId) {}
  CEPGrenadeLauncherDataMP1(const CBouncyGrenadeDataMP1& data, const CObjectId& grenadeModel,
                            const CObjectId& shootParticle, const CObjectId& shootSfx,
                            const CEPGrenadeLaunchParmsMP1& launchParms)
  : mGrenadeData(data)
  , mGrenadeModelId(grenadeModel)
  , mShootParticleGenDescId(shootParticle)
  , mShootSfxId(shootSfx)
  , mLaunchParms(launchParms) {}

  const CBouncyGrenadeDataMP1& GetGrenadeData() const { return mGrenadeData; }
  const CObjectId& GetGrenadeModelId() const { return mGrenadeModelId; }
  const CObjectId& GetShootParticleGenDescId() const { return mShootParticleGenDescId; }
  const CObjectId& GetShootSfxId() const { return mShootSfxId; }
  const CEPGrenadeLaunchParmsMP1& GetLaunchParms() const { return mLaunchParms; }

private:
  CBouncyGrenadeDataMP1 mGrenadeData;
  CObjectId mGrenadeModelId;
  CObjectId mShootParticleGenDescId;
  CObjectId mShootSfxId;
  CEPGrenadeLaunchParmsMP1 mLaunchParms;
};
CHECK_SIZEOF(CEPGrenadeLauncherDataMP1, 0xe0);
