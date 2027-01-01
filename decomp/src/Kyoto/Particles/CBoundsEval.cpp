#include "Kyoto/Particles/CBoundsEval.hpp"

#include "Kyoto/Graphics/NRenderSceneNodeProxyUtil.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CModelElement.hpp"
#include "Kyoto/Particles/CParticleDynamicRenderState.hpp"
#include "Kyoto/Particles/CParticleElectric.hpp"
#include "Kyoto/Particles/CParticleSwoosh.hpp"

const CAABoxOptional& CBoundsShellEval::SolveFunc(NEvaluator::CVarContext& ctx) {
  mBox.Clear();
  const CParticleGen* const system = ctx.mSystem;
  for (int i = 0; i < system->mChildren.size(); ++i) {
    const CAABoxOptional& bounds = system->mChildren[i]->mBoundsEval->GetBounds();
    if (bounds.valid()) {
      mBox.Accumulate(*bounds.get());
    }
  }
  if (system->mDescription->mType == NParticle::kPT_Element &&
      static_cast< const CGenDescription* >(*system->mDescription)->mChildSystems.x38_ != nullptr) {
    static_cast< const CElementGen* >(system)->AddParticleChildSystemBounds(mBox);
  }
  return mBox;
}

// The game inlines this; the name is a guess.
static inline CTransform4f GetParticleTransform(const CElementGen* system) {
  if (system->GetGenDescription()->mSystem.xc0_11_) {
    return system->BuildCombinedSystemEmitterTransform();
  }
  return system->GetVar< CQuaternion >(system->mDescription->mSystemRotationVar)
      .BuildTransform4f(system->GetVar< CVector3f >(system->mDescription->mSystemTranslationVar),
                        system->GetVar< CVector3f >(system->mDescription->mSystemScaleVar));
}

const CAABoxOptional& CBoundsSystemEval::TransformBounds(CElementGen* system) {
  const CTransform4f xf = GetParticleTransform(system);
  mBox.Set((*mBox).GetTransformedAABox(xf));
  return mBox;
}

const CAABoxOptional& CBoundsFixedEval::SolveFunc(NEvaluator::CVarContext& ctx) {
  mBox.Clear();
  CElementGen* const system = static_cast< CElementGen* >(ctx.mSystem);
  const CGenDescription* const description = system->GetGenDescription();
  CVector3f center(CVector3f::skZeroVector);
  if (description->mSystem.x58_.get() != nullptr) {
    description->mSystem.x58_->GetValue(ctx, system->mTime, center);
  }
  CVector3f min;
  CVector3f max;
  if (description->mSystem.xc0_10_) {
    float radius = 0.f;
    description->mSystem.x50_->GetValue(ctx, system->mTime, radius);
    min = center - CVector3f(radius, radius, radius);
    max = CVector3f(radius, radius, radius) + center;
  } else if (description->mSystem.xc0_9_) {
    description->mSystem.x60_->GetValue(ctx, system->mTime, min);
    max = min + center;
  }
  mBox.Accumulate(min);
  mBox.Accumulate(max);
  return TransformBounds(system);
}

const CAABoxOptional& CBoundsSpriteEval::SolveFunc(NEvaluator::CVarContext& ctx) {
  mBox.Clear();
  CElementGen* const system = static_cast< CElementGen* >(ctx.mSystem);
  const int count = system->GetParticleCount();
  if (count == 0) {
    return mBox;
  }
  const NParticle::CParticle* particle = &system->GetParticle(0);
  const NParticle::CParticle* const end = particle + count;
  CVector3f min = particle->mPos;
  CVector3f max = particle->mPos;
  float size = CMath::FastFSel(particle->mSecondarySize - particle->mLineLengthOrSize, particle->mSecondarySize,
                               particle->mLineLengthOrSize);
  for (++particle; particle != end; ++particle) {
    const CVector3f& pos = particle->mPos;
    min.SetX(CMath::FastFSel(pos.GetX() - min.GetX(), min.GetX(), pos.GetX()));
    min.SetY(CMath::FastFSel(pos.GetY() - min.GetY(), min.GetY(), pos.GetY()));
    min.SetZ(CMath::FastFSel(pos.GetZ() - min.GetZ(), min.GetZ(), pos.GetZ()));
    max.SetX(CMath::FastFSel(pos.GetX() - max.GetX(), pos.GetX(), max.GetX()));
    max.SetY(CMath::FastFSel(pos.GetY() - max.GetY(), pos.GetY(), max.GetY()));
    max.SetZ(CMath::FastFSel(pos.GetZ() - max.GetZ(), pos.GetZ(), max.GetZ()));
    size = CMath::FastFSel(particle->mLineLengthOrSize - size, particle->mLineLengthOrSize, size);
    size = CMath::FastFSel(particle->mSecondarySize - size, particle->mSecondarySize, size);
  }
  const float half = size * 0.5f;
  mBox.Accumulate(CVector3f(min.GetX() - half, min.GetY() - half, min.GetZ() - half));
  mBox.Accumulate(CVector3f(max.GetX() + half, max.GetY() + half, max.GetZ() + half));
  return TransformBounds(system);
}

const CAABoxOptional& CBoundsModelBaseEval::SolveFunc(NEvaluator::CVarContext& ctx) {
  mBox.Clear();
  return mBox;
}

static const CAABox skPlaneBounds(CVector3f(-0.5f, -0.5f, 0.f), CVector3f(0.5f, 0.5f, 0.f)); // the name is a guess

