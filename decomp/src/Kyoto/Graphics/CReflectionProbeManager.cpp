#include "Kyoto/Graphics/CReflectionProbeManager.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsIndexBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/CReflectionProbe.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Materials/NMaterialReflectionProbe.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_by_doubling.hpp"

#include <float.h>

static const float skSmallestWeight = 0.00001f;

CReflectionProbeManager::CReflectionProbeManager()
: mBlendCubeMap(EMaterialDataId(11), rstl::ncrc_ptr< CGraphicsTextureToken >())
, mDefaultCubeMap(EMaterialDataId(11), rstl::ncrc_ptr< CGraphicsTextureToken >()) {}

CReflectionProbeManager::~CReflectionProbeManager() {}

TReflectionProbeHandle CReflectionProbeManager::RegisterReflectionProbe(CReflectionProbe& probe) {
  const int index = mProbes.size();
  rstl::reserve_by_doubling(mProbes, ulong(long(index)) + 1, 1);
  mProbes.push_back(&probe);
  return BuildReflectionProbeHandle(index);
}

TReflectionProbeHandle CReflectionProbeManager::BuildReflectionProbeHandle(ulong index) { return {uint(index)}; }

void CReflectionProbeManager::UnRegisterReflectionProbe(const TReflectionProbeHandle& handle) {
  const ulong index = ExtractReflectionProbeIndex(handle);
  for (auto it = mBlends.begin(); it != mBlends.end();) {
    if (it->mProbe == mProbes[index]) {
      it = mBlends.erase(it, it + 1);
    } else {
      ++it;
    }
  }
  mProbes[index] = nullptr;
  for (CReflectionProbeBlendMaterialInstanceData& material : mBlendMaterials) {
    material.ClearTextureReferences();
  }
}

ulong CReflectionProbeManager::ExtractReflectionProbeIndex(TReflectionProbeHandle handle) { return handle.mIndex; }

CReflectionProbeManager::SResolveResult
CReflectionProbeManager::ResolveReflectionProbe(CGraphicsDeviceContext& context, const CVector3f& position,
                                                EReflectionProbeBlendMode mode) {
  UpdateReflectionProbeBlendList(position);
  SResolveResult result;
  if (mBlends.empty()) {
    result = DefaultResolveResult();
  } else {
    switch (mode) {
    case kRPBM_First:
      result = ResolveResultFromProbe(*mBlends[0].mProbe);
      break;
    case kRPBM_Linear:
      result = LinearBlendReflectionProbes(context);
      break;
    }
  }
  return result;
}

void CReflectionProbeManager::UpdateReflectionProbeBlendList(const CVector3f& position) {
  // Those that still count.
  rstl::reserved_vector< SBlend, 4 > old;
  for (const SBlend& blend : mBlends) {
    if (blend.mProbe->IsReflectionProbeReady() && blend.mProbe->GetInfluenceBoundsPadded().PointInside(position)) {
      old.push_back(SBlend(blend.mProbe, 0.f));
    }
  }

  // The most important ones that are new.
  rstl::reserved_vector< SBlend, 4 > added;
  for (CReflectionProbe* probe : mProbes) {
    if (probe == nullptr || !probe->IsReflectionProbeReady() ||
        !probe->GetInfluenceBoundsPadded().PointInside(position)) {
      continue;
    }
    const auto known = rstl::find_if(old.begin(), old.end(), [&](const SBlend& blend) { return blend.mProbe == probe; });
    if (known != old.end()) {
      continue;
    }
    const int least = added.size() == added.capacity() ? added.back().mProbe->GetInfluencePriority() : -0x7fffffff - 1;
    if (probe->GetInfluencePriority() <= least) {
      continue;
    }
    if (added.size() == added.capacity()) {
      added.pop_back();
    }
    const auto at = rstl::lower_bound(added.begin(), added.end(), probe, [](const SBlend& blend, CReflectionProbe* key) {
      return blend.mProbe->GetInfluencePriority() > key->GetInfluencePriority();
    });
    added.insert(at, SBlend(probe, 0.f));
  }

  // Both in one list.
  mBlends.clear();
  auto it = old.begin();
  auto itAdded = added.begin();
  while (it != old.end() && itAdded != added.end() && mBlends.size() < mBlends.capacity()) {
    if (it->mProbe->GetInfluencePriority() >= itAdded->mProbe->GetInfluencePriority()) {
      mBlends.push_back(*it++);
    } else {
      mBlends.push_back(*itAdded++);
    }
  }
  while (it != old.end() && mBlends.size() < mBlends.capacity()) {
    mBlends.push_back(*it++);
  }
  while (itAdded != added.end() && mBlends.size() < mBlends.capacity()) {
    mBlends.push_back(*itAdded++);
  }

  // Each leaves a part for the next ones, unless the place is well inside it.
  float left = 1.f;
  for (SBlend& blend : mBlends) {
    if (blend.mProbe->GetInfluenceBounds().PointInside(position)) {
      blend.mWeight = left;
      break;
    }
    const float weight = blend.mProbe->CalculatePaddedInfluenceBlend(position);
    blend.mWeight = left * weight;
    left *= 1.f - weight;
  }
  mBlends.erase(rstl::remove_if(mBlends.begin(), mBlends.end(),
                                [](const SBlend& blend) { return __builtin_fabsf(blend.mWeight) < skSmallestWeight; }),
                mBlends.end());

  if (mBlends.size() > 1) {
    float intensity = 0.f;
    float min = 0.f;
    float max = 0.f;
    for (const SBlend& blend : mBlends) {
      intensity += blend.mWeight * blend.mProbe->GetProbeIntensity();
      min += blend.mWeight * blend.mProbe->GetProbeIntensityMin();
      max += blend.mWeight * blend.mProbe->GetProbeIntensityMax();
    }
    if (!(__builtin_fabsf(intensity) < skSmallestWeight)) {
      for (SBlend& blend : mBlends) {
        blend.mWeight = blend.mWeight * blend.mProbe->GetProbeIntensity() / intensity;
      }
    }
    mStats = SIntensityStats(intensity, min, max);
  } else if (!mBlends.empty()) {
    const CReflectionProbe& probe = *mBlends[0].mProbe;
    const float intensity = probe.GetProbeIntensity();
    const float min = probe.GetProbeIntensityMin();
    mStats = SIntensityStats(intensity, min, probe.GetProbeIntensityMax());
  }
}

