#include "Kyoto/Graphics/NDepthFx.hpp"

#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Math/CTransform4f.hpp"

NDepthFx::SDepthFxData::SDepthFxData(EDepthFxType type, short priority, const CAABox& bounds,
                                     const CMaterialInstanceData& material,
                                     const CMaterialInstanceData& additiveMaterial)
: mType(type)
, mPriority(priority)
, mBounds(bounds)
, mMaterial(&material)
, mAdditiveMaterial(&additiveMaterial) {}

CAABox NDepthFx::extrude_volume_bounds(const CAABox& bounds, const CTransform4f& camera) {
  const CVector3f way = camera.GetColumn(2) * 9000.1f;
  const CVector3f& min = bounds.GetMinPoint();
  const CVector3f& max = bounds.GetMaxPoint();
  CAABox result = bounds;
  result.AccumulateBounds(way + CVector3f(min.GetX(), max.GetY(), min.GetZ()));
  result.AccumulateBounds(way + CVector3f(min.GetX(), min.GetY(), min.GetZ()));
  result.AccumulateBounds(way + CVector3f(max.GetX(), min.GetY(), min.GetZ()));
  result.AccumulateBounds(way + CVector3f(max.GetX(), max.GetY(), min.GetZ()));
  result.AccumulateBounds(way + CVector3f(max.GetX(), max.GetY(), max.GetZ()));
  result.AccumulateBounds(way + CVector3f(max.GetX(), min.GetY(), max.GetZ()));
  result.AccumulateBounds(way + CVector3f(min.GetX(), min.GetY(), max.GetZ()));
  result.AccumulateBounds(way + CVector3f(min.GetX(), max.GetY(), max.GetZ()));
  return result;
}

CAABox NDepthFx::make_universal_bounds() {
  return CAABox(CVector3f(-999999.0f, -999999.0f, -999999.0f), CVector3f(999999.0f, 999999.0f, 999999.0f));
}

typedef rstl::vector< NDepthFx::SDepthFxData, NRenderMemory::TReferenceAllocator > TDepthFx;

// Only what is transparent needs it.
static inline bool allows_depth_fx(const CSceneRenderContext& context) {
  return (context.mPass == kMP_Sorted || context.mPass == kMP_DelayedSorted) && context.mAllowDepthFx;
}

static inline const NDepthFx::SDepthFxData* find_volumetric(const CSceneRenderContext& context, const CAABox& bounds) {
  const NDepthFx::SDepthFxData* best = nullptr;
  const TDepthFx& all = context.mBins.GetDepthFx();
  for (TDepthFx::const_iterator it = all.begin(); it != all.end(); ++it) {
    if (it->mType == NDepthFx::kDFT_Volumetric && (best == nullptr || it->mPriority < best->mPriority) &&
        it->mBounds.DoBoundsOverlap(bounds)) {
      best = &*it;
    }
  }
  return best;
}

static inline const NDepthFx::SDepthFxData* find_analytic(const CSceneRenderContext& context) {
  const TDepthFx& all = context.mBins.GetDepthFx();
  for (TDepthFx::const_iterator it = all.begin(); it != all.end(); ++it) {
    if (it->mType == NDepthFx::kDFT_Analytic) {
      return &*it;
    }
  }
  return nullptr;
}

bool NDepthFx::inject_volumetric_depth_fx_data(const CSceneRenderContext& context, const CAABox& bounds,
                                               CMaterialInstance& instance) {
  if (allows_depth_fx(context)) {
    if (const SDepthFxData* data = find_volumetric(context, bounds)) {
      if (const CMaterialInstanceData* buffers = context.mBufferMaterial.get()) {
        instance.Append(data->mMaterial);
        instance.Append(buffers);
        return true;
      }
    }
  }
  return false;
}

bool NDepthFx::inject_volumetric_depth_fx_data_additive(const CSceneRenderContext& context, const CAABox& bounds,
                                                        CMaterialInstance& instance) {
  if (allows_depth_fx(context)) {
    if (const SDepthFxData* data = find_volumetric(context, bounds)) {
      if (const CMaterialInstanceData* buffers = context.mBufferMaterial.get()) {
        instance.Append(data->mAdditiveMaterial);
        instance.Append(buffers);
        return true;
      }
    }
  }
  return false;
}

bool NDepthFx::inject_analytic_depth_fx_data(const CSceneRenderContext& context, CMaterialInstance& instance) {
  if (allows_depth_fx(context)) {
    if (const SDepthFxData* data = find_analytic(context)) {
      instance.Append(data->mMaterial);
      return true;
    }
  }
  return false;
}

bool NDepthFx::inject_analytic_depth_fx_data_additive(const CSceneRenderContext& context, CMaterialInstance& instance) {
  if (allows_depth_fx(context)) {
    if (const SDepthFxData* data = find_analytic(context)) {
      instance.Append(data->mAdditiveMaterial);
      return true;
    }
  }
  return false;
}
