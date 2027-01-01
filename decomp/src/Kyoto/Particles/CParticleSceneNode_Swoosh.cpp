#include "Kyoto/Particles/CParticleSceneNode.hpp"

#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/SinCos.hpp"
#include "Kyoto/Particles/CParticleStaticRenderState.hpp"
#include "Kyoto/Particles/CSwooshDescription.hpp"
#include "Kyoto/Particles/SSwooshParticleRenderData.hpp"
#include "Kyoto/Streams/CDataStreamer.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/reserved_vector.hpp"

typedef CParticleStaticRenderState TStatic;

namespace {
// How the points between two nodes are found. There is a function for each, but only the first is used.
enum ESwooshSpline {
  kSS_CatmullRom,
  kSS_HermiteCatmullRom,
  kSS_HermiteOrientation,
  kSS_QuadraticCatmullRom,
  kSS_QuadraticHybrid
};

// The two ends of one side's piece, and what is the same all around the swoosh.
struct SSwooshVertex {
  int mSegments;
  int mNode;
  int mSide;
  float mU;
  CTransform4f mDiffuse;
  CTransform4f mAlpha;
  CTransform4f mThreshold;
  CVector3f mPoints[2];
  float mV[2];
  CColor4f16 mColor;
  float mIntensity;
  float mOne;
  rstl::reserved_vector< CVector4f, 4 > mInstancing;
  rstl::reserved_vector< CVector4f, 3 > mTransforms;
  float mColorRow;
  float mOpacityRow;
  SSwooshThreshold mFade;
};

// Finds the ends of a side's piece at one place between two nodes.
struct SSwooshEndSetter {
  void Set(int side, int end) const __attribute__((noinline));

  const bool& mSeparateSides;
  const int& mPieces;
  CVector3f* const (&mRings)[4];
  SSwooshVertex& mVertex;
  const ESwooshSpline& mSpline;
  const NParticleSceneNode::CSwooshSplineCalc& mCalc;
  const float& mT;
  const SSwooshData& mFrom;
  const SSwooshData& mTo;
  const bool& mHasTexture;
  const rstl::memory_array< float >& mSideV;
};

void SSwooshEndSetter::Set(int side, int end) const {
  int index = mSeparateSides ? mPieces + side : (side + 1) % rstl::max_val(mPieces, 2);
  if (end == 0) {
    index = side;
  }
  const CVector3f& p0 = mRings[0][index];
  const CVector3f& p1 = mRings[1][index];
  const CVector3f& p2 = mRings[2][index];
  const CVector3f& p3 = mRings[3][index];
  CVector3f& point = mVertex.mPoints[end];
  switch (mSpline) {
  case kSS_CatmullRom:
    point = mCalc.GetPointCatmullRom(p0, p1, p2, p3, mT);
    break;
  case kSS_HermiteCatmullRom:
    point = mCalc.GetPointHermiteTangentViaCatmullRom(p0, p1, p2, p3, mT);
    break;
  case kSS_HermiteOrientation:
    point = mCalc.GetPointHermiteTangentViaOrientation(p1, mFrom, p2, mTo, mT);
    break;
  case kSS_QuadraticCatmullRom:
    point = mCalc.GetPointQuadraticBezierTangentViaCatmullRom(p0, p1, p2, p3, mT);
    break;
  case kSS_QuadraticHybrid:
    point = mCalc.GetPointQuadraticBezierViaCatmullRomOrientationHybrid(p0, p1, p2, p3, mFrom, mTo, mT);
    break;
  }
  if (mSeparateSides) {
    mVertex.mV[end] = float(1 - end);
  } else if (mHasTexture) {
    mVertex.mV[end] = mSideV[side + end];
  } else {
    mVertex.mV[end] = 0.f;
  }
}
} // namespace

static inline int wrap_node(int node, int count) {
  while (node < 0) {
    node += count;
  }
  while (node >= count) {
    node -= count;
  }
  return node;
}

static inline int count_active(const SSwooshData* nodes, int end) {
  int count = 0;
  for (int i = 0; i < end; ++i) {
    count += nodes[i].mActive;
  }
  return count;
}

