#include "Kyoto/Graphics/CSkinnedModelSurfaceDataMPT.hpp"

#include "Kyoto/Animation/CAnimRenderData.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Graphics/CModelCustomDataMPT.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "rstl/algorithm.hpp"

namespace NModelSurfaceDataMPT {
uint sRandomSeed = 0;

int get_max_triangles_per_set() { return 32; }

int get_max_triangle_sets() { return 8; }

void generate_probabilities_for_triangle_set(rstl::vector< float >& probabilities) {
  probabilities.clear();
  probabilities.reserve(32);
  CRandom16 random(sRandomSeed);
  for (int i = 0; i < 32; ++i) {
    probabilities.push_back(random.Float());
  }
  sRandomSeed = random.GetSeed();
}

CVector3f generate_random_barycentric_coordinate(CRandom16& random) {
  const float a = random.Float();
  const float b = random.Float() * (1.f - a);
  return CVector3f(a, b, 1.f - a - b);
}

CVector3f get_centroid_barycentric_coordinate() { return CVector3f(1.f / 3.f, 1.f / 3.f, 1.f / 3.f); }
} // namespace NModelSurfaceDataMPT

static CVector3f MoveWithBones(const CVector3f& position, const CVector4f& weights, const CVector4i& bones,
                               const CAnimRenderDataRef& renderData) {
  CVector3f result = CVector3f::skZeroVector;
  if (weights.GetX() > 0.f) {
    result += weights.GetX() * (renderData->GetBones()[bones.GetX()] * position);
  }
  if (weights.GetY() > 0.f) {
    result += weights.GetY() * (renderData->GetBones()[bones.GetY()] * position);
  }
  if (weights.GetZ() > 0.f) {
    result += weights.GetZ() * (renderData->GetBones()[bones.GetZ()] * position);
  }
  if (weights.GetW() > 0.f) {
    result += weights.GetW() * (renderData->GetBones()[bones.GetW()] * position);
  }
  return result;
}

CModelSurfaceDataTriangleSetMPT::CModelSurfaceDataTriangleSetMPT() {
  const int triangles = NModelSurfaceDataMPT::get_max_triangles_per_set();
  const int vertices = triangles * 3;
  mNormals.reserve(triangles);
  mPositions.reserve(vertices);
  mWeights.reserve(vertices);
  mBones.reserve(vertices);
}

CModelSurfaceDataTriangleSetMPT::~CModelSurfaceDataTriangleSetMPT() {}

void CModelSurfaceDataTriangleSetMPT::AddTriangle(const CVector3f& position1, const CVector3f& position2,
                                                  const CVector3f& position3, const CVector3f& weights1,
                                                  const CVector3f& weights2, const CVector3f& weights3,
                                                  const CVector4i& bones1, const CVector4i& bones2,
                                                  const CVector4i& bones3) {
  mNormals.push_back(CVector3f::Cross(position2 - position1, position3 - position1).AsNormalized());
  mPositions.push_back(position1);
  mPositions.push_back(position2);
  mPositions.push_back(position3);
  // The vertices don't have the fourth.
  mWeights.push_back(CVector4f(weights1.GetX(), weights1.GetY(), weights1.GetZ(),
                               1.f - weights1.GetX() - weights1.GetY() - weights1.GetZ()));
  mWeights.push_back(CVector4f(weights2.GetX(), weights2.GetY(), weights2.GetZ(),
                               1.f - weights2.GetX() - weights2.GetY() - weights2.GetZ()));
  mWeights.push_back(CVector4f(weights3.GetX(), weights3.GetY(), weights3.GetZ(),
                               1.f - weights3.GetX() - weights3.GetY() - weights3.GetZ()));
  mBones.push_back(bones1);
  mBones.push_back(bones2);
  mBones.push_back(bones3);
}

