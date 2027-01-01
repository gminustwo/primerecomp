#include "Kyoto/Particles/CParticleVelocity.hpp"

#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CModVectorElement.hpp"
#include "Kyoto/Particles/CParticle.hpp"
#include "Kyoto/Particles/CVelocityModDescription.hpp"
#include "rstl/optional_object.hpp"

using NEvaluator::CVarContext;
using NParticle::CParticle;
using NParticle::CVelocityDataContext;
using NParticle::CVelocityOp;

// The names in here are guesses.
namespace {

enum ESpace {
  kS_System, // where particles are kept
  kS_Emitter,
  kS_World
};

enum ECoordinates { kC_None, kC_Emitter, kC_Global };

// From one space to the one around it.
struct SSpaceStep {
  int mInner;
  int mOuter;
  int mCoordinates;
};

struct SSpaceChange {
  int mFrom;
  int mTo;
  const SSpaceStep* const* mSteps; // the last one is null
  bool mInward;                    // the steps backwards
};

const SSpaceStep skEmitterToSystem = {kS_Emitter, kS_System, kC_Emitter};
const SSpaceStep skSystemToWorld = {kS_System, kS_World, kC_Global};
const SSpaceStep* const skEmitterSystem[] = {&skEmitterToSystem, nullptr};
const SSpaceStep* const skSystemWorld[] = {&skSystemToWorld, nullptr};
const SSpaceStep* const skEmitterWorld[] = {&skEmitterToSystem, &skSystemToWorld, nullptr};

const SSpaceChange skSpaceChanges[] = {
    {kS_System, kS_Emitter, skEmitterSystem, true},  {kS_System, kS_World, skSystemWorld, false},
    {kS_Emitter, kS_System, skEmitterSystem, false}, {kS_Emitter, kS_World, skEmitterWorld, false},
    {kS_World, kS_System, skSystemWorld, true},      {kS_World, kS_Emitter, skEmitterWorld, true},
};

inline const SSpaceChange* FindSpaceChange(int from, int to) {
  for (const SSpaceChange& change : skSpaceChanges) {
    if (change.mFrom == from && change.mTo == to) {
      return &change;
    }
  }
  return nullptr;
}

// A step with a value of its own.
template < typename T > class TVelocityOp : public CVelocityOp {
public:
  inline explicit TVelocityOp(const T& value)
  : mValue(value) {}

  T mValue;
};

template < typename T > inline const T& ValueOf(const CVelocityOp* op) {
  return static_cast< const TVelocityOp< T >* >(op)->mValue;
}

const CVelocityOp* Move(const CVarContext&, const CVelocityOp* op, CVelocityDataContext*,
                        CParticle* particle) {
  particle->mPos += particle->mVel;
  return op->mNext;
}

const CVelocityOp* StartAlive(const CVarContext&, const CVelocityOp* op, CVelocityDataContext* data,
                              CParticle*) {
  data->mKilled = false;
  return op->mNext;
}

const CVelocityOp* FindAge(const CVarContext&, const CVelocityOp* op, CVelocityDataContext* data,
                           CParticle* particle) {
  data->mAge = data->mTime - particle->mStartTime;
  return op->mNext;
}

const CVelocityOp* ApplyDrag(const CVarContext&, const CVelocityOp* op, CVelocityDataContext*,
                             CParticle* particle) {
  particle->mVel -= ValueOf< float >(op) * particle->mVel;
  return op->mNext;
}

const CVelocityOp* UseEmitterForPosition(const CVarContext&, const CVelocityOp* op,
                                         CVelocityDataContext* data, CParticle*) {
  data->mPositionCoordinates = &data->mEmitter;
  return op->mNext;
}

const CVelocityOp* UseGlobalForPosition(const CVarContext&, const CVelocityOp* op,
                                        CVelocityDataContext* data, CParticle*) {
  data->mPositionCoordinates = &data->mGlobal;
  return op->mNext;
}

const CVelocityOp* UseEmitterForVelocity(const CVarContext&, const CVelocityOp* op,
                                         CVelocityDataContext* data, CParticle*) {
  data->mVelocityCoordinates = &data->mEmitter;
  return op->mNext;
}

const CVelocityOp* UseGlobalForVelocity(const CVarContext&, const CVelocityOp* op,
                                        CVelocityDataContext* data, CParticle*) {
  data->mVelocityCoordinates = &data->mGlobal;
  return op->mNext;
}

const CVelocityOp* PositionOutward(const CVarContext&, const CVelocityOp* op,
                                   CVelocityDataContext* data, CParticle* particle) {
  const CVelocityDataContext::SCoordinates& coordinates = *data->mPositionCoordinates;
  particle->mPos = *coordinates.mTranslation +
                   coordinates.mRotation->TransformLocal(
                       CVector3f::ByElementMultiply(*coordinates.mScale, particle->mPos));
  return op->mNext;
}

const CVelocityOp* VelocityOutward(const CVarContext&, const CVelocityOp* op,
                                   CVelocityDataContext* data, CParticle* particle) {
  const CVelocityDataContext::SCoordinates& coordinates = *data->mVelocityCoordinates;
  particle->mVel = coordinates.mRotation->TransformLocal(
      CVector3f::ByElementMultiply(*coordinates.mScale, particle->mVel));
  return op->mNext;
}

const CVelocityOp* PositionInward(const CVarContext&, const CVelocityOp* op,
                                  CVelocityDataContext* data, CParticle* particle) {
  const CVelocityDataContext::SCoordinates& coordinates = *data->mPositionCoordinates;
  particle->mPos = CVector3f::ByElementMultiply(
      coordinates.mInverseScale,
      coordinates.mRotation->TransformInvLocal(particle->mPos - *coordinates.mTranslation));
  return op->mNext;
}

const CVelocityOp* VelocityInward(const CVarContext&, const CVelocityOp* op,
                                  CVelocityDataContext* data, CParticle* particle) {
  const CVelocityDataContext::SCoordinates& coordinates = *data->mVelocityCoordinates;
  particle->mVel = CVector3f::ByElementMultiply(
      coordinates.mInverseScale, coordinates.mRotation->TransformInvLocal(particle->mVel));
  return op->mNext;
}

const CVelocityOp* AddVelocity(const CVarContext&, const CVelocityOp* op, CVelocityDataContext*,
                               CParticle* particle) {
  particle->mVel += ValueOf< CVector3f >(op);
  return op->mNext;
}

// For elements that need to know the velocity only.
const CVelocityOp* RunVelocityElement(const CVarContext& ctx, const CVelocityOp* op,
                                      CVelocityDataContext*, CParticle* particle) {
  ValueOf< const IElement* >(op)->GetValue(ctx, 0, particle->mVel, particle->mVel);
  return op->mNext;
}

const CVelocityOp* RunElement(const CVarContext& ctx, const CVelocityOp* op,
                              CVelocityDataContext* data, CParticle* particle) {
  if (ValueOf< const IElement* >(op)->GetValue(ctx, data->mAge, particle->mVel, particle->mPos)) {
    data->mKilled = true;
    return nullptr;
  }
  return op->mNext;
}

// Puts the steps together, and remembers which spaces the velocity and the position are in then.
class CVelocityOpBuilder {
public:
  inline CVelocityOpBuilder()
  : mFindsAge(false)
  , mCanKill(false)
  , mFirst(nullptr) {}

