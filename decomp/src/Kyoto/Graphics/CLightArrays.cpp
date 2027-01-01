#include "Kyoto/Graphics/CLightArrays.hpp"

#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CLight.hpp"
#include "Kyoto/Graphics/CLightGatherBin.hpp"
#include "Kyoto/Graphics/CLightSceneNode.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneLightCache.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "libm.h"
#include "rstl/algorithm.hpp"
#include "rstl/vector_grow.hpp"

CLightArrays::CLightArrays()
: mAllocator(0x10000)
, mLights(mAllocator)
, mPositionalLights(mAllocator)
, mPointLights(mAllocator)
, mSpotLights(mAllocator)
, mDirectionalLights(mAllocator)
, mPositionalQueryIndices(mAllocator) {}

CLightArrays::~CLightArrays() {}

bool CLightArrays::HasLights() const { return !mLights.empty(); }

rstl::memory_array< const int > CLightArrays::GetPositionalQueryIndices() const {
  return rstl::memory_array< const int >(mPositionalQueryIndices.data(),
                                         mPositionalQueryIndices.size());
}

CLightArrays::CLightNodes CLightArrays::GetLights() const {
  return CLightNodes(mLights.data(), mLights.size());
}

CLightArrays::CLightNodes CLightArrays::GetPositionalLights() const {
  return CLightNodes(mPositionalLights.data(), mPositionalLights.size());
}

CLightArrays::CLightNodes CLightArrays::GetPointLights() const {
  return CLightNodes(mPointLights.data(), mPointLights.size());
}

CLightArrays::CLightNodes CLightArrays::GetSpotLights() const {
  return CLightNodes(mSpotLights.data(), mSpotLights.size());
}

CLightArrays::CLightNodes CLightArrays::GetDirectionalLights() const {
  return CLightNodes(mDirectionalLights.data(), mDirectionalLights.size());
}

void CLightArrays::ReserveLights(int count) {
  mLights.reserve(ulong(count));
  mPositionalLights.reserve(ulong(count));
  mPointLights.reserve(ulong(count));
  mSpotLights.reserve(ulong(count));
  mDirectionalLights.reserve(ulong(count));
  mPositionalQueryIndices.reserve(ulong(count));
}

void CLightArrays::InsertSpotLight(const CLightSceneNode& light) {
  mLights.push_back(&light);
  mPositionalLights.push_back(&light);
  mSpotLights.push_back(&light);
}

void CLightArrays::InsertPointLight(const CLightSceneNode& light) {
  mLights.push_back(&light);
  mPositionalLights.push_back(&light);
  mPointLights.push_back(&light);
}

void CLightArrays::InsertDirectionalLight(const CLightSceneNode& light) {
  mLights.push_back(&light);
  mDirectionalLights.push_back(&light);
}

void CLightArrays::InsertSpotQuery(const CLightSceneNode&, int index) {
  mPositionalQueryIndices.push_back(index);
}

void CLightArrays::InsertPointQuery(const CLightSceneNode&, int index) {
  mPositionalQueryIndices.push_back(index);
}

void CLightArrays::Append(const CLightArrays& other) {
  mPositionalQueryIndices.insert_into(mPositionalQueryIndices.end(),
                                      ulong(other.mPositionalQueryIndices.size()),
                                      other.mPositionalQueryIndices.begin());
  mLights.insert_into(mLights.end(), ulong(other.mLights.size()), other.mLights.begin());
  mPositionalLights.insert_into(mPositionalLights.end(), ulong(other.mPositionalLights.size()),
                                other.mPositionalLights.begin());
  mPointLights.insert_into(mPointLights.end(), ulong(other.mPointLights.size()),
                           other.mPointLights.begin());
  mSpotLights.insert_into(mSpotLights.end(), ulong(other.mSpotLights.size()),
                          other.mSpotLights.begin());
  mDirectionalLights.insert_into(mDirectionalLights.end(), ulong(other.mDirectionalLights.size()),
                                 other.mDirectionalLights.begin());
}