void CModelSurfaceDataTriangleSetMPT::Clear() {
  mNormals.clear();
  mPositions.clear();
  mWeights.clear();
  mBones.clear();
}

int CModelSurfaceDataTriangleSetMPT::GetTriangleCount() const { return mNormals.size(); }

bool CModelSurfaceDataTriangleSetMPT::IsValid() const { return mNormals.size() == mNormals.capacity(); }

CVector3f CModelSurfaceDataTriangleSetMPT::GetAnimatedNormal(int triangle,
                                                             const CAnimRenderDataRef& renderData) const {
  const CVector3f normal = mNormals[triangle];
  CVector3f result = CVector3f::skZeroVector;
  const CVector4f& weights = mWeights[triangle * 3];
  const CVector4i& bones = mBones[triangle * 3];
  if (weights.GetX() > 0.f) {
    result += weights.GetX() * (renderData->GetBones()[bones.GetX()].BuildMatrix3f() * normal);
  }
  if (weights.GetY() > 0.f) {
    result += weights.GetY() * (renderData->GetBones()[bones.GetY()].BuildMatrix3f() * normal);
  }
  if (weights.GetZ() > 0.f) {
    result += weights.GetZ() * (renderData->GetBones()[bones.GetZ()].BuildMatrix3f() * normal);
  }
  if (weights.GetW() > 0.f) {
    result += weights.GetW() * (renderData->GetBones()[bones.GetW()].BuildMatrix3f() * normal);
  }
  return result.AsNormalized();
}

CVector3f CModelSurfaceDataTriangleSetMPT::GetAnimatedVertexPosition(int triangle, int vertex,
                                                                     const CAnimRenderDataRef& renderData) const {
  const int index = WrapTriangle(triangle) * 3 + vertex;
  return MoveWithBones(mPositions[index], mWeights[index], mBones[index], renderData);
}

CVector3f CModelSurfaceDataTriangleSetMPT::GetAnimatedCentroidPosition(int triangle,
                                                                       const CAnimRenderDataRef& renderData) const {
  const int wrapped = WrapTriangle(triangle);
  const CVector3f a = GetAnimatedVertexPosition(wrapped, 0, renderData);
  const CVector3f b = GetAnimatedVertexPosition(wrapped, 1, renderData);
  const CVector3f c = GetAnimatedVertexPosition(wrapped, 2, renderData);
  return CMath::BaryToWorld(a, b, c, NModelSurfaceDataMPT::get_centroid_barycentric_coordinate());
}

CVector3f CModelSurfaceDataTriangleSetMPT::GetAnimatedSurfacePosition(int triangle, CRandom16& random,
                                                                      const CAnimRenderDataRef& renderData) const {
  const int wrapped = WrapTriangle(triangle);
  const CVector3f a = GetAnimatedVertexPosition(wrapped, 0, renderData);
  const CVector3f b = GetAnimatedVertexPosition(wrapped, 1, renderData);
  const CVector3f c = GetAnimatedVertexPosition(wrapped, 2, renderData);
  return CMath::BaryToWorld(a, b, c, NModelSurfaceDataMPT::generate_random_barycentric_coordinate(random));
}

SModelSurfaceSampleMPT CModelSurfaceDataTriangleSetMPT::GetAnimatedSurfaceSample(int triangle, CRandom16& random,
                                                                                 const CAnimRenderDataRef& renderData,
                                                                                 const CTransform4f& xf) const {
  SModelSurfaceSampleMPT sample;
  const int wrapped = WrapTriangle(triangle);
  const CVector3f a = GetAnimatedVertexPosition(wrapped, 0, renderData);
  const CVector3f b = GetAnimatedVertexPosition(wrapped, 1, renderData);
  const CVector3f c = GetAnimatedVertexPosition(wrapped, 2, renderData);
  sample.mNormal = xf.BuildMatrix3f() * CVector3f::Cross(b - a, c - a);
  sample.mPosition =
      xf * CMath::BaryToWorld(a, b, c, NModelSurfaceDataMPT::generate_random_barycentric_coordinate(random));
  return sample;
}