// Whether they were made one right after the other.
static inline bool are_successive(const SSwooshData& a, const SSwooshData& b) {
  return __builtin_abs(a.mStartTime - b.mStartTime) == 1;
}

static inline CColor4f color_of(const SSwooshData& node) {
  return CColor4f(node.mColor.GetRed(), node.mColor.GetGreen(), node.mColor.GetBlue(), node.mColor.GetAlpha());
}

template < typename TVertex >
void CParticleSceneNode::WriteSwooshCustom(CDataStreamer& out, const SSwooshParticleRenderData&, const TVertex& vertex,
                                           uint, float t) const {
  const SParticleStaticCustomMaterialData& slots = *GetStaticState().GetCustomMaterialData();
  out.Put(CVector3f::Lerp(vertex.mPoints[0], vertex.mPoints[1], t));
  out.Put(vertex.mU);
  out.Put(vertex.mV[0] + (vertex.mV[1] - vertex.mV[0]) * t);
  if (slots.mTextureTransformSlotCount != 0) {
    const uint size = uint(slots.mTextureTransformSlotCount) * 16;
    CBasics::FastMemCopy(out.GetCursor(), vertex.mTransforms.data(), size);
    out.Skip(size);
  }
  out.Put(1.f);
  out.Put(1.f);
  out.Put(vertex.mIntensity);
  out.Put(vertex.mOne);
  out.Put(vertex.mColor);
  if (slots.mInstancingSlotCount != 0) {
    const uint size = uint(slots.mInstancingSlotCount) * 16;
    CBasics::FastMemCopy(out.GetCursor(), vertex.mInstancing.data(), size);
    out.Skip(size);
  }
}

static inline void put_uv(CDataStreamer& out, const SUVTransform& transform, const CTransform4f& xf, float u, float v) {
  if (transform.mValid) {
    const CVector3f moved = xf * CVector3f(u, v, 0.f);
    u = moved.GetX();
    v = moved.GetY();
  }
  out.Put(u);
  out.Put(v);
}

template < typename TVertex >
void CParticleSceneNode::WriteSwoosh(CDataStreamer& out, const SSwooshParticleRenderData& data, const TVertex& vertex,
                                     uint which, float) const {
  const SUVTransform& color = data.mColorTransform.mValid ? data.mColorTransform : SUVTransform::skDefaultInstance;
  const SUVTransform& opacity = data.mOpacityTransform.mValid ? data.mOpacityTransform : SUVTransform::skDefaultInstance;
  out.Put(vertex.mPoints[which]);
  if (mDescription->HasDiffuseTexture()) {
    const float u = vertex.mU;
    const float v = vertex.mV[which];
    put_uv(out, data.mDiffuseTransform, vertex.mDiffuse, u, v);
    if (mDescription->HasAlphaTexture()) {
      put_uv(out, data.mAlphaTransform, vertex.mAlpha, u, v);
    }
    if (mDescription->GetAnimatedThresholdingDescriptionPtr() != nullptr && mDescription->HasThresholdTexture()) {
      put_uv(out, data.mThresholdTransform, vertex.mThreshold, u, v);
    }
  }
  out.Put(vertex.mColor);
  out.Put(vertex.mIntensity);
  out.Put(vertex.mOne);
  if (mDescription->GetOpacityErosionAdditionalVariableAddress().mHasId) {
    out.Put(vertex.mFade.mFadeIn);
  } else if (mDescription->GetAnimatedThresholdingDescriptionPtr() != nullptr) {
    out.Put(vertex.mFade.mFadeIn);
    out.Put(vertex.mFade.mFadeOut);
  }
  if (mDescription->GetColorIndexingDescriptionPtr() != nullptr) {
    out.Put(color.mOffsetX);
    out.Put(color.mScaleX);
    out.Put(vertex.mColorRow);
  }
  if (mDescription->GetOpacityIndexingDescriptionPtr() != nullptr) {
    out.Put(opacity.mOffsetX);
    out.Put(opacity.mScaleX);
    out.Put(vertex.mOpacityRow);
  }
}