// The last one takes the place of the one that goes.
inline void CLightArrays::RemoveNode(CNodeVector& nodes, const CLightSceneNode* light) {
  const CNodeVector::iterator it = rstl::remove(nodes.begin(), nodes.end(), light);
  if (it != nodes.end()) {
    *it = nodes.back();
    nodes.pop_back();
  }
}

void CLightArrays::RemoveSpotLight(const CLightSceneNode& light) {
  RemoveNode(mLights, &light);
  RemoveNode(mPositionalLights, &light);
  RemoveNode(mSpotLights, &light);
}

void CLightArrays::RemovePointLight(const CLightSceneNode& light) {
  RemoveNode(mLights, &light);
  RemoveNode(mPositionalLights, &light);
  RemoveNode(mPointLights, &light);
}

void CLightArrays::RemoveDirectionalLight(const CLightSceneNode& light) {
  RemoveNode(mLights, &light);
  RemoveNode(mDirectionalLights, &light);
}

rstl::vector< const CLightSceneNode* > CLightArrays::ReleaseLights(int maxCount) {
  rstl::vector< const CLightSceneNode* > released;
  released.reserve(mLights.size());
  for (CNodeVector::iterator it = mLights.begin(); it != mLights.end();) {
    const CLightSceneNode* const light = *it;
    if (light->HasLuma2Attenuation()) {
      ++it;
      continue;
    }
    RemoveNode(mPositionalLights, light);
    RemoveNode(mPointLights, light);
    RemoveNode(mSpotLights, light);
    RemoveNode(mDirectionalLights, light);
    if (it != mLights.end()) {
      *it = mLights.back();
      mLights.pop_back();
    }
    released.push_back(light);
    if (released.size() >= maxCount) {
      break;
    }
  }
  return released;
}

rstl::vector< const CLightSceneNode* > CLightArrays::ReleasePositionalLights(int maxCount) {
  rstl::vector< const CLightSceneNode* > released;
  released.reserve(mPositionalLights.size());
  for (CNodeVector::iterator it = mPositionalLights.begin(); it != mPositionalLights.end();) {
    const CLightSceneNode* const light = *it;
    if (light->HasLuma2Attenuation()) {
      ++it;
      continue;
    }
    RemoveNode(mLights, light);
    RemoveNode(mPointLights, light);
    RemoveNode(mSpotLights, light);
    if (it != mPositionalLights.end()) {
      *it = mPositionalLights.back();
      mPositionalLights.pop_back();
    }
    released.push_back(light);
    if (released.size() >= maxCount) {
      break;
    }
  }
  return released;
}

void CLightArrays::Clear() {
  mPositionalQueryIndices.clear();
  mLights.clear();
  mPositionalLights.clear();
  mPointLights.clear();
  mSpotLights.clear();
  mDirectionalLights.clear();
}

static const CColor4f skNoLight(0.0f, 0.0f, 0.0f, 1.0f);

CLightGatherBin::CLightGatherBin() {}

static inline bool HasNoEffect(const CLight& light) {
  if (close_enough(light.GetScaledColor(), skNoLight, 0.00001f)) {
    return true;
  }
  return (light.GetType() | 2) != 2 && light.GetDistanceAttn().mType != 0 &&
         __builtin_fabsf(light.GetInfluenceRadius()) < 0.00001f;
}

// By the newest count there is; true until there is one.
static bool WasLightVisible(CGraphicsDeviceContext& context, rstl::vector< SLightQueryResult >& results,
                            SLightQueryResult::TNodeId id) {
  SLightQueryResult* result = nullptr;
  for (SLightQueryResult& item : results) {
    if (item.mId == id) {
      result = &item;
      break;
    }
  }
  if (result == nullptr) {
    rstl::make_room(results);
    results.push_back(SLightQueryResult(id));
    result = &results.back();
  }
  for (long i = long(result->mQueries.size()) - 1; i >= 0; --i) {
    CGraphicsOcclusionQueryToken& query = *result->mQueries[i];
    if (query.IsComplete(context)) {
      const bool visible = query.GetPixelCount() != 0;
      result->mQueries.erase(result->mQueries.begin(), result->mQueries.begin() + i + 1);
      return visible;
    }
  }
  return true;
}

