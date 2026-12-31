#include "Kyoto/Graphics/NHardwareOcclusion.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsTokenFactory.hpp"
#include "Kyoto/Graphics/CGraphicsTransformCache.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/NMaterialSimpleDepth.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"

namespace NHardwareOcclusion {

SQueryInfo::SQueryInfo(const CAABox& bounds, TContextId id, TQueryFlags flags)
: mBounds(bounds), mId(id), mFlags(flags) {}

SQueryInfo::SQueryInfo(const CVector3f& center, const CVector2f& size, TContextId id, TQueryFlags flags)
: mBounds(CVector3f(center.GetX() - size.GetX() * 0.5f, center.GetY() - size.GetY() * 0.5f, center.GetZ() - 0.05f),
          CVector3f(size.GetX() * 0.5f + center.GetX(), size.GetY() * 0.5f + center.GetY(), center.GetZ() + 0.05f))
, mId(id)
, mFlags(flags) {
  mFlags.Set(kQF_FacesCamera, true);
}

SQueryPending::SQueryPending(rstl::ncrc_ptr< CGraphicsOcclusionQueryToken >&& query, TContextId id)
: mQuery(rstl::move(query)), mId(id) {}

void CQueryStore::AllocateQueries(rstl::memory_array< rstl::ncrc_ptr< CGraphicsOcclusionQueryToken > >& queries) {
  const ulong needed = ulong(queries.size());
  if (needed == 0) {
    return;
  }
  if (needed > ulong(long(mFree.size()))) {
    const ulong missing = needed - ulong(long(mFree.size()));
    mFree.reserve(needed);
    for (ulong i = 0; i < missing; ++i) {
      mFree.push_back(CGraphicsTokenFactory::BuildOccusionQueryToken());
    }
  }
  for (ulong i = 0; i < ulong(queries.size()); ++i) {
    queries[long(i)] = rstl::move(mFree[i]);
  }
  mFree.erase(mFree.begin(), mFree.begin() + queries.size());
}

void CQueryStore::AddPendingQueries(const rstl::memory_array< const SQueryPending >& queries) {
  mPending.reserve(ulong(long(mPending.size()) + queries.size()));
  typedef rstl::const_pointer_iterator< const SQueryPending, rstl::memory_array< const SQueryPending >,
                                        rstl::NMemoryArrayPrivate::SMemoryArrayValues >
      const_iterator;
  mPending.insert_into(mPending.end(), ulong(queries.size()), const_iterator(queries.begin()));
}

void CQueryStore::Update(CGraphicsDeviceContext& context) {
  mResults.clear();
  mFree.reserve(ulong(long(mFree.size()) + long(mPending.size())));
  for (rstl::vector< SQueryPending >::iterator it = mPending.begin(); it != mPending.end();) {
    if (!it->mQuery->IsComplete(context)) {
      ++it;
      continue;
    }
    const ulong samples = it->mQuery->GetPixelCount();
    if (ulong* const known = mResults.find_sorted(it->mId)) {
      *known = samples;
    } else {
      mResults.insert_sorted(it->mId, samples);
    }
    mFree.push_back(it->mQuery);
    it = mPending.erase(it);
  }
}

rstl::optional_object< ulong, true > CQueryStore::GetLatestResult(TContextId id) const {
  const ulong* const samples = mResults.find_sorted(id);
  return samples != nullptr ? rstl::optional_object< ulong, true >(*samples) : rstl::optional_object< ulong, true >();
}

void update_and_bind_to_ctx(CGraphicsDeviceContext& context, CQueryStore& store, CSceneRenderContext& renderContext) {
  store.Update(context);
  renderContext.mOcclusionQueries = &store;
}

void render_queries(CGraphicsDeviceContext& context, CQueryStore& store,
                    rstl::memory_array< const SQueryInfo > queries) {
  if (queries.size() == 0) {
    return;
  }
  const uint count = uint(queries.size());
  rstl::vector< rstl::ncrc_ptr< CGraphicsOcclusionQueryToken > > tokens((ulong(count)));
  rstl::memory_array< rstl::ncrc_ptr< CGraphicsOcclusionQueryToken > > allTokens(tokens.data(), tokens.size());
  store.AllocateQueries(allTokens);
  rstl::vector< SQueryPending > pending;
  pending.reserve(count);

  const rstl::single_ptr< CMaterialInstanceData > material = NMaterialSimpleDepth::build_depth_only_instance();
  CGraphicsState state;
  state.SetColorMask(SColorMaskState::NoColorWrite(0xff));
  state.SetBlendMode(SBlendModeState(EBlendMode(0)));
  state.SetCullMode(kCM_Back);
  for (uint i = 0; i < count; ++i) {
    const SQueryInfo& query = queries[i];
    const CVector3f half = (query.mBounds.GetMaxPoint() - query.mBounds.GetMinPoint()) * 0.5f;
    const CVector3f scale(CMath::FastMax(0.1f, half.GetX()), CMath::FastMax(0.1f, half.GetY()),
                          CMath::FastMax(0.1f, half.GetZ()));
    rstl::optional_object< CTransform4f > modelToWorld;
    if (query.mFlags.Has(kQF_FacesCamera)) {
      const CTransform4f& camera = context.TransformCache().GetRetroViewToWorld();
      modelToWorld = CTransform4f::LookAt(query.mBounds.GetCenterPoint(), camera.GetTranslation(), camera.GetColumn(1),
                                          0.0000019073486f) *
                     CTransform4f::Scale(scale);
    } else {
      modelToWorld = CTransform4f::Translate(query.mBounds.GetCenterPoint()) * CTransform4f::Scale(scale);
    }
    context.TransformCache().BindModelToWorld(*modelToWorld);
    state.SetDepthMode(SDepthModeState(query.mFlags.Has(kQF_DepthTest) ? kDM_Test : kDM_Always));
    context.BindExplicitState(state);
    tokens[i]->Begin(context);
    CGraphicsUtilCache::Get()->DrawUniformCube_PositionOnly(context, *material, EMaterialTechnique(-1));
    tokens[i]->End(context);
    pending.push_back(SQueryPending(rstl::move(tokens[i]), query.mId));
  }
  store.AddPendingQueries(rstl::memory_array< const SQueryPending >(pending.data(), pending.size()));
}

} // namespace NHardwareOcclusion