void CBoundsPlanarEval::AddParticle(NEvaluator::CVarContext& ctx) {
  if (ctx.mRenderData != nullptr) {
    mBox.Accumulate(skPlaneBounds.GetTransformedAABox(ctx.mRenderData->mTransform));
  }
}

void CBoundsModelEval::AddParticle(NEvaluator::CVarContext& ctx) {
  const SModelParticleRenderData* const data = ctx.mRenderData;
  if (data == nullptr) {
    return;
  }
  const CElementGen* const system = static_cast< const CElementGen* >(ctx.mSystem);
  const CElementTypeModel& models = system->GetGenDescription()->mParticle.mModel.mModel;
  if (models.get() == nullptr) {
    return;
  }
  if (const CToken* const model = static_cast< const CModelElement* >(models.get())->GetModel(data->mModel)) {
    mBox.Accumulate(NRenderSceneNodeProxyUtil::get_local_model_render_bounds(*model).GetTransformedAABox(data->mTransform));
  }
}

const CAABoxOptional& CBoundsPairEval::SolveFunc(NEvaluator::CVarContext& ctx) {
  mBox.Clear();
  const CAABoxOptional& own = mOwn->Solve(ctx);
  if (own.valid()) {
    mBox.Accumulate(*own.get());
  }
  const CAABoxOptional& children = mChildren->Solve(ctx);
  if (children.valid()) {
    mBox.Accumulate(*children.get());
  }
  return mBox;
}

void CBoundsPairEval::AddParticle(NEvaluator::CVarContext& ctx) { mOwn->AddParticle(ctx); }

const CAABoxOptional& CBoundsPairEval::Finish(NEvaluator::CVarContext& ctx) {
  const CAABoxOptional& own = mOwn->GetBounds();
  if (own.valid()) {
    mBox.Accumulate(*own.get());
  }
  return *BoundsPtr();
}

// Without nodes: where the emitter is.
static inline CAABox EmitterPoint(const CParticleSwoosh& swoosh) {
  const CVector3f point = swoosh.GetVar< CVector3f >(swoosh.mDescription->mEmitterTranslationVar) +
                          swoosh.GetVar< CVector3f >(swoosh.mDescription->mSystemTranslationVar);
  return CAABox(point, point);
}

static inline CVector3f NodePoint(const SSwooshData& node) { return node.mTranslation + node.mUseOffset; }

// The box of the nodes with this much more on each side, where the effect is.
static inline CAABox GrownAndPlaced(const CAABox& box, float radius, const CParticleSwoosh& swoosh) {
  const CParticleDescription& description = **swoosh.mDescription;
  const CTransform4f xf =
      swoosh.GetVar< CQuaternion >(description.mSystemRotationVar)
          .BuildTransform4f(swoosh.GetVar< CVector3f >(description.mSystemTranslationVar),
                            swoosh.GetVar< CVector3f >(description.mSystemScaleVar));
  const CVector3f& min = box.GetMinPoint();
  const CVector3f& max = box.GetMaxPoint();
  return CAABox(CVector3f(min.GetX() - radius, min.GetY() - radius, min.GetZ() - radius),
                CVector3f(radius + max.GetX(), radius + max.GetY(), radius + max.GetZ()))
      .GetTransformedAABox(xf);
}

const CAABoxOptional& CBoundsSwooshEval::SolveFunc(NEvaluator::CVarContext& ctx) {
  mBox.Clear();
  const CParticleSwoosh& swoosh = *static_cast< const CParticleSwoosh* >(ctx.mSystem);
  if (swoosh.GetAliveCount() == 0) {
    mBox.Set(EmitterPoint(swoosh));
    return mBox;
  }
  const CVector3f last = NodePoint(swoosh.GetNode(swoosh.GetLastNode()));
  mBox.Set(CAABox(last, last));
  float radius = 0.f;
  const SSwooshData* node = &swoosh.GetNode(0);
  for (const SSwooshData* const end = node + swoosh.GetNodeCount(); node != end; ++node) {
    if (node->mActive) {
      mBox.Box().AccumulateBounds(NodePoint(*node));
      radius = CMath::FastMax(radius, node->mLeftRadius);
      radius = CMath::FastMax(radius, node->mRightRadius);
    }
  }
  mBox.Set(GrownAndPlaced(*mBox, radius, swoosh));
  return mBox;
}

const CAABoxOptional& CBoundsSwooshWithOffsetsEval::SolveFunc(NEvaluator::CVarContext& ctx) {
  mBox.Clear();
  const CParticleSwoosh& swoosh = *static_cast< const CParticleSwoosh* >(ctx.mSystem);
  if (swoosh.GetAliveCount() == 0) {
    mBox.Set(EmitterPoint(swoosh));
    return mBox;
  }
  const CVector3f last = NodePoint(swoosh.GetNode(swoosh.GetLastNode()));
  mBox.Set(CAABox(last, last));
  const float radius = swoosh.GetMaxSplineNodeOffset();
  const SSwooshData* node = &swoosh.GetNode(0);
  for (const SSwooshData* const end = node + swoosh.GetNodeCount(); node != end; ++node) {
    if (node->mActive) {
      mBox.Box().AccumulateBounds(NodePoint(*node));
    }
  }
  mBox.Set(GrownAndPlaced(*mBox, radius, swoosh));
  return mBox;
}

const CAABoxOptional& CBoundsElectricEval::SolveFunc(NEvaluator::CVarContext& ctx) {
  const CAABoxOptional bounds = static_cast< const CParticleElectric* >(ctx.mSystem)->GetBounds();
  mBox.Clear();
  if (bounds.valid()) {
    mBox.Set(*bounds);
  }
  return mBox;
}