void CLightGatherBin::FilterLights(const CScene& scene, CGraphicsDeviceContext& context, const CSceneRenderContext&,
                                   const CCameraSceneNode& camera, rstl::vector< SLightQueryResult >& queries,
                                   ELightGatherBinFilter filter) {
  const rstl::vector< rstl::rc_ptr< CLightSceneNode > >& nodes = scene.GetLightCache().GetLightingSet().GetLights();
  mLights.ReserveLights(nodes.size());
  mGoboLights.ReserveLights(nodes.size());
  mShadowMapLights.ReserveLights(nodes.size());
  const CVector3f eye = camera.GetCameraToWorld().GetColumn(3);
  for (SLightQueryResult& item : queries) {
    const CLightSceneNode* node = scene.GetLightNodeById(item.mId);
    if (node != nullptr && !node->IsActive()) {
      item.mQueries.clear();
    }
  }
  const int count = nodes.size();
  for (int i = 0; i < count; ++i) {
    const CLightSceneNode& node = *nodes[i];
    if (filter != kLGF_All && node.IsBaked() != (filter == kLGF_Baked)) {
      continue;
    }
    const CLight& light = node.GetLight();
    CLightArrays& lights =
        node.HasShadowMap() ? mShadowMapLights : (node.GetGoboTexture() != nullptr ? mGoboLights : mLights);
    switch (light.GetType()) {
    case kLT_Point:
      if (!HasNoEffect(light) && camera.GetFrustum().SphereInFrustumPlanes(light.GetInfluenceSphere())) {
        bool insert = WasLightVisible(context, queries, node.GetId());
        if (!insert) {
          // Around the camera, the sphere that is drawn for the count can't be seen.
          const CSphere& sphere = light.GetInfluenceSphere();
          const float reach = camera.GetProjectionState().mNear + 1.0f + sphere.GetRadius() * 1.2584085f;
          insert = (sphere.GetCenter() - eye).MagSquared() <= reach * reach;
        }
        if (insert) {
          lights.InsertPointLight(node);
        }
        lights.InsertPointQuery(node, i);
      }
      break;
    case kLT_Directional:
      if (!HasNoEffect(light)) {
        lights.InsertDirectionalLight(node);
      }
      break;
    case kLT_Spot:
      if (!HasNoEffect(light) && camera.GetFrustum().BoxInFrustumPlanes(light.GetInfluenceBounds())) {
        bool insert = WasLightVisible(context, queries, node.GetId());
        if (!insert) {
          const float margin = camera.GetProjectionState().mNear + 1.0f;
          const float angle = float(atan(double(tanf(light.GetAngleAttn().mOuter.AsRadians()) * 1.0823922f)));
          const CVector3f toEye = eye - (light.GetPosition() - light.GetDirection() * margin);
          if (CVector3f::IsAngleBetweenLessThanUsingCos(light.GetDirection(), toEye, CMath::FastCosR(angle))) {
            const float distance = CVector3f::Dot(toEye, light.GetDirection());
            insert = distance < margin + (margin + light.GetInfluenceRadius());
          }
        }
        if (insert) {
          lights.InsertSpotLight(node);
        }
        lights.InsertSpotQuery(node, i);
      }
      break;
    default:
      break;
    }
  }
}

bool CLightGatherBin::HasPositionalLightQueries() const {
  return mLights.GetPositionalQueryIndices().size() != 0 || mGoboLights.GetPositionalQueryIndices().size() != 0 ||
         mShadowMapLights.GetPositionalQueryIndices().size() != 0;
}
