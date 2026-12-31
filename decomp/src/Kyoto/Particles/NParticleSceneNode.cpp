#include "Kyoto/Particles/NParticleSceneNode.hpp"

#include "Kyoto/Graphics/CSceneTonemapParams.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Particles/CGenDescription.hpp" // the checker describes a node by one of these
#include "Kyoto/Particles/CParticleDescription.hpp"
#include "Kyoto/Particles/CParticleSceneNode.hpp"
#include "Kyoto/Particles/CParticleStaticRenderState.hpp"
#include "Kyoto/Particles/CParticleSwoosh.hpp"

static const float kPackedMax = 65535.f;
static const float kTwoPi = 6.2831855f;

static inline float as_float(uint bits) {
  float value;
  __builtin_memcpy(&value, &bits, sizeof(value));
  return value;
}

static inline uint as_bits(float value) {
  uint bits;
  __builtin_memcpy(&bits, &value, sizeof(bits));
  return bits;
}

static inline float lerp(float a, float b, float t) { return a + (b - a) * t; }

// What is behind the point, with its sign, as 16 bits.
static inline int pack_offset(float offset) {
  const float size = __builtin_fabsf(offset);
  const float rest = size - float(int(size));
  const float wrapped = offset >= 0.f ? rest : -rest;
  return int((wrapped + 1.f) * 0.5f * kPackedMax);
}

static inline float unpack(uint bits) { return float(bits & 0xffff) * (1.f / kPackedMax); }
static inline float unpack_offset(uint bits) { return unpack(bits) * 2.f - 1.f; }

static inline int pack_angle(float radians) {
  float angle = radians - float(int(radians * 0.15915494f)) * kTwoPi;
  if (angle < 0.f) {
    angle += kTwoPi;
  }
  return int(__builtin_fminf(angle / kTwoPi, 1.f) * kPackedMax);
}

CVector4f NParticleSceneNode::pack_texture_transform(float offsetX, float offsetY, float scaleX, float scaleY,
                                                     CRelAngle rotation, uint mode) {
  const uint offset = (uint(pack_offset(offsetX)) & 0xffff) | uint(pack_offset(offsetY)) << 16;
  const uint angle = (uint(pack_angle(rotation.AsRadians())) & 0xffff) | mode << 16;
  return CVector4f(scaleX, scaleY, as_float(offset), as_float(angle));
}

static const CVector4f skIdentityTransform(1.f, 1.f, as_float(0x7fff7fff), 0.f);

const CVector4f& NParticleSceneNode::identity_texture_transform() { return skIdentityTransform; }

CVector4f NParticleSceneNode::lerp_packed_texture_transform(const CVector4f& a, const CVector4f& b, float t) {
  const uint offsetA = as_bits(a.GetZ());
  const uint angleA = as_bits(a.GetW());
  const uint offsetB = as_bits(b.GetZ());
  const uint angleB = as_bits(b.GetW());
  return pack_texture_transform(
      lerp(unpack_offset(offsetA), unpack_offset(offsetB), t),
      lerp(unpack_offset(offsetA >> 16), unpack_offset(offsetB >> 16), t), lerp(a.GetX(), b.GetX(), t),
      lerp(a.GetY(), b.GetY(), t), CRelAngle::FromRadians(lerp(unpack(angleA) * kTwoPi, unpack(angleB) * kTwoPi, t)),
      uint(lerp(float(angleA >> 16), float(angleB >> 16), t)));
}

float NParticleSceneNode::resolve_inverse_exposure(const CParticleSceneNode& node, const CSceneTonemapParams& params) {
  if (node.GetDescription().IsInverseExposed()) {
    return params.GetInverseExposure(
        EExposureUsage(node.GetStaticState().GetFlags().Has(CParticleStaticRenderState::kF_Blends)));
  }
  return 1.f;
}