  inline void Add(CVelocityOp* op) {
    if (mFirst != nullptr) {
      mFirst->Tail()->mNext = op;
    } else {
      mFirst = op;
    }
  }
  inline void Add(CVelocityOp::FRun run) { Add(new ("NA", nullptr) CVelocityOp(run)); }

  void ChangeSpace(const SSpaceStep* const* steps, bool inward, bool position);
  inline void EnterSpace(int space, bool position) {
    if (mStates[position].mSpace != space) {
      const SSpaceChange* const change = FindSpaceChange(mStates[position].mSpace, space);
      ChangeSpace(change->mSteps, change->mInward, position);
    }
  }
  inline CVelocityOp* Finish() {
    EnterSpace(kS_System, false);
    EnterSpace(kS_System, true);
    return mFirst;
  }

  struct SState {
    inline SState()
    : mSpace(kS_System)
    , mCoordinates(kC_None) {}

    int mSpace;
    int mCoordinates;
  };

  SState mStates[2]; // the velocity's and the position's
  bool mFindsAge;
  bool mCanKill;
  CVelocityOp* mFirst;
};

void CVelocityOpBuilder::ChangeSpace(const SSpaceStep* const* steps, bool inward, bool position) {
  SState& state = mStates[position];
  if (inward) {
    const SSpaceStep* const* step = steps;
    while (*step != nullptr) {
      ++step;
    }
    while (--step >= steps) {
      if (state.mCoordinates != (*step)->mCoordinates) {
        const int coordinates = (*step)->mCoordinates;
        if (position) {
          Add(coordinates == kC_Emitter ? &UseEmitterForPosition : &UseGlobalForPosition);
        } else {
          Add(coordinates == kC_Emitter ? &UseEmitterForVelocity : &UseGlobalForVelocity);
        }
        state.mCoordinates = coordinates;
      }
      if (state.mSpace != (*step)->mInner) {
        const int space = (*step)->mInner;
        Add(position ? &PositionInward : &VelocityInward);
        state.mSpace = space;
      }
    }
  } else if (steps != nullptr) {
    for (; *steps != nullptr; ++steps) {
      if (state.mCoordinates != (*steps)->mCoordinates) {
        const int coordinates = (*steps)->mCoordinates;
        if (position) {
          Add(coordinates == kC_Emitter ? &UseEmitterForPosition : &UseGlobalForPosition);
        } else {
          Add(coordinates == kC_Emitter ? &UseEmitterForVelocity : &UseGlobalForVelocity);
        }
        state.mCoordinates = coordinates;
      }
      if (state.mSpace != (*steps)->mOuter) {
        const int space = (*steps)->mOuter;
        Add(position ? &PositionOutward : &VelocityOutward);
        state.mSpace = space;
      }
    }
  }
}

inline void SetCoordinates(CVelocityDataContext::SCoordinates& coordinates,
                           const CQuaternion& rotation, const CVector3f& scale,
                           const CVector3f& translation) {
  coordinates.mRotation = &rotation;
  coordinates.mScale = &scale;
  coordinates.mTranslation = &translation;
  coordinates.mInverseScale = CVector3f(
      FastReciprocalF(scale.GetX()), FastReciprocalF(scale.GetY()), FastReciprocalF(scale.GetZ()));
}

} // namespace

