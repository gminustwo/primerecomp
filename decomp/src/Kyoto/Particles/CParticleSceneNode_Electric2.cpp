#include "Kyoto/Particles/CParticleSceneNode.hpp"

#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/SinCos.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp" // for the checker: whose node it is
#include "Kyoto/Particles/CParticleStaticRenderState.hpp"
#include "Kyoto/Particles/NParticleSceneNode.hpp"
#include "Kyoto/Particles/SElectric2RenderData.hpp"
#include "Kyoto/Streams/CDataStreamer.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserved_vector.hpp"

typedef CParticleStaticRenderState TStatic;

namespace {
enum EPlace { kP_First, kP_Between, kP_Second };

// A piece of one side of a bolt: two corners at each of two nodes. The first two corners belong to the first node.
struct SElectric2Vertex {
  typedef void (CParticleSceneNode::*TWrite)(CDataStreamer&, const SElectric2RenderData&, const SElectric2Vertex&, uint,
                                             float) const;
  typedef void (*TGatherIntensity)(SElectric2Vertex& vertex, const SElectric2RenderData& data, int bolt, int node);

  int x0_; // nobody sets it
  float mU[2];
  CTransform4f mDiffuse;
  CVector3f mPoints[4];
  float mV[4];
  CColor4f16 mColor[2];
  float mIntensity[2];
  float mOne[2];
  rstl::reserved_vector< CVector4f, 4 > mInstancing[2];
  rstl::reserved_vector< CVector4f, 3 > mTransforms[2];
  TWrite mWriteFirst;
  TWrite mWriteSecond;
  TGatherIntensity mGatherIntensity;
};

void set_intensity(SElectric2Vertex& vertex, float first, float second) {
  vertex.mIntensity[0] = first;
  vertex.mIntensity[1] = second;
  vertex.mOne[0] = 1.f;
  vertex.mOne[1] = 1.f;
}

const float* intensities_of(const SElectric2RenderData& data) {
  return reinterpret_cast< const float* >(data.mVarData[0]);
}

void gather_system_intensity(SElectric2Vertex& vertex, const SElectric2RenderData& data, int, int) {
  const float intensity = intensities_of(data)[0];
  set_intensity(vertex, intensity, intensity);
}

void gather_bolt_intensity(SElectric2Vertex& vertex, const SElectric2RenderData& data, int bolt, int) {
  const float intensity = intensities_of(data)[bolt];
  set_intensity(vertex, intensity, intensity);
}

void gather_node_intensity(SElectric2Vertex& vertex, const SElectric2RenderData& data, int, int node) {
  const float* const intensities = intensities_of(data) + node;
  set_intensity(vertex, intensities[0], intensities[1]);
}

void gather_no_intensity(SElectric2Vertex& vertex, const SElectric2RenderData&, int, int) {
  set_intensity(vertex, 1.f, 1.f);
}
} // namespace

// The corners where the pieces between a node's two sides begin and end, by the node.
static const uint skCorners[2][2] = {{0, 1}, {3, 2}};

template < int kPlace, typename TVertex >
static inline CVector3f point_at(const TVertex& vertex, const uint (&corners)[2], float t) {
  if (kPlace == kP_Between) {
    return CVector3f::Lerp(vertex.mPoints[corners[0]], vertex.mPoints[corners[1]], t);
  }
  return vertex.mPoints[corners[kPlace == kP_First ? 0 : 1]];
}

template < int kPlace, typename TVertex >
static inline float v_at(const TVertex& vertex, const uint (&corners)[2], float t) {
  if (kPlace == kP_Between) {
    const float from = vertex.mV[corners[0]];
    return from + (vertex.mV[corners[1]] - from) * t;
  }
  return vertex.mV[corners[kPlace == kP_First ? 0 : 1]];
}

