#include "Kyoto/Graphics/SWaterialMaterialCreateData.hpp"

SWaterSceneNodeWaveParams::SWaterSceneNodeWaveParams()
: mDirection(CVector2f::skZeroVector), x8_(0.f), mHeight(0.f), mLength(0.f), mSpeed(0.f) {}

SWaterSceneNodeWaveParams::SWaterSceneNodeWaveParams(const CVector2f& direction, float x8, float height, float length,
                                                     float speed)
: mDirection(direction), x8_(x8), mHeight(height), mLength(length), mSpeed(speed) {}

SWaterMaterialNormalMap::SWaterMaterialNormalMap()
: mTexture(CObjectId::Invalid()), mVelocity(CVector2f::skZeroVector), x18_(0.f), mScale(1.f) {}

SWaterRainDropParams::SWaterRainDropParams()
: mTexelSize(CVector2f::skZeroVector)
, x8_(0.f)
, xc_(0.f)
, x10_(CVector2f::skZeroVector)
, x18_(0.f)
, x1c_(0.f)
, x20_(CVector2f::skZeroVector)
, x28_(CVector2f::skZeroVector) {}

SWaterialMaterialCreateData::SWaterialMaterialCreateData()
: mColor(1.f, 1.f, 1.f, 1.f)
, x60_(5.f)
, mRoughness(0.1f)
, mFogColor(1.f, 1.f, 1.f, 1.f)
, mFogDistance(1.f)
, x7c_(1.f)
, x80_(1.f)
, mProjectedLightmap(CObjectId::Invalid())
, mRainDropRippleNoise(CObjectId::Invalid())
, mFlowMap(CObjectId::Invalid())
, xe8_(1.f, 1.f)
, xf0_(0.2f)
, xf4_(3.f)
, mFlowStrength(1.f)
, mFlowForce(0.5f)
, mFlowStepsPerSecond(60.f)
, mFlowUpdateDistances(-1.f, -1.f, -1.f) {}