NParticle::CVelocityDataContext::CVelocityDataContext(CElementGen* system)
: mSystem(system)
, mPositionCoordinates(nullptr)
, mVelocityCoordinates(nullptr)
, mTime(0)
, mAge(0)
, mKilled(false) {
  const CParticleDescription& description = **system->GetDescription();
  SetCoordinates(mEmitter, system->GetVar< CQuaternion >(description.mEmitterRotationVar),
                 CVector3f::skOneVector,
                 system->GetVar< CVector3f >(description.mEmitterTranslationVar));
  SetCoordinates(mGlobal, system->GetVar< CQuaternion >(description.mSystemRotationVar),
                 system->GetVar< CVector3f >(description.mSystemScaleVar),
                 system->GetVar< CVector3f >(description.mSystemTranslationVar));
}

NParticle::CVelocityOp::CVelocityOp()
: mRun(nullptr)
, mNext(nullptr) {}

NParticle::CVelocityOp::CVelocityOp(const FRun& run)
: mRun(run)
, mNext(nullptr) {}

NParticle::CVelocityOp::CVelocityOp(const FRun& run, CVelocityOp* next)
: mRun(run)
, mNext(next) {}

NParticle::CVelocityOp::~CVelocityOp() {
  delete mNext;
  mNext = nullptr;
}

NParticle::CVelocityOp* NParticle::CVelocityOp::Tail() {
  CVelocityOp* last = nullptr;
  for (CVelocityOp* op = this; op != nullptr; op = op->mNext) {
    last = op;
  }
  return last;
}

CParticleVelocity::CParticleVelocity(CVelocityOp* first)
: mFirst(first) {}

CParticleVelocity::~CParticleVelocity() {
  if (mFirst != nullptr) {
    delete mFirst;
    mFirst = nullptr;
  }
}

CParticleVelocity* CParticleVelocity::Compile(const CVelocityModDescription& description,
                                              CBuildContext&) {
  if (!description.mIsEnabled) {
    return nullptr;
  }
  CVelocityOpBuilder builder;
  bool finalizesPosition = false;
  for (int i = 0; i < description.mCount; ++i) {
    if (description.mModifiers[i]->DoesNodeFinalizePosition()) {
      finalizesPosition = true;
      break;
    }
  }
  if (!finalizesPosition) {
    builder.Add(&Move);
  }

  for (int i = 0; i < description.mCount; ++i) {
    const IElement* const element = description.mModifiers[i];
    const uchar space = description.mSpaces[i];
    if (element->GetIsCapableOfKillingParticle() && !builder.mCanKill) {
      builder.Add(&StartAlive);
      builder.mCanKill = true;
    }
    if (element->GetIsUsingTime() && !builder.mFindsAge) {
      builder.Add(&FindAge);
      builder.mFindsAge = true;
    }

    bool needsSpace = true;
    if (element->GetType() == NEvaluator::kET_MVEWind) {
      const rstl::optional_object< float > drag =
          static_cast< const CMVEWind* >(element)->GetOptimizedDrag(needsSpace);
      if (drag.valid()) {
        TVelocityOp< float >* const op = new ("NA", nullptr) TVelocityOp< float >(*drag);
        op->mRun = &ApplyDrag;
        builder.Add(op);
        continue;
      }
    }

    const int positionSpace = element->GetIsUsingPosition() ? space : -1;
    if (needsSpace) {
      builder.EnterSpace(space, false);
      if (positionSpace != -1) {
        builder.EnterSpace(positionSpace, true);
      }
    }

    if (element->GetType() == NEvaluator::kET_MVEGravity && element->GetIsConstant()) {
      CVector3f velocity(CVector3f::skZeroVector);
      CVector3f position(CVector3f::skZeroVector);
      if (element->GetConstValue(velocity, position)) {
        TVelocityOp< CVector3f >* const op = new ("NA", nullptr) TVelocityOp< CVector3f >(velocity);
        op->mRun = &AddVelocity;
        builder.Add(op);
        continue;
      }
    }
    TVelocityOp< const IElement* >* const op =
        new ("NA", nullptr) TVelocityOp< const IElement* >(element);
    op->mRun = element->GetIsCapableOfKillingParticle() || element->GetIsUsingTime() ||
                       element->GetIsUsingPosition()
                   ? &RunElement
                   : &RunVelocityElement;
    builder.Add(op);
  }
  return new ("NA", nullptr) CParticleVelocity(builder.Finish());
}

bool CParticleVelocity::ApplyVelocity(const CVarContext& ctx, CVelocityDataContext* data,
                                      CParticle* particle) const {
  const CVelocityOp* op = mFirst;
  do {
    op = op->mRun(ctx, op, data, particle);
  } while (op != nullptr);
  return data->mKilled;
}
