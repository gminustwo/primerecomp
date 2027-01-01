#pragma once

#include "types.h"

class CGraphicsDebugDraw;
class CParticleSceneNode;
class CRelAngle;
class CSceneTonemapParams;
class CVector3f;
class CVector4f;
struct SSwooshData;

namespace NParticle {
enum ESortMode : int { // the names are guesses; -1 for effects that have none
  kSM_None,
  kSM_Depth,
  kSM_Older,
  kSM_ParticleOrder, // as the effect has sorted them
  kSM_Younger
};
}

namespace NParticleSceneNode {
enum ERenderPass { kRP_Unsorted, kRP_Sorted }; // the names of the values are guesses

// Two rows of a matrix; what the last two numbers of the vector hold depends on the mode.
CVector4f pack_texture_transform(float offsetX, float offsetY, float scaleX, float scaleY,
                                 CRelAngle rotation, uint mode);
const CVector4f& identity_texture_transform();
CVector4f lerp_packed_texture_transform(const CVector4f& a, const CVector4f& b, float t);
float resolve_inverse_exposure(const CParticleSceneNode& node, const CSceneTonemapParams& params);

// One of the particles that are sorted before they are drawn. The names of the fields are guesses.
struct SSortedParticleListItem {
  struct CDepthPredicate {
    inline bool operator()(const SSortedParticleListItem& a, const SSortedParticleListItem& b) const {
      return a.mDepth > b.mDepth;
    }
  };
  struct COlderLifetimePredicate {
    inline bool operator()(const SSortedParticleListItem& a, const SSortedParticleListItem& b) const {
      return a.mStartTime > b.mStartTime;
    }
  };
  struct CYoungerLifetimePredicate {
    inline bool operator()(const SSortedParticleListItem& a, const SSortedParticleListItem& b) const {
      return a.mStartTime < b.mStartTime;
    }
  };

  float mDepth;
  int mStartTime;
  int mIndex;
  const float* mUV; // null without
  const float* mIndUV;
};
CHECK_SIZEOF(SSortedParticleListItem, 0x20);

// Points between the nodes of a swoosh, from the nodes around them or the way the two nodes look.
class CSwooshSplineCalc {
public:
  inline explicit CSwooshSplineCalc(CGraphicsDebugDraw* debugDraw) : mDebugDraw(debugDraw) {}

  CVector3f GetPointCatmullRom(const CVector3f& p0, const CVector3f& p1, const CVector3f& p2, const CVector3f& p3,
                               float t) const;
  CVector3f GetPointHermite(const CVector3f& p0, const CVector3f& tangent0, const CVector3f& p1,
                            const CVector3f& tangent1, float t) const;
  CVector3f GetPointHermiteTangentViaCatmullRom(const CVector3f& p0, const CVector3f& p1, const CVector3f& p2,
                                                const CVector3f& p3, float t) const;
  CVector3f GetPointHermiteTangentViaOrientation(const CVector3f& p0, const SSwooshData& node0, const CVector3f& p1,
                                                 const SSwooshData& node1, float t) const;
  // Two curves that meet halfway.
  CVector3f GetPointQuadraticBezier(const CVector3f& p0, const CVector3f& tangent0, const CVector3f& p1,
                                    const CVector3f& tangent1, float t) const;
  CVector3f GetPointQuadraticBezierTangentViaCatmullRom(const CVector3f& p0, const CVector3f& p1, const CVector3f& p2,
                                                        const CVector3f& p3, float t) const;
  CVector3f GetPointQuadraticBezierViaCatmullRomOrientationHybrid(const CVector3f& p0, const CVector3f& p1,
                                                                  const CVector3f& p2, const CVector3f& p3,
                                                                  const SSwooshData& node1, const SSwooshData& node2,
                                                                  float t) const;

private:
  CGraphicsDebugDraw* mDebugDraw; // nothing uses it
};
} // namespace NParticleSceneNode