template < int kPlace, typename TVertex >
void CParticleSceneNode::WriteElectric2Custom(CDataStreamer& out, const SElectric2RenderData&, const TVertex& vertex,
                                              uint which, float t) const {
  const SParticleStaticCustomMaterialData& slots = *GetStaticState().GetCustomMaterialData();
  const int node = which > 1 ? 1 : 0;
  const uint(&corners)[2] = skCorners[node];
  out.Put(point_at< kPlace >(vertex, corners, t));
  out.Put(vertex.mU[node]);
  out.Put(v_at< kPlace >(vertex, corners, t));
  if (slots.mTextureTransformSlotCount != 0) {
    const uint size = uint(slots.mTextureTransformSlotCount) * 16;
    CBasics::FastMemCopy(out.GetCursor(), vertex.mTransforms[node].data(), size);
    out.Skip(size);
  }
  out.Put(1.f);
  out.Put(1.f);
  out.Put(vertex.mIntensity[node]);
  out.Put(vertex.mOne[node]);
  out.Put(vertex.mColor[node]);
  if (slots.mInstancingSlotCount != 0) {
    const uint size = uint(slots.mInstancingSlotCount) * 16;
    CBasics::FastMemCopy(out.GetCursor(), vertex.mInstancing[node].data(), size);
    out.Skip(size);
  }
}

template < int kPlace, typename TVertex >
void CParticleSceneNode::WriteElectric2(CDataStreamer& out, const SElectric2RenderData& data, const TVertex& vertex,
                                        uint which, float t) const {
  const int node = which > 1 ? 1 : 0;
  const uint(&corners)[2] = skCorners[node];
  out.Put(point_at< kPlace >(vertex, corners, t));
  if (mDescription->HasDiffuseTexture()) {
    float u = vertex.mU[node];
    float v = v_at< kPlace >(vertex, corners, t);
    if (data.mTextureTransform.mValid) {
      const CVector3f moved = vertex.mDiffuse * CVector3f(u, v, 0.f);
      u = moved.GetX();
      v = moved.GetY();
    }
    out.Put(u);
    out.Put(v);
  }
  out.Put(vertex.mColor[node]);
  out.Put(vertex.mIntensity[node]);
  out.Put(vertex.mOne[node]);
}

// The corners of a bolt's cross section at a node.
static inline void find_ring(const SElectric2NodeData& node, int sides, CVector3f* points) {
  for (int side = 0; side < sides; ++side) {
    const float degrees = 360.f / float(sides) * float(side);
    const float angle = WrapAngleF(degrees * (3.1415927f / 180.f));
    const float sine = RoughSinF(angle);
    const float cosine = RoughCosF(angle);
    const float radius = degrees <= 180.f && degrees > 0.f ? node.mLeftRadius : node.mRightRadius;
    const CVector3f point = CVector3f(radius * cosine, sine * radius, 0.f) * node.mRadiusScale;
    points[side] = node.mTranslation + node.mOrientation.Transform(point);
  }
}