void CParticleSceneNode::UpdateRenderData_Swoosh(const SUpdateRenderDataContext& context) {
  typedef void (CParticleSceneNode::*TWrite)(CDataStreamer&, const SSwooshParticleRenderData&, const SSwooshVertex&,
                                             uint, float) const;

  const CParticleDynamicRenderState& dynamicState = *mState;
  const SSwooshParticleRenderData* const swoosh = dynamicState.mSwoosh.get();
  if (swoosh == nullptr || swoosh->mNodes.size() == 0) {
    return;
  }
  const CParticleStaticRenderState& state = GetStaticState();
  int sides;
  int offsetSides; // 0 when the cross section is round
  if (swoosh->mNodeOffsets.size() > 0) {
    sides = swoosh->mNodeOffsets[0].mCount;
    offsetSides = sides;
  } else {
    sides = state.GetSides();
    offsetSides = 0;
  }

  SSwooshVertex vertex;
  const TWrite write = GetStaticState().HasCustomMaterial() ? &CParticleSceneNode::WriteSwooshCustom< SSwooshVertex >
                                                            : &CParticleSceneNode::WriteSwoosh< SSwooshVertex >;
  if (dynamicState.mSwoosh->mDiffuseTransform.mValid) {
    dynamicState.mSwoosh->mDiffuseTransform.GetTransform(vertex.mDiffuse);
  }
  if (dynamicState.mSwoosh->mAlphaTransform.mValid) {
    dynamicState.mSwoosh->mAlphaTransform.GetTransform(vertex.mAlpha);
  }
  if (dynamicState.mSwoosh->mThresholdTransform.mValid) {
    dynamicState.mSwoosh->mThresholdTransform.GetTransform(vertex.mThreshold);
  }

  // Where on the pictures each side and each node is.
  const float minU = dynamicState.mSwoosh->mUV.mMinX;
  const float minV = dynamicState.mSwoosh->mUV.mMinY;
  const float maxV = dynamicState.mSwoosh->mUV.mMaxY;
  float nodeU = dynamicState.mSwoosh->mUV.mMaxX - minU;
  vertex.mU = minU;
  bool hasTexture = state.GetDiffuseTexture().valid();
  if (GetStaticState().HasCustomMaterial()) {
    hasTexture = true;
  }
  const int textureSpan = dynamicState.mSwoosh->mTextureSpan;
  rstl::memory_array< float > sideV;
  if (hasTexture) {
    if (textureSpan > 0) {
      nodeU /= float(textureSpan);
    } else if (swoosh->mNodes.size() > 1) {
      nodeU /= float(swoosh->mNodes.size() - 1);
    }
    const int count = sides + 1;
    sideV = rstl::memory_array< float >(static_cast< float* >(__builtin_alloca(long(count) * sizeof(float))), count);
    if (state.GetFlags().Has(TStatic::kF_Unknown12)) {
      if (sides > 0) {
        const float step = (maxV - minV) / float(sides);
        float v = minV;
        for (int i = 0; i < sides; ++i) {
          sideV[i] = v;
          v = step + v;
        }
      }
      sideV[sides] = maxV;
    } else {
      for (int i = 0; i <= sides; ++i) {
        sideV[i] = minV + float(i);
      }
    }
  }

  const int splineNodeCount = state.GetSplineNodeCount();
  const bool separateSides = state.GetFlags().Has(TStatic::kF_Unknown11);
  const bool writesBothEnds = separateSides;
  const int nodeCount = swoosh->mNodes.size();
  vertex.mNode = dynamicState.mSwoosh->mCurrentNode;
  // The cross sections at the nodes before, at both ends of and after the piece.
  CVector3f* const points[4] = {
      static_cast< CVector3f* >(__builtin_alloca(long(sides) * sizeof(CVector3f))),
      static_cast< CVector3f* >(__builtin_alloca(long(sides) * sizeof(CVector3f))),
      static_cast< CVector3f* >(__builtin_alloca(long(sides) * sizeof(CVector3f))),
      static_cast< CVector3f* >(__builtin_alloca(long(sides) * sizeof(CVector3f))),
  };
  int pieces = 1;
  if (sides > 2) {
    pieces = separateSides ? int(uint(sides) >> 1) : sides;
  }

  const CSwooshDescription& description = *static_cast< const CSwooshDescription* >(mDescription);
  const CSwooshDescription::ESplineNodeGenerationMode mode = description.mSplineNodeGenerationMode;
  const float splineNodeDistance = description.mSplineNodeDistance;
  const float splineNodeAngle = description.mSplineNodeAngle;
  vertex.mSegments = description.mSegments;

  // The nodes that are drawn, and where there is a gap between them.
  rstl::growable_reserved_vector< uint, 4 > breaks;
  int aliveCount;
  if (dynamicState.mSwoosh->mAllowGaps) {
    aliveCount = 0;
    const int count = swoosh->mNodes.size();
    int node = vertex.mNode;
    int next = wrap_node(node - 1, count);
    bool inGap = false;
    for (int i = 0; i < count; ++i) {
      if (swoosh->mNodes[node].mActive) {
        ++aliveCount;
        inGap = false;
      } else {
        if (!inGap) {
          breaks.reserve_by_double_for_push_back_if_overflowed();
          breaks.push_back(uint(aliveCount));
        }
        inGap = true;
      }
      node = next;
      next = wrap_node(next - 1, count);
    }
  } else {
    aliveCount = rstl::max_val(dynamicState.mSwoosh->mAliveCount, 0);
  }

  const int ringVertices =
      separateSides ? pieces * (vertex.mSegments + 1) : (pieces + 1) * vertex.mSegments;
  const int ringIndices = vertex.mSegments * 6 * pieces;
  rstl::memory_array< int > splineNodeCounts; // of each piece, when they differ
  int vertexCount;
  int indexCount;
  if (mode == CSwooshDescription::kNGM_Movement) {
    const int count = aliveCount - 1;
    splineNodeCounts =
        rstl::memory_array< int >(static_cast< int* >(__builtin_alloca(long(count) * sizeof(int))), count);
    int previous = wrap_node(vertex.mNode - 1, nodeCount);
    int rings = 1;
    int ringPieces = 0;
    for (int i = 0; i < int(splineNodeCounts.size()); ++i) {
      if (!dynamicState.mSwoosh->mAllowGaps || swoosh->mNodes[vertex.mNode].mActive) {
        const SSwooshData& from = swoosh->mNodes[vertex.mNode];
        const SSwooshData& to = swoosh->mNodes[previous];
        const float distance = (to.mTranslation - from.mTranslation).Magnitude();
        const float dot = CQuaternion::Dot(from.mOrientation, to.mOrientation);
        const int byDistance = int(__builtin_floorf(splineNodeDistance * distance + 0.5f));
        const int byAngle = int(__builtin_floorf(splineNodeAngle * (1.f - dot * dot) + 0.5f));
        const int nodes = rstl::max_val(byDistance, byAngle);
        splineNodeCounts[i] = nodes;
        rings += nodes + 1;
        ringPieces += nodes + 1;
        uint* const found = rstl::find(breaks.data(), breaks.data() + breaks.size(), uint(i));
        if (found != breaks.data() + breaks.size()) {
          *found *= uint(nodes + 1);
        }
      } else {
        --i;
      }
      vertex.mNode = previous;
      previous = wrap_node(previous - 1, nodeCount);
    }
    vertexCount = rings * ringVertices;
    indexCount = int(uint(ringPieces) * uint(ringIndices));
    vertex.mNode = dynamicState.mSwoosh->mCurrentNode;
  } else if (mode == CSwooshDescription::kNGM_Time) {
    const int perNode = splineNodeCount + 1;
    const int ringPieces = (aliveCount - 1) * perNode;
    vertexCount = ringVertices * (ringPieces + 1);
    indexCount = int(uint(rstl::max_val(ringPieces - breaks.size(), 0)) * uint(ringIndices));
    for (int i = 0; i < breaks.size(); ++i) {
      breaks[i] *= uint(perNode);
    }
  } else {
    vertexCount = 0;
    indexCount = 0;
  }

  if (!SetupVertexBuffer_Swoosh()) {
    return;
  }
  mDrawCount = uint(indexCount);
  if (indexCount == 0) {
    return;
  }
  if (!UpdateSwooshIndexBuffer(SSwooshIndexBufferParameters(sides, vertex.mSegments, separateSides),
                               uint(indexCount / ringIndices),
                               rstl::memory_array< uint >(breaks.data(), breaks.size()))) {
    return;
  }
  const uint size = mInstanceStride * uint(vertexCount);
  const NParticleGfxMem::CScopedAlloc memory(context.mContext, &mVertices, size, 8);
  if (memory.GetData() == nullptr) {
    mDrawCount = 0;
    return;
  }
  CDataStreamer out;
  out.Reset(memory.GetData(), size);
  ESwooshSpline spline = kSS_CatmullRom;
  const SSwooshParticleRenderData& current = *dynamicState.mSwoosh;
  const NParticleSceneNode::CSwooshSplineCalc calc(context.mDebugDraw);

  int previous = wrap_node(vertex.mNode - 1, nodeCount);
  const int last = aliveCount - 1;
  const float degreesPerSide = 360.f / float(sides);
  for (int i = 0; i < aliveCount; ++i) {
    const int node = vertex.mNode;
    if (dynamicState.mSwoosh->mAllowGaps && !swoosh->mNodes[node].mActive) {
      vertex.mNode = previous;
      previous = wrap_node(previous - 1, nodeCount);
      --i;
      continue;
    }

    // At a gap the node itself stands for the one that isn't there.
    const SSwooshData* const nodes = swoosh->mNodes.get();
    const int count = swoosh->mNodes.size();
    int around[4];
    around[1] = node;
    around[2] = previous;
    around[0] = wrap_node(node + 1, count);
    if (!nodes[around[0]].mActive || !are_successive(nodes[around[0]], nodes[node])) {
      around[0] = node;
    }
    around[3] = wrap_node(node - 2, count);
    if (!nodes[around[3]].mActive || !are_successive(nodes[previous], nodes[around[3]])) {
      around[3] = previous;
    }
    const bool startsAtBone = around[0] == node && current.mBone.valid();
    for (int ring = 0; ring < 4; ++ring) {
      const int index = around[ring];
      const SSwooshData& at = swoosh->mNodes[index];
      const int offsets = index >= 0 && offsetSides > 0 ? count_active(swoosh->mNodes.get(), index + 1) - 1 : -1;
      const bool isBone = startsAtBone && ring == 0;
      const CQuaternion& rotation = isBone ? current.mBone->mRotation : at.mOrientation;
      const CVector3f position = isBone ? current.mBone->mTranslation : at.mTranslation + at.mUseOffset;
      for (int side = 0; side < sides; ++side) {
        const float degrees = degreesPerSide * float(side);
        const float angle = WrapAngleF(degrees * 3.1415927f / 180.f);
        const float sine = RoughSinF(angle);
        const float cosine = RoughCosF(angle);
        const float radius = degrees <= 180.f && degrees > 0.f ? at.mLeftRadius : at.mRightRadius;
        CVector3f point(radius * cosine, sine * radius, 0.f);
        if (offsetSides > 0) {
          point = swoosh->mNodeOffsets[offsets].mOffsets[side];
        }
        point = rotation.Transform(CVector3f::ByElementMultiply(point, at.mScale));
        points[ring][side] = position + point;
      }
    }

    if (hasTexture) {
      vertex.mU = minU + nodeU * float(i);
    }
    const int nodeValue = count_active(swoosh->mNodes.get(), vertex.mNode);
    const int previousValue = i != last ? count_active(swoosh->mNodes.get(), previous) : nodeValue;
    const SSwooshData& from = nodes[node];
    const SSwooshData& to = nodes[previous];
    const CColor4f modulation = dynamicState.mSwoosh->mModulationColor.AsColor4f();
    const CColor4f fromColor = CColor4f::Modulate(color_of(from), modulation);
    const CColor4f toColor = CColor4f::Modulate(color_of(to), modulation);
    int splineNodes = 0;
    if (i != last) {
      splineNodes = splineNodeCounts.size() != 0 ? splineNodeCounts[i] : splineNodeCount;
    }
    const float stepU = nodeU / float(splineNodes + 1);
    for (int j = 0; j <= splineNodes; ++j) {
      const float t = float(j) / float(splineNodes + 1);
      vertex.mColor = CColor4f16::FromColor4f(splineNodes == 0 ? fromColor : CColor4f::Lerp(fromColor, toColor, t));
      if (GetStaticState().HasCustomMaterial()) {
        const SParticleStaticCustomMaterialData& slots = *GetStaticState().GetCustomMaterialData();
        const SParticleDynamicCustomMaterialData& values = *mState->mCustomMaterial;
        if (slots.mInstancingSlotCount != 0) {
          const int stride = slots.mInstancingSlotCount * 4;
          const CVector4f* a = reinterpret_cast< const CVector4f* >(values.mParticleVars.data() + stride * vertex.mNode);
          vertex.mInstancing.clear();
          if (splineNodes == 0) {
            for (uint slot = 0; slot < uint(slots.mInstancingSlotCount); ++slot) {
              vertex.mInstancing.push_back(a[slot]);
            }
          } else {
            const CVector4f* b = reinterpret_cast< const CVector4f* >(values.mParticleVars.data() + stride * previous);
            const float s = 1.f - t;
            for (uint slot = 0; slot < uint(slots.mInstancingSlotCount); ++slot) {
              vertex.mInstancing.push_back(
                  CVector4f(s * a[slot].GetX() + t * b[slot].GetX(), s * a[slot].GetY() + t * b[slot].GetY(),
                            s * a[slot].GetZ() + t * b[slot].GetZ(), s * a[slot].GetW() + t * b[slot].GetW()));
            }
          }
        }
        if (slots.mTextureTransformSlotCount != 0) {
          const int stride = slots.mTextureTransformSlotCount * 4;
          const CVector4f* a = reinterpret_cast< const CVector4f* >(values.mTransforms.data() + stride * vertex.mNode);
          vertex.mTransforms.clear();
          if (splineNodes == 0) {
            for (uint slot = 0; slot < uint(slots.mTextureTransformSlotCount); ++slot) {
              vertex.mTransforms.push_back(a[slot]);
            }
          } else {
            const CVector4f* b = reinterpret_cast< const CVector4f* >(values.mTransforms.data() + stride * previous);
            for (uint slot = 0; slot < uint(slots.mTextureTransformSlotCount); ++slot) {
              vertex.mTransforms.push_back(NParticleSceneNode::lerp_packed_texture_transform(a[slot], b[slot], t));
            }
          }
        }
      }

      float intensity;
      if (dynamicState.mSwoosh->mNodeIntensities.size() == 0) {
        intensity = dynamicState.mSwoosh->mIntensity;
      } else {
        const float* const intensities = dynamicState.mSwoosh->mNodeIntensities.get();
        intensity = intensities[nodeValue] + t * (intensities[previousValue] - intensities[nodeValue]);
      }
      vertex.mIntensity = context.mInverseExposure * intensity;
      vertex.mOne = 1.f;

      const SSwooshEndSetter setter = {separateSides, pieces, points, vertex, spline, calc, t, from, to, hasTexture, sideV};
      for (int side = 0; side < pieces; ++side) {
        vertex.mSide = side;
        if (side == 0 || separateSides) {
          setter.Set(side, 0);
        } else {
          vertex.mPoints[0] = vertex.mPoints[1];
          vertex.mV[0] = vertex.mV[1];
        }
        setter.Set(side, 1);

        const SSwooshParticleRenderData& data = *dynamicState.mSwoosh;
        vertex.mFade.mFadeIn = mState->mFadeIn;
        vertex.mFade.mFadeOut = mState->mFadeOut;
        vertex.mColorRow = mState->mColorRow;
        vertex.mOpacityRow = mState->mOpacityRow;
        if (data.mNodeThresholds.size() > 0 || data.mNodeColorRows.size() > 0 || data.mNodeOpacityRows.size() > 0) {
          const int value = count_active(data.mNodes.get(), vertex.mNode);
          if (data.mNodeThresholds.size() > 0) {
            vertex.mFade = data.mNodeThresholds[value];
          }
          if (data.mNodeColorRows.size() > 0) {
            vertex.mColorRow = data.mNodeColorRows[value];
          }
          if (data.mNodeOpacityRows.size() > 0) {
            vertex.mOpacityRow = data.mNodeOpacityRows[value];
          }
        }
        const int segments = vertex.mSegments;
        if (vertex.mSide == 0 || writesBothEnds) {
          (this->*write)(out, data, vertex, 0, 0.f);
        }
        const float step = 1.f / float(segments);
        float along = step;
        for (int segment = 0; segment < vertex.mSegments; ++segment) {
          (this->*write)(out, data, vertex, 0, along);
          along = step + along;
        }
      }
      if (splineNodes != 0 && hasTexture) {
        vertex.mU = stepU + vertex.mU;
      }
    }
    vertex.mNode = previous;
    previous = wrap_node(previous - 1, nodeCount);
  }

  if (mDrawCount != 0) {
    mTransform = mState->GetCoords().BuildTransform();
    if (hasTexture && state.GetFlags().Has(TStatic::kF_DiffuseTextureIsArray) && mColorValue2 != nullptr) {
      mColorValue2->SetRed(dynamicState.mSwoosh->mDiffuseSlice);
    }
    if (mDescription->HasAlphaArrayTexture() && mColorValue2 != nullptr) {
      mColorValue2->SetGreen(dynamicState.mSwoosh->mAlphaSlice);
    }
  }
}