void CModelSurfaceDataTriangleSetMPT::GetSurfaceData(int triangle, SModelSurfaceDataMPT& data) {
  const int index = WrapTriangle(triangle) * 3;
  data.mWeights[0] = mWeights[index];
  data.mWeights[1] = mWeights[index + 1];
  data.mWeights[2] = mWeights[index + 2];
  data.mBones[0] = mBones[index];
  data.mBones[1] = mBones[index + 1];
  data.mBones[2] = mBones[index + 2];
  data.mPositions[0] = mPositions[index];
  data.mPositions[1] = mPositions[index + 1];
  data.mPositions[2] = mPositions[index + 2];
}

CSkinnedModelSurfaceDataMPT::CSkinnedModelSurfaceDataMPT(const rstl::rc_ptr< CModelSurfaceMetaDataMPT >& metaData)
: mMetaData(metaData), mGenerationState(NModelSurfaceDataMPT::kGS_Off), mState(kS_Filling), mSet(0), mTriangle(0) {
  mSets.reserve(NModelSurfaceDataMPT::get_max_triangle_sets());
  for (int i = 0; i < NModelSurfaceDataMPT::get_max_triangle_sets(); ++i) {
    mSets.push_back(rstl::make_ncrc_ptr< CModelSurfaceDataTriangleSetMPT >());
  }
}

CSkinnedModelSurfaceDataMPT::~CSkinnedModelSurfaceDataMPT() {}

const rstl::rc_ptr< CModelSurfaceMetaDataMPT >& CSkinnedModelSurfaceDataMPT::GetMetaData() const { return mMetaData; }

bool CSkinnedModelSurfaceDataMPT::IsReady() const { return mState == kS_Ready; }

bool CSkinnedModelSurfaceDataMPT::ShouldGenerateQueryData() const {
  return mGenerationState == NModelSurfaceDataMPT::kGS_On;
}

void CSkinnedModelSurfaceDataMPT::SwapTriangleSets(TTriangleSet& set) {
  if (mState == kS_Ready) {
    // The one that was used up last.
    rstl::swap(mSets[(mSet == 0 ? mSets.size() : mSet) - 1], set);
  } else if (mState == kS_Filling) {
    rstl::swap(mSets[mSet], set);
    mSet = (mSet + 1) % mSets.size();
    for (const TTriangleSet& other : mSets) {
      if (other.get() == nullptr || !other->IsValid()) {
        return;
      }
    }
    mState = kS_Ready;
  }
}

void CSkinnedModelSurfaceDataMPT::SetGenerationState(NModelSurfaceDataMPT::EGenerationState state) {
  mGenerationState = state;
}

inline void CSkinnedModelSurfaceDataMPT::NextTriangle() {
  mSet = (mSet + 1) % mSets.size();
  mTriangle = 0;
}

CVector3f CSkinnedModelSurfaceDataMPT::GetNextTriangleCentroidLocalSpace(const CAnimRenderDataRef& renderData) {
  const TTriangleSet& set = mSets[mSet];
  const CVector3f result = set->GetAnimatedCentroidPosition(mTriangle++, renderData);
  if (mTriangle >= set->GetTriangleCount()) {
    NextTriangle();
  }
  return result;
}

CVector3f CSkinnedModelSurfaceDataMPT::GetNextTriangleCentroidWorldSpace(const CAnimRenderDataRef& renderData,
                                                                         const CTransform4f& xf) {
  return xf * GetNextTriangleCentroidLocalSpace(renderData);
}

CVector3f CSkinnedModelSurfaceDataMPT::GetNextVertexPositionLocalSpace(const CAnimRenderDataRef& renderData) {
  const TTriangleSet& set = mSets[mSet];
  const CVector3f result = set->GetAnimatedVertexPosition(mTriangle++, 0, renderData);
  if (mTriangle >= set->GetTriangleCount()) {
    NextTriangle();
  }
  return result;
}

