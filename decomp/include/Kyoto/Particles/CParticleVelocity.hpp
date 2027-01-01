#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

class CBuildContext;
class CElementGen;
class CQuaternion;
class CVelocityModDescription;
namespace NEvaluator {
class CVarContext;
}

namespace NParticle {
class CParticle;

// What the steps below need to know of their system. The names of the members are guesses.
class CVelocityDataContext {
public:
  struct SCoordinates {
    const CQuaternion* mRotation;
    const CVector3f* mScale;
    const CVector3f* mTranslation;
    CVector3f mInverseScale;
  };

  explicit CVelocityDataContext(CElementGen* system);

  CElementGen* mSystem;
  SCoordinates mEmitter; // its scale is always one
  SCoordinates mGlobal;
  const SCoordinates* mPositionCoordinates; // those in use: one of the above
  const SCoordinates* mVelocityCoordinates;
  int mTime;    // in ticks
  int mAge;     // the particle's
  bool mKilled; // the particle's life ended
};
CHECK_SIZEOF(CVelocityDataContext, 0x78);

// One step in working a particle's new speed and position out: a function that gives the next one.
class CVelocityOp {
public:
  typedef const CVelocityOp* (*FRun)(const NEvaluator::CVarContext& ctx, const CVelocityOp* op,
                                     CVelocityDataContext* data, CParticle* particle);

  CVelocityOp();
  explicit CVelocityOp(const FRun& run);
  CVelocityOp(const FRun& run, CVelocityOp* next);
  virtual ~CVelocityOp();

  CVelocityOp* Tail();

  FRun mRun;
  CVelocityOp* mNext; // owned
  int x18_;           // never set
};
CHECK_SIZEOF(CVelocityOp, 0x20);
} // namespace NParticle

// The steps that move the particles of a system.
class CParticleVelocity {
public:
  explicit CParticleVelocity(NParticle::CVelocityOp* first);
  ~CParticleVelocity();

  static CParticleVelocity* Compile(const CVelocityModDescription& description, CBuildContext& ctx);

  // Whether its life ended.
  bool ApplyVelocity(const NEvaluator::CVarContext& ctx, NParticle::CVelocityDataContext* data,
                     NParticle::CParticle* particle) const;

private:
  NParticle::CVelocityOp* mFirst;
};
CHECK_SIZEOF(CParticleVelocity, 0x8);