bool CParticleSceneNode::SetupVertexBuffer_Swoosh() {
  if (mVertexInputMapping == -1) {
    CGraphicsVertexComponentCollector components(0);
    if (GetStaticState().HasCustomMaterial()) {
      SetupVertexComponents_SwooshCustom(components);
    } else {
      SetupVertexComponents_Swoosh(components);
    }
    components.Finalize();
    mInstanceStride = components.GetBufferStride(0);
    mVertexInputMapping = components.ComputeVertexInputMappingID();
  }
  return mVertexInputMapping != -1;
}

void CParticleSceneNode::SetupVertexComponents_Swoosh(CGraphicsVertexComponentCollector& components) {
  const bool hasDiffuse = mDescription->HasDiffuseTexture();
  const bool hasAlpha = mDescription->HasAlphaTexture();
  const bool erodes = mDescription->GetOpacityErosionAdditionalVariableAddress().mHasId;
  const bool thresholds =
      mDescription->GetAnimatedThresholdingDescriptionPtr() != nullptr && mDescription->HasThresholdTexture();
  const bool indexesColors = mDescription->GetColorIndexingDescriptionPtr() != nullptr;
  const bool indexesOpacity = mDescription->GetOpacityIndexingDescriptionPtr() != nullptr;
  components.ReserveComponents(8);
  components.Add(kVC_Position, kVDF_Float3);
  if (hasDiffuse) {
    components.Add(kVC_TexCoord0, kVDF_Float2);
    if (hasAlpha) {
      components.Add(kVC_TexCoord1, kVDF_Float2);
    }
    if (thresholds) {
      components.Add(kVC_TexCoord2, kVDF_Float2);
    }
  }
  components.Add(kVC_Color0, kVDF_34);
  const EVertexDataFormat format = erodes ? kVDF_Float3 : kVDF_Float2;
  components.Add(kVC_12, mDescription->GetAnimatedThresholdingDescriptionPtr() != nullptr ? kVDF_Float4 : format);
  if (indexesColors) {
    components.Add(kVC_13, kVDF_Float3);
  }
  if (indexesOpacity) {
    components.Add(kVC_22, kVDF_Float3);
  }
}

void CParticleSceneNode::SetupVertexComponents_SwooshCustom(CGraphicsVertexComponentCollector& components) {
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