CVector3f CSkinnedModelSurfaceDataMPT::GetNextVertexPositionWorldSpace(const CAnimRenderDataRef& renderData,
                                                                       const CTransform4f& xf) {
  return xf * GetNextVertexPositionLocalSpace(renderData);
}

void CSkinnedModelSurfaceDataMPT::GetNextSurfaceSample(CRandom16& random, const CAnimRenderDataRef& renderData,
                                                       const CTransform4f& xf, SModelSurfaceSampleMPT& sample) {
  const TTriangleSet& set = mSets[mSet];
  sample = set->GetAnimatedSurfaceSample(mTriangle++, random, renderData, xf);
  if (mTriangle >= set->GetTriangleCount()) {
    NextTriangle();
  }
}

bool CSkinnedModelSurfaceDataMPT::GetNextSurfaceSampleTowardDirection(int tries, const CUnitVector3f& dir,
                                                                      float minDot, CRandom16& random,
                                                                      const CAnimRenderDataRef& renderData,
                                                                      const CTransform4f& xf,
                                                                      SModelSurfaceSampleMPT& sample) {
  bool found = false;
  for (int i = 0; i < tries && !found; ++i) {
    const TTriangleSet& set = mSets[mSet];
    const float dot = CVector3f::Dot(dir, xf.Rotate(set->GetAnimatedNormal(mTriangle, renderData)));
    if (dot >= minDot && dot <= 1.f) {
      sample = set->GetAnimatedSurfaceSample(mTriangle, random, renderData, xf);
      found = true;
    }
    ++mTriangle;
    if (mTriangle >= set->GetTriangleCount()) {
      NextTriangle();
    }
  }
  return found;
}

void CSkinnedModelSurfaceDataMPT::GetNextSurfaceData(SModelSurfaceDataMPT& data) {
  const TTriangleSet& set = mSets[mSet];
  set->GetSurfaceData(mTriangle++, data);
  if (mTriangle >= set->GetTriangleCount()) {
    NextTriangle();
  }
}

bool CSkinnedModelSurfaceDataMPT::GetNextSurfaceDataTowardDirection(int tries, const CUnitVector3f& dir, float minDot,
                                                                    const CAnimRenderDataRef& renderData,
                                                                    const CTransform4f& xf,
                                                                    SModelSurfaceDataMPT& data) {
  bool found = false;
  for (int i = 0; i < tries && !found; ++i) {
    const TTriangleSet& set = mSets[mSet];
    const float dot = CVector3f::Dot(dir, xf.Rotate(set->GetAnimatedNormal(mTriangle, renderData)));
    if (dot >= minDot && dot <= 1.f) {
      set->GetSurfaceData(mTriangle, data);
      found = true;
    }
    ++mTriangle;
    if (mTriangle >= set->GetTriangleCount()) {
      NextTriangle();
    }
  }
  return found;
}

void CSkinnedModelSurfaceDataMPT::GetAnimatedSurfaceSample(const SModelSurfaceDataMPT& data, CRandom16& random,
                                                           const CAnimRenderDataRef& renderData,
                                                           SModelSurfaceSampleMPT& sample) {
  const CVector3f a = MoveWithBones(data.mPositions[0], data.mWeights[0], data.mBones[0], renderData);
  const CVector3f b = MoveWithBones(data.mPositions[1], data.mWeights[1], data.mBones[1], renderData);
  const CVector3f c = MoveWithBones(data.mPositions[2], data.mWeights[2], data.mBones[2], renderData);
  sample.mNormal = CVector3f::Cross(b - a, c - a);
  sample.mPosition =
      CMath::BaryToWorld(a, b, c, NModelSurfaceDataMPT::generate_random_barycentric_coordinate(random));
}