CReflectionProbeManager::SResolveResult CReflectionProbeManager::ResolveResultFromProbe(CReflectionProbe& probe) {
  CMaterialTextureData* const cubeMap = probe.ReflectionCubeMapMtrlDataPtr();
  const float min = probe.GetProbeIntensityMin();
  const float max = probe.GetProbeIntensityMax();
  return SResolveResult(cubeMap, min, max, probe.GetProbeIntensity());
}

// Which of two formats keeps more; the others are the same.
static inline int FormatRank(ETextureFormat format) {
  switch (int(format)) {
  case 12:
    return 0;
  case 13:
    return 1;
  case 14:
    return 3;
  case 15:
    return 4;
  case 30:
    return 2;
  default:
    return -1;
  }
}

CReflectionProbeManager::SResolveResult
CReflectionProbeManager::LinearBlendReflectionProbes(CGraphicsDeviceContext& context) {
  if (mBlends.empty()) {
    return SResolveResult();
  }
  if (mBlends.size() == 1) {
    CReflectionProbe* const probe = mBlends[0].mProbe;
    return probe != nullptr ? ResolveResultFromProbe(*probe) : SResolveResult();
  }

  const CGraphicsState state = context.GetBoundState();
  uint width = 0x7fffffff;
  uint height = 0x7fffffff;
  ETextureFormat format = ETextureFormat(-1);
  for (const SBlend& blend : mBlends) {
    const CMaterialTextureData* const cubeMap = blend.mProbe->GetReflectionCubeMapMtrlDataPtr();
    const CGraphicsTextureToken& texture = *cubeMap->GetTexture();
    width = width < texture.GetWidth() ? width : texture.GetWidth();
    height = height < texture.GetHeight() ? height : texture.GetHeight();
    const ETextureFormat own = NTextureFormat::get_uncompressed_format(texture.GetFormat());
    if (format == ETextureFormat(-1) || (format != own && FormatRank(format) < FormatRank(own))) {
      format = own;
    }
  }

  const uchar mipCount = CGraphicsMath::CalcMipCount(width, height);
  if (!mBlendTexture || mBlendTexture->GetWidth() != width || mBlendTexture->GetHeight() != height ||
      mBlendTexture->GetMipLevelRange().mCount != mipCount) {
    mBlendTexture = CGraphicsUtil::BuildCubeTextureMipForRenderTarget(width, height, mipCount, format,
                                                                      ETextureFilter(1), ETextureWrap(0));
    mBlendCubeMap.SetTexture(mBlendTexture);
    mBlendFrameBuffers.clear();
    mBlendFrameBuffers.reserve(mBlendTexture->GetMipLevelRange().mCount);
    for (uint i = 0; i < mBlendTexture->GetMipLevelRange().mCount; ++i) {
      SBuildFrameBufferParams params(0);
      params.AttachTexture(SRenderTargetBuildParams::BuildTextureTarget(
          NTextureFormat::is_depth_format(mBlendTexture->GetFormat()) ? kTA_Depth : kTA_Color, mBlendTexture, uchar(i),
          0, mBlendTexture->GetDepthRange().mCount));
      mBlendFrameBuffers.push_back(CGraphicsUtil::BuildFrameBufferFromParams(params));
    }
    mBlendMaterials.resize(mipCount);
  }

  const float weight0 = mBlends.size() > 0 ? mBlends[0].mWeight : 0.f;
  const float weight1 = mBlends.size() > 1 ? mBlends[1].mWeight : 0.f;
  const float weight2 = mBlends.size() > 2 ? mBlends[2].mWeight : 0.f;
  const float weight3 = mBlends.size() > 3 ? mBlends[3].mWeight : 0.f;
  const float sum = weight3 + (weight2 + (weight0 + weight1));
  const CVector4f weights(weight0 / sum, weight1 / sum, weight2 / sum, weight3 / sum);

  BuildBlendMeshIfNeeded();
  CRender2D::BindState(context, EBlendMode(0));
  for (uint i = 0; i < mipCount; ++i) {
    const auto view = [&](int probe) -> rstl::ncrc_ptr< CGraphicsTextureToken >& {
      return mBlends[probe].mProbe->ResolveReflectionCubeMapMipTextureViewPtr(uchar(i));
    };
    int mode = 4;
    if (mBlends.size() < 4) {
      mode = mBlends.size() < 2 ? -1 : mBlends.size() == 2 ? NMaterialReflectionProbe::kRPSM_LinearBlend2 : NMaterialReflectionProbe::kRPSM_LinearBlend3;
    }
    const int oldMode = mBlendMaterials[i].GetShaderModeMtrlData().GetId() == EMaterialDataId(-1)
                            ? -1
                            : mBlendMaterials[i].GetShaderModeMtrlData().GetValue();
    bool same = false;
    switch (mode) {
    case NMaterialReflectionProbe::kRPSM_LinearBlend2:
      same = oldMode == NMaterialReflectionProbe::kRPSM_LinearBlend2 &&
             mBlendMaterials[i].GetSourceTexture0MtrlData().GetTexture() == view(0).get() &&
             mBlendMaterials[i].GetSourceTexture1MtrlData().GetTexture() == view(1).get();
      break;
    case NMaterialReflectionProbe::kRPSM_LinearBlend3:
      same = oldMode == NMaterialReflectionProbe::kRPSM_LinearBlend3 &&
             mBlendMaterials[i].GetSourceTexture0MtrlData().GetTexture() == view(0).get() &&
             mBlendMaterials[i].GetSourceTexture1MtrlData().GetTexture() == view(1).get() &&
             mBlendMaterials[i].GetSourceTexture2MtrlData().GetTexture() == view(2).get();
      break;
    case NMaterialReflectionProbe::kRPSM_LinearBlend4:
      same = oldMode == NMaterialReflectionProbe::kRPSM_LinearBlend4 &&
             mBlendMaterials[i].GetSourceTexture0MtrlData().GetTexture() == view(0).get() &&
             mBlendMaterials[i].GetSourceTexture1MtrlData().GetTexture() == view(1).get() &&
             mBlendMaterials[i].GetSourceTexture2MtrlData().GetTexture() == view(2).get() &&
             mBlendMaterials[i].GetSourceTexture3MtrlData().GetTexture() == view(3).get();
      break;
    default:
      break;
    }

    if (same) {
      CMaterialColorData& params = mBlendMaterials[i].BlendParamsMtrlData();
      params.Color() = CColor4f::FromVector4f(weights);
    } else {
      switch (mode) {
      case NMaterialReflectionProbe::kRPSM_LinearBlend2: {
        const rstl::ncrc_ptr< CGraphicsTextureToken >& view0 = view(0);
        mBlendMaterials[i] = NMaterialReflectionProbe::make_linear_blend_instance(
            CVector2f(weights.GetX(), weights.GetY()), view0, view(1));
        break;
      }
      case NMaterialReflectionProbe::kRPSM_LinearBlend3: {
        const rstl::ncrc_ptr< CGraphicsTextureToken >& view0 = view(0);
        const rstl::ncrc_ptr< CGraphicsTextureToken >& view1 = view(1);
        mBlendMaterials[i] = NMaterialReflectionProbe::make_linear_blend_instance(
            CVector3f(weights.GetX(), weights.GetY(), weights.GetZ()), view0, view1, view(2));
        break;
      }
      case NMaterialReflectionProbe::kRPSM_LinearBlend4: {
        const rstl::ncrc_ptr< CGraphicsTextureToken >& view0 = view(0);
        const rstl::ncrc_ptr< CGraphicsTextureToken >& view1 = view(1);
        const rstl::ncrc_ptr< CGraphicsTextureToken >& view2 = view(2);
        mBlendMaterials[i] =
            NMaterialReflectionProbe::make_linear_blend_instance(weights, view0, view1, view2, view(3));
        break;
      }
      default:
        mBlendMaterials[i] = CReflectionProbeBlendMaterialInstanceData();
        break;
      }
    }
    context.BindFrameBuffer(*mBlendFrameBuffers[i]);
    CMaterialExec::DrawIndexedMesh(context, *mBlendVertices, *mBlendIndices, mBlendMaterials[i], EPrimitive(3), 0,
                                   mBlendIndices->GetIndexCount(), EMaterialTechnique(-1));
  }
  context.InsertBarrier(kBT_WaitFor1);
  context.UnBindFrameBuffer();
  context.BindExplicitState(state);
  return SResolveResult(&mBlendCubeMap, mStats.mMin, mStats.mMax, mStats.mIntensity);
}

