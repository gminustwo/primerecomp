#pragma once

#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/IElement.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CMVEConstant : public IElement_Sub3 {
public:
  inline CMVEConstant(const CElementTypeReal& x, const CElementTypeReal& y,
                      const CElementTypeReal& z)
  : IElement_Sub3(NEvaluator::kVT_VelocityMod, NEvaluator::kET_MVEConstant, x, y, z) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& velocity,
                CVector3f& position) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeVelMod_UsingPosition() const override { return false; }
};
CHECK_SIZEOF(CMVEConstant, 0x30);

class CMVEFastConstant : public IElement {
public:
  inline explicit CMVEFastConstant(const CVector3f& value)
  : IElement(NEvaluator::kVT_VelocityMod, NEvaluator::kET_MVEFastConstant), mValue(value) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& velocity,
                CVector3f& position) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeVelMod_UsingPosition() const override { return false; }

private:
  CVector3f mValue;
};

class CMVEGravity : public IElement_Sub1 {
public:
  inline explicit CMVEGravity(const CElementTypeVector& acceleration)
  : IElement_Sub1(NEvaluator::kVT_VelocityMod, NEvaluator::kET_MVEGravity, acceleration) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& velocity,
                CVector3f& position) const override;
  bool GetConstValue(CVector3f& velocity, CVector3f& position) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeVelMod_UsingPosition() const override { return false; }
};
CHECK_SIZEOF(CMVEGravity, 0x20);

class CMVEWind : public IElement_Sub2 {
public:
  inline CMVEWind(const CElementTypeVector& velocity, const CElementTypeReal& factor)
  : IElement_Sub2(NEvaluator::kVT_VelocityMod, NEvaluator::kET_MVEWind, velocity, factor) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& velocity,
                CVector3f& position) const override;
  bool GetConstValue(CVector3f& velocity, CVector3f& position) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeVelMod_UsingPosition() const override { return false; }

  // The factor, if this only slows the particle down by a constant part.
  rstl::optional_object< float > GetOptimizedDrag(bool& isWind) const;
};
CHECK_SIZEOF(CMVEWind, 0x28);

class CMVEExplode : public IElement_Sub2 {
public:
  inline CMVEExplode(const CElementTypeReal& speed, const CElementTypeReal& factor)
  : IElement_Sub2(NEvaluator::kVT_VelocityMod, NEvaluator::kET_MVEExplode, speed, factor) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& velocity,
                CVector3f& position) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool IsNodeVelMod_UsingPosition() const override { return false; }
};
CHECK_SIZEOF(CMVEExplode, 0x28);

class CMVETimeChain : public IElement_Sub3 {
public:
  inline CMVETimeChain(const CElementTypeVelocityMod& first, const CElementTypeVelocityMod& second,
                       const CElementTypeInt& frames)
  : IElement_Sub3(NEvaluator::kVT_VelocityMod, NEvaluator::kET_MVETimeChain, first, second,
                  frames) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& velocity,
                CVector3f& position) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool IsNodeVelMod_UsingPosition() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  bool ResolveInitialOnlyConflict() override { return false; }
};
CHECK_SIZEOF(CMVETimeChain, 0x30);

class CMVEPulse : public IElement_Sub4 {
public:
  inline CMVEPulse(const CElementTypeInt& first, const CElementTypeInt& second,
                   const CElementTypeVelocityMod& firstMod,
                   const CElementTypeVelocityMod& secondMod)
  : IElement_Sub4(NEvaluator::kVT_VelocityMod, NEvaluator::kET_MVEPulse, first, second, firstMod,
                  secondMod) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& velocity,
                CVector3f& position) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool IsNodeVelMod_UsingPosition() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  bool ResolveInitialOnlyConflict() override { return false; }
};
CHECK_SIZEOF(CMVEPulse, 0x38);

class CMVEImplosion : public IElement_Sub4 {
public:
  inline CMVEImplosion(const CElementTypeVector& center, const CElementTypeReal& strength,
                       const CElementTypeReal& range, const CElementTypeReal& killRange, bool kills)
  : IElement_Sub4(NEvaluator::kVT_VelocityMod, NEvaluator::kET_MVEImplosion, center, strength,
                  range, killRange)
  , mKills(kills) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& velocity,
                CVector3f& position) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeVelMod_UsingPosition() const override { return true; }
  bool IsNodeCapableOfKillingParticle() const override;

private:
  bool mKills;
};
CHECK_SIZEOF(CMVEImplosion, 0x40);

class CMVELinearImplosion : public IElement_Sub4 {
public:
  inline CMVELinearImplosion(const CElementTypeVector& center, const CElementTypeReal& strength,
                             const CElementTypeReal& range, const CElementTypeReal& killRange,
                             bool kills)
  : IElement_Sub4(NEvaluator::kVT_VelocityMod, NEvaluator::kET_MVELinearImplosion, center,
                  strength, range, killRange)
  , mKills(kills) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& velocity,
                CVector3f& position) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeVelMod_UsingPosition() const override { return true; }
  bool IsNodeCapableOfKillingParticle() const override;