namespace NParticleSceneNode {

CVector3f CSwooshSplineCalc::GetPointCatmullRom(const CVector3f& p0, const CVector3f& p1, const CVector3f& p2,
                                                const CVector3f& p3, float t) const {
  if (t <= 0.f) {
    return p1;
  }
  if (t >= 1.f) {
    return p2;
  }
  const float t2 = t * t;
  const float t3 = t2 * t;
  const float c0 = t2 - t3 * 0.5f - t * 0.5f;
  const float c1 = t3 * 1.5f + t2 * -2.5f + 1.f;
  const float c2 = t * 0.5f + (t2 * 2.f - t3 * 1.5f);
  const float c3 = t3 * 0.5f - t2 * 0.5f;
  return p0 * c0 + p1 * c1 + p2 * c2 + p3 * c3;
}

CVector3f CSwooshSplineCalc::GetPointHermite(const CVector3f& p0, const CVector3f& tangent0, const CVector3f& p1,
                                             const CVector3f& tangent1, float t) const {
  const float t2 = t * t;
  const float t3 = t2 * t;
  return p0 * (t3 * 2.f - t2 * 3.f + 1.f) + tangent0 * (t3 - t2 * 2.f + t) + p1 * (t2 * 3.f - t3 * 2.f) +
         tangent1 * (t3 - t2);
}

CVector3f CSwooshSplineCalc::GetPointHermiteTangentViaCatmullRom(const CVector3f& p0, const CVector3f& p1,
                                                                 const CVector3f& p2, const CVector3f& p3,
                                                                 float t) const {
  return GetPointHermite(p1, (p2 - p0) * 0.5f, p2, (p3 - p1) * 0.5f, t);
}

CVector3f CSwooshSplineCalc::GetPointHermiteTangentViaOrientation(const CVector3f& p0, const SSwooshData& node0,
                                                                  const CVector3f& p1, const SSwooshData& node1,
                                                                  float t) const {
  const CVector3f tangent0 = node0.mOrientation.Transform(CVector3f::skForwardVector);
  const CVector3f tangent1 = node1.mOrientation.Transform(CVector3f::skForwardVector);
  return GetPointHermite(p0, tangent0, p1, tangent1, t);
}

CVector3f CSwooshSplineCalc::GetPointQuadraticBezier(const CVector3f& p0, const CVector3f& tangent0,
                                                     const CVector3f& p1, const CVector3f& tangent1, float t) const {
  const CVector3f between = p1 - p0;
  const CVector3f normal = CVector3f::Cross(tangent0, tangent1);
  const float square = normal.MagSquared();
  CVector3f middle;
  if (__builtin_fabsf(square) < 0.0001f) {
    middle = (p0 + p1) * 0.5f;
  } else {
    // Where the two tangents come closest to each other.
    const float inverse = FastReciprocalF(square);
    const float distance0 = CMatrix3f(between, tangent1, normal).Determinant() * inverse;
    const float distance1 = CMatrix3f(between, tangent0, normal).Determinant() * inverse;
    middle = ((p0 + tangent0 * distance0) + (p1 + tangent1 * distance1)) * 0.5f;
  }
  const float rest = 1.f - t;
  return (p0 * rest + middle * t) * rest + (middle * rest + p1 * t) * t;
}

CVector3f CSwooshSplineCalc::GetPointQuadraticBezierTangentViaCatmullRom(const CVector3f& p0, const CVector3f& p1,
                                                                         const CVector3f& p2, const CVector3f& p3,
                                                                         float t) const {
  return GetPointQuadraticBezier(p1, (p2 - p0) * 0.5f, p2, (p3 - p1) * -0.5f, t);
}

CVector3f CSwooshSplineCalc::GetPointQuadraticBezierViaCatmullRomOrientationHybrid(
    const CVector3f& p0, const CVector3f& p1, const CVector3f& p2, const CVector3f& p3, const SSwooshData& node1,
    const SSwooshData& node2, float t) const {
  const CVector3f tangent0 =
      p0 == p1 ? node1.mOrientation.Transform(CVector3f::skForwardVector) : (p2 - p0) * 0.5f;
  const CVector3f tangent1 =
      p2 == p3 ? -node2.mOrientation.Transform(CVector3f::skForwardVector) : (p3 - p1) * -0.5f;
  return GetPointQuadraticBezier(p1, tangent0, p2, tangent1, t);
}

} // namespace NParticleSceneNode