CReflectionProbeManager::SResolveResult CReflectionProbeManager::DefaultResolveResult() {
  return SResolveResult(&DefaultProbeTexture(), 0.f, 1.f, 1.f);
}

CReflectionProbe* CReflectionProbeManager::GetClosestProbe(const CVector3f& position) const {
  float closest = FLT_MAX;
  CReflectionProbe* result = nullptr;
  for (CReflectionProbe* probe : mProbes) {
    if (probe == nullptr) {
      continue;
    }
    const float distance = (position - probe->GetCapturePosition()).MagSquared();
    if (distance < closest) {
      closest = distance;
      result = probe;
    }
  }
  return result;
}

CMaterialTextureRawData& CReflectionProbeManager::DefaultProbeTexture() {
  if (mDefaultCubeMap.GetTexture() == nullptr) {
    mDefaultCubeMap.SetTexture(CGraphicsUtilCache::Get()->GetBlackCubeMap());
  }
  return mDefaultCubeMap;
}

// A quad over the whole target for each face of the cube; the third texture coordinate is the face.
void CReflectionProbeManager::BuildBlendMeshIfNeeded() {
  if (mBlendVertices && mBlendIndices) {
    return;
  }
  CGraphicsStreamBuilder builder;
  for (uint i = 0; i < 6; ++i) {
    const float face = float(i);
    builder.StreamPosition(CVector3f(-1.f, 1.f, 0.f));
    builder.StreamTexCoord4f(CGraphicsStreamBuilder::kTCS_0, CVector4f(0.f, 1.f, face, 0.f));
    builder.StreamPosition(CVector3f(-1.f, -1.f, 0.f));
    builder.StreamTexCoord4f(CGraphicsStreamBuilder::kTCS_0, CVector4f(0.f, 0.f, face, 0.f));
    builder.StreamPosition(CVector3f(1.f, 1.f, 0.f));
    builder.StreamTexCoord4f(CGraphicsStreamBuilder::kTCS_0, CVector4f(1.f, 1.f, face, 0.f));
    builder.StreamPosition(CVector3f(1.f, -1.f, 0.f));
    builder.StreamTexCoord4f(CGraphicsStreamBuilder::kTCS_0, CVector4f(1.f, 0.f, face, 0.f));
    const uint first = 4 * i;
    builder.StreamIndex(first);
    builder.StreamIndex(first + 1);
    builder.StreamIndex(first + 2);
    builder.StreamIndex(first + 2);
    builder.StreamIndex(first + 1);
    builder.StreamIndex(first + 3);
  }
  mBlendVertices = builder.BuildVertexBuffer(EBufferType(0));
  mBlendIndices = builder.BuildIndexBuffer(EBufferType(0));
}

CReflectionProbeManager::SIntensityStats::SIntensityStats() : mIntensity(0.f), mMin(0.f), mMax(0.f) {}

CReflectionProbeManager::SIntensityStats::SIntensityStats(float intensity, float min, float max)
: mIntensity(intensity), mMin(min), mMax(max) {}