private:
  bool mKills;
};
CHECK_SIZEOF(CMVELinearImplosion, 0x40);

class CMVEExponentialImplosion : public IElement_Sub4 {
public:
  inline CMVEExponentialImplosion(const CElementTypeVector& center,
                                  const CElementTypeReal& strength, const CElementTypeReal& range,
                                  const CElementTypeReal& killRange, bool kills)
  : IElement_Sub4(NEvaluator::kVT_VelocityMod, NEvaluator::kET_MVEExponentialImplosion, center,
                  strength, range, killRange)
  , mKills(kills) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& velocity,
                CVector3f& position) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeVelMod_UsingPosition() const override { return true; }
  bool IsNodeCapableOfKillingParticle() const override;

private:
  bool mKills;
};
CHECK_SIZEOF(CMVEExponentialImplosion, 0x40);

class CMVESwirl : public IElement_Sub4 {
public:
  inline CMVESwirl(const CElementTypeVector& center, const CElementTypeVector& axis,
                   const CElementTypeReal& blend, const CElementTypeReal& speed)
  : IElement_Sub4(NEvaluator::kVT_VelocityMod, NEvaluator::kET_MVESwirl, center, axis, blend,
                  speed) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& velocity,
                CVector3f& position) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeVelMod_UsingPosition() const override { return true; }
};
CHECK_SIZEOF(CMVESwirl, 0x38);

class CMVESetPosition : public IElement_Sub1 {
public:
  inline explicit CMVESetPosition(const CElementTypeVector& position)
  : IElement_Sub1(NEvaluator::kVT_VelocityMod, NEvaluator::kET_MVESetPosition, position) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& velocity,
                CVector3f& position) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeVelMod_UsingPosition() const override { return true; }
};
CHECK_SIZEOF(CMVESetPosition, 0x20);

// Its velocity is the way it came.
class CMVESetPositionWithVelocity : public IElement_Sub1 {
public:
  inline explicit CMVESetPositionWithVelocity(const CElementTypeVector& position)
  : IElement_Sub1(NEvaluator::kVT_VelocityMod, NEvaluator::kET_MVESetPositionWithVelocity,
                  position) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& velocity,
                CVector3f& position) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeVelMod_UsingPosition() const override { return true; }
};

// Another modifier inside a sphere.
class CMVESphereVolume : public IElement_Sub3 {
public:
  inline CMVESphereVolume(const CElementTypeVector& center, const CElementTypeReal& radius,
                          const CElementTypeVelocityMod& mod)
  : IElement_Sub3(NEvaluator::kVT_VelocityMod, NEvaluator::kET_MVESphereVolume, center, radius,
                  mod) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& velocity,
                CVector3f& position) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeVelMod_UsingPosition() const override { return true; }
};
CHECK_SIZEOF(CMVESphereVolume, 0x30);

// Another modifier inside a box.
class CMVEBoxVolume : public IElement_Sub3 {
public:
  inline CMVEBoxVolume(const CElementTypeVector& center, const CElementTypeVector& size,
                       const CElementTypeVelocityMod& mod)
  : IElement_Sub3(NEvaluator::kVT_VelocityMod, NEvaluator::kET_MVEBoxVolume, center, size, mod) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& velocity,
                CVector3f& position) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeVelMod_UsingPosition() const override { return true; }
};
CHECK_SIZEOF(CMVEBoxVolume, 0x30);

class CMVECurlNoise : public IElement_Sub2 {
public:
  inline CMVECurlNoise(const CElementTypeVector& noise, const CElementTypeReal& blend, uchar mode)
  : IElement_Sub2(NEvaluator::kVT_VelocityMod, NEvaluator::kET_MVECurlNoise, noise, blend)
  , mMode(mode) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& velocity,
                CVector3f& position) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeVelMod_UsingPosition() const override { return true; }
  bool DoesNodeFinalizePosition() const override;

private:
  uchar mMode; // 0 adds the noise to the position, 1 mixes it with the velocity first
};
CHECK_SIZEOF(CMVECurlNoise, 0x30);

// Turns the velocity around at a plane; or the particle dies there.
class CMVEBounce : public IElement_Sub3 {
public:
  CMVEBounce(CElementTypeVector& point, const CUnitVector3f& normal, CElementTypeReal& restitution,
             CElementTypeReal& friction, bool dies);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& velocity,
                CVector3f& position) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeVelMod_UsingPosition() const override { return true; }
  bool IsNodeCapableOfKillingParticle() const override;

private:
  CUnitVector3f mNormal;
  bool mDies;
};
CHECK_SIZEOF(CMVEBounce, 0x40);