template < typename TVertex >
__attribute__((noinline, used)) void CParticleSceneNode::WriteElectric2Bolt(
    const SUpdateRenderDataContext& context, const rstl::single_ptr< SElectric2RenderData >& electric,
    const rstl::vector< SElectric2NodeData >& nodes, int sides, int bolt, int firstNode, CVector3f* const (&points)[2],
    float minU, float stepU, int textureSpan, const float* sideV, TVertex& vertex, CDataStreamer& out) const {
  const int pieces = sides > 2 ? sides : 1;
  const bool hasTexture = GetStaticState().HasCustomMaterial() || GetStaticState().GetDiffuseTexture().valid();
  const float inverseExposure =
      NParticleSceneNode::resolve_inverse_exposure(*this, context.mRenderContext.mTonemapParams);
  for (int i = 0; i < nodes.size() - 1; ++i) {
    const SElectric2NodeData& from = nodes[i];
    const SElectric2NodeData& to = nodes[i + 1];
    if (!from.mActive || !to.mActive) {
      return;
    }
    find_ring(from, sides, points[0]);
    find_ring(to, sides, points[1]);

    if (hasTexture) {
      vertex.mU[0] = float(textureSpan > 0 ? i % textureSpan : i) * stepU + minU;
    }
    vertex.mU[1] = vertex.mU[0] + stepU;
    vertex.mColor[0] = from.mColor;
    vertex.mColor[1] = to.mColor;
    const int node = firstNode + i;
    if (GetStaticState().HasCustomMaterial()) {
      const SParticleStaticCustomMaterialData& slots = *GetStaticState().GetCustomMaterialData();
      const SParticleDynamicCustomMaterialData& values = *mState->mCustomMaterial;
      if (slots.mInstancingSlotCount != 0) {
        const int stride = slots.mInstancingSlotCount * 4;
        const float* const vars = values.mParticleVars.data();
        const CVector4f* const a = reinterpret_cast< const CVector4f* >(vars + stride * node);
        const CVector4f* const b = reinterpret_cast< const CVector4f* >(vars + stride * (node + 1));
        vertex.mInstancing[0].clear();
        vertex.mInstancing[1].clear();
        for (uint slot = 0; slot < uint(slots.mInstancingSlotCount); ++slot) {
          vertex.mInstancing[0].push_back(a[slot]);
          vertex.mInstancing[1].push_back(b[slot]);
        }
      }
      if (slots.mTextureTransformSlotCount != 0) {
        const int stride = slots.mTextureTransformSlotCount * 4;
        const CVector4f* const a = reinterpret_cast< const CVector4f* >(values.mTransforms.data() + stride * bolt);
        vertex.mTransforms[0].clear();
        vertex.mTransforms[1].clear();
        for (uint slot = 0; slot < uint(slots.mTextureTransformSlotCount); ++slot) {
          vertex.mTransforms[0].push_back(a[slot]);
          vertex.mTransforms[1].push_back(a[slot]);
        }
      }
    }
    vertex.mGatherIntensity(vertex, *electric, bolt, node);
    vertex.mIntensity[0] = inverseExposure * vertex.mIntensity[0];
    vertex.mIntensity[1] = inverseExposure * vertex.mIntensity[1];

    for (int side = 0; side < pieces; ++side) {
      const int next = side + 1 < sides ? side + 1 : 0;
      vertex.mPoints[0] = points[0][side];
      vertex.mPoints[1] = points[0][next];
      vertex.mPoints[2] = points[1][next];
      vertex.mPoints[3] = points[1][side];
      if (hasTexture) {
        vertex.mV[0] = sideV[side * 2 + 1];
        vertex.mV[1] = sideV[side * 2];
        vertex.mV[2] = sideV[side * 2];
        vertex.mV[3] = sideV[side * 2 + 1];
      } else {
        vertex.mV[0] = 0.f;
        vertex.mV[1] = 0.f;
        vertex.mV[2] = 0.f;
        vertex.mV[3] = 0.f;
      }
      const SElectric2RenderData& data = *electric;
      const int quads = mDescription->GetNumLengthwiseQuads();
      const float step = 1.f / float(quads);
      float begin = 0.f;
      float end = step;
      for (int quad = 0; quad < quads; ++quad) {
        (this->*vertex.mWriteFirst)(out, data, vertex, 0, begin);
        (this->*vertex.mWriteSecond)(out, data, vertex, 1, end);
        (this->*vertex.mWriteSecond)(out, data, vertex, 2, end);
        (this->*vertex.mWriteFirst)(out, data, vertex, 3, begin);
        begin = step + begin;
        end = step + end;
      }
    }
  }
}

