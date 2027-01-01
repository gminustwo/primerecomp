#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "types.h"

class CBeamInfoMP1 {
public:
  inline CBeamInfoMP1(int beamAttributes, const CObjectId& contactFxId, const CObjectId& pulseFxId,
                      const CObjectId& textureId, const CObjectId& glowTextureId, int length,
                      float radius, float expansionSpeed, float lifeTime, float pulseSpeed,
                      float shutdownTime, float contactFxScale, float pulseFxScale,
                      float travelSpeed, const CColor4f& innerColor, const CColor4f& outerColor)
  : mBeamAttributes(beamAttributes)
  , mContactFxId(contactFxId)
  , mPulseFxId(pulseFxId)
  , mTextureId(textureId)
  , mGlowTextureId(glowTextureId)
  , mLength(length)
  , mRadius(radius)
  , mExpansionSpeed(expansionSpeed)
  , mLifeTime(lifeTime)
  , mPulseSpeed(pulseSpeed)
  , mShutdownTime(shutdownTime)
  , mContactFxScale(contactFxScale)
  , mPulseFxScale(pulseFxScale)
  , mTravelSpeed(travelSpeed)
  , mInnerColor(innerColor)
  , mOuterColor(outerColor) {}

  inline int GetBeamAttributes() const { return mBeamAttributes; }
  inline const CObjectId& GetContactFXId() const { return mContactFxId; }
  inline const CObjectId& GetPulseFXId() const { return mPulseFxId; }
  inline const CObjectId& GetTextureId() const { return mTextureId; }
  inline const CObjectId& GetGlowTextureId() const { return mGlowTextureId; }
  inline int GetLength() const { return mLength; }
  inline float GetRadius() const { return mRadius; }
  inline float GetExpansionSpeed() const { return mExpansionSpeed; }
  inline float GetLifeTime() const { return mLifeTime; }
  inline float GetPulseSpeed() const { return mPulseSpeed; }
  inline float GetShutdownTime() const { return mShutdownTime; }
  inline float GetContactFxScale() const { return mContactFxScale; }
  inline float GetPulseFxScale() const { return mPulseFxScale; }
  inline float GetTravelSpeed() const { return mTravelSpeed; }
  inline const CColor4f& GetInnerColor() const { return mInnerColor; }
  inline const CColor4f& GetOuterColor() const { return mOuterColor; }

private:
  uint x0_;            // the GameCube game kept the number of properties here; not set any more
  int mBeamAttributes; // 1: motion blur, 2: pulse effect, 4: one shot, 8: Phazon damage
  CObjectId mContactFxId;
  CObjectId mPulseFxId;
  CObjectId mTextureId;
  CObjectId mGlowTextureId;
  int mLength;
  float mRadius;
  float mExpansionSpeed;
  float mLifeTime;
  float mPulseSpeed;
  float mShutdownTime;
  float mContactFxScale;
  float mPulseFxScale;
  float mTravelSpeed;
  CColor4f mInnerColor;
  CColor4f mOuterColor;
};
CHECK_SIZEOF(CBeamInfoMP1, 0x8c);