void CParticleSceneNode::UpdateRenderData_Electric2(const SUpdateRenderDataContext& context) {
  const rstl::single_ptr< SElectric2RenderData >& electric = mState->mElectric2;
  if (electric.get() == nullptr || electric->mRunning.size() == 0) {
    return;
  }
  const int sides = electric->mSideCount;
  const int nodeCount = electric->mNodeCount;
  const CParticleStaticRenderState& state = GetStaticState();

  SElectric2Vertex vertex;
  const bool isWhole = mDescription->GetNumLengthwiseQuads() == 1;
  if (GetStaticState().HasCustomMaterial()) {
    vertex.mWriteFirst = isWhole ? &CParticleSceneNode::WriteElectric2Custom< kP_First, SElectric2Vertex >
                                 : &CParticleSceneNode::WriteElectric2Custom< kP_Between, SElectric2Vertex >;
  } else {
    vertex.mWriteFirst = isWhole ? &CParticleSceneNode::WriteElectric2< kP_First, SElectric2Vertex >
                                 : &CParticleSceneNode::WriteElectric2< kP_Between, SElectric2Vertex >;
  }
  if (GetStaticState().HasCustomMaterial()) {
    vertex.mWriteSecond = isWhole ? &CParticleSceneNode::WriteElectric2Custom< kP_Second, SElectric2Vertex >
                                  : &CParticleSceneNode::WriteElectric2Custom< kP_Between, SElectric2Vertex >;
  } else {
    vertex.mWriteSecond = isWhole ? &CParticleSceneNode::WriteElectric2< kP_Second, SElectric2Vertex >
                                  : &CParticleSceneNode::WriteElectric2< kP_Between, SElectric2Vertex >;
  }
  const SElectric2RenderData::TGather gather = electric->mGather[0];
  if (gather == &SElectric2RenderData::GatherSystemAddlVar) {
    vertex.mGatherIntensity = &gather_system_intensity;
  } else if (gather == &SElectric2RenderData::GatherParticleAddlVar) {
    vertex.mGatherIntensity = &gather_bolt_intensity;
  } else if (gather == &SElectric2RenderData::GatherSubParticleAddlVar) {
    vertex.mGatherIntensity = &gather_node_intensity;
  } else {
    vertex.mGatherIntensity = &gather_no_intensity;
  }
  if (electric->mTextureTransform.mValid) {
    electric->mTextureTransform.GetTransform(vertex.mDiffuse);
  }

  // Where on the picture each side and each node is.
  const float minU = electric->mUV.mMinX;
  const float maxU = electric->mUV.mMaxX;
  const float minV = electric->mUV.mMinY;
  const float maxV = electric->mUV.mMaxY;
  vertex.mU[0] = minU;
  vertex.mU[1] = maxU;
  bool hasTexture = state.GetDiffuseTexture().valid();
  if (GetStaticState().HasCustomMaterial()) {
    hasTexture = true;
  }
  const float width = maxU - minU;
  float stepU = width;
  int textureSpan = electric->mTextureSpan;
  float* sideV = nullptr;
  if (hasTexture) {
    if (textureSpan <= 0) {
      textureSpan = electric->mSegmentCount;
    }
    if (textureSpan > 0) {
      stepU = width / float(textureSpan);
    }
    sideV = static_cast< float* >(__builtin_alloca(long(sides * 2) * sizeof(float)));
    if (state.GetFlags().Has(TStatic::kF_Unknown12)) {
      const float step = 1.f / float(sides) * (maxV - minV);
      float v = minV;
      for (int i = 0; i < sides; ++i) {
        sideV[i * 2] = v;
        v = step + v;
        sideV[i * 2 + 1] = v;
      }
      sideV[sides * 2 - 2] = maxV - step;
      sideV[sides * 2 - 1] = maxV;
    } else {
      for (int i = 0; i < sides; ++i) {
        sideV[i * 2] = minV;
        sideV[i * 2 + 1] = maxV;
      }
    }
  }
  CVector3f* const points[2] = {
      static_cast< CVector3f* >(__builtin_alloca(long(sides) * sizeof(CVector3f))),
      static_cast< CVector3f* >(__builtin_alloca(long(sides) * sizeof(CVector3f))),
  };

  const int pieces = sides > 2 ? sides : 1;
  const int quads = mDescription->GetNumLengthwiseQuads() * electric->mSegmentCount * pieces;
  const uint indexCount = uint(quads) * 6;
  SetupVertexBuffer_Electric2();
  mDrawCount = indexCount;
  if (!UpdateContiguousRibbonIndexBuffer(context.mContext, uint(int(indexCount) / 6))) {
    return;
  }
  const uint size = uint(quads) * mInstanceStride * 4;
  const NParticleGfxMem::CScopedAlloc memory(context.mContext, &mVertices, size, 8);
  if (memory.GetData() == nullptr) {
    return;
  }
  CDataStreamer out;
  out.Reset(memory.GetData(), size);
  int firstNode = 0;
  int number = 0;
  for (const int* running = electric->mRunning.begin(); running != electric->mRunning.end(); ++running) {
    const SElectric2RenderData::SLightningBolt& bolt = *electric->mBolts[*running];
    float boltStepU = stepU;
    int boltSpan = textureSpan;
    if (hasTexture && electric->mTextureSpan <= 0) {
      boltSpan = bolt.mNodes.size() - 1;
      if (boltSpan > 0) {
        boltStepU = width / float(boltSpan);
      }
    }
    WriteElectric2Bolt(context, electric, bolt.mNodes, sides, number, firstNode, points, minU, boltStepU, boltSpan,
                       sideV, vertex, out);
    for (const auto& level : bolt.mBranches) {
      for (const auto& branch : level) {
        WriteElectric2Bolt(context, electric, branch, sides, number, firstNode, points, minU, stepU, textureSpan, sideV,
                           vertex, out);
      }
    }
    firstNode += nodeCount;
    ++number;
  }

  if (mDrawCount != 0) {
    mTransform = mState->GetCoords().BuildTransform();
    if (hasTexture && state.GetFlags().Has(TStatic::kF_DiffuseTextureIsArray) && mColorValue2 != nullptr) {
      mColorValue2->SetRed(electric->mDiffuseSlice);
    }
  }
}

void CParticleSceneNode::SetupVertexBuffer_Electric2() {
  if (mVertexInputMapping == -1) {
    CGraphicsVertexComponentCollector components(0);
    if (GetStaticState().HasCustomMaterial()) {
      SetupVertexComponents_Electric2Custom(components);
    } else {
      SetupVertexComponents_Electric2(components);
    }
    components.Finalize();
    mInstanceStride = components.GetBufferStride(0);
    mVertexInputMapping = components.ComputeVertexInputMappingID();
  }
}

void CParticleSceneNode::SetupVertexComponents_Electric2(CGraphicsVertexComponentCollector& components) {
  const bool hasDiffuse = mDescription->HasDiffuseTexture();
  components.ReserveComponents(4);
  components.Add(kVC_Position, kVDF_Float3);
  if (hasDiffuse) {
    components.Add(kVC_TexCoord0, kVDF_Float2);
  }
  components.Add(kVC_Color0, kVDF_34);
  components.Add(kVC_12, kVDF_Float2);
}

void CParticleSceneNode::SetupVertexComponents_Electric2Custom(CGraphicsVertexComponentCollector& components) {
  const SParticleStaticCustomMaterialData& slots = *GetStaticState().GetCustomMaterialData();
  components.ReserveComponents(slots.mTextureTransformSlotCount + slots.mInstancingSlotCount + 4);
  components.Add(kVC_Position, kVDF_Float3);
  components.Add(kVC_24, kVDF_Float2);
  for (uint i = 0; i < uint(slots.mTextureTransformSlotCount); ++i) {
    components.Add(EVertexComponent(kVC_TexCoord0 + i), kVDF_Float4);
  }
  components.Add(kVC_14, kVDF_Float4);
  components.Add(kVC_Color1, kVDF_34);
  for (uint i = 0; i < uint(slots.mInstancingSlotCount); ++i) {
    components.Add(EVertexComponent(kVC_25 + i), kVDF_Float4);
  }
}
