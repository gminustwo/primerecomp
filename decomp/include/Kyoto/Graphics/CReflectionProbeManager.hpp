#pragma once

#include "Kyoto/Graphics/CGraphicsStreamBuilder.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Materials/CMaterialTextureRawData.hpp"
#include "Kyoto/Materials/CReflectionProbeBlendMaterialInstanceData.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CReflectionProbe;
class CVector3f;

struct TReflectionProbeHandle {
  uint mIndex;
};

// The surroundings that shiny things show. The names of the fields are guesses.
class CReflectionProbeManager {
public:
  enum EReflectionProbeBlendMode { kRPBM_First, kRPBM_Linear }; // guesses

  struct SIntensityStats {
    SIntensityStats();
    SIntensityStats(float intensity, float min, float max);

    float mIntensity;
    float mMin;
    float mMax;
  };

  // The name is a guess.
  struct SResolveResult {
    inline SResolveResult() : mCubeMap(nullptr), mIntensityMin(0.f), mIntensityMax(1.f), mIntensity(1.f) {}
    inline SResolveResult(CMaterialTextureData* cubeMap, float min, float max, float intensity)
    : mCubeMap(cubeMap), mIntensityMin(min), mIntensityMax(max), mIntensity(intensity) {}

    CMaterialTextureData* mCubeMap;
    float mIntensityMin;
    float mIntensityMax;
    float mIntensity;
  };

  CReflectionProbeManager();
  ~CReflectionProbeManager();

  TReflectionProbeHandle RegisterReflectionProbe(CReflectionProbe& probe);
  void UnRegisterReflectionProbe(const TReflectionProbeHandle& handle);
  SResolveResult ResolveReflectionProbe(CGraphicsDeviceContext& context, const CVector3f& position,
                                        EReflectionProbeBlendMode mode);
  CReflectionProbe* GetClosestProbe(const CVector3f& position) const;
  CMaterialTextureRawData& DefaultProbeTexture(); // black

private:
  struct SBlend {
    inline SBlend(CReflectionProbe* probe, float weight) : mProbe(probe), mWeight(weight) {}

    CReflectionProbe* mProbe;
    float mWeight;
  };

  static TReflectionProbeHandle BuildReflectionProbeHandle(ulong index);
  static ulong ExtractReflectionProbeIndex(TReflectionProbeHandle handle);
  void UpdateReflectionProbeBlendList(const CVector3f& position);
  SResolveResult ResolveResultFromProbe(CReflectionProbe& probe);
  SResolveResult LinearBlendReflectionProbes(CGraphicsDeviceContext& context);
  SResolveResult DefaultResolveResult();
  void BuildBlendMeshIfNeeded();

  rstl::vector< CReflectionProbe* > mProbes; // null: free
  rstl::reserved_vector< SBlend, 4 > mBlends; // the most important first
  CGraphicsStreamBuilder::TVertexBuffer mBlendVertices; // six faces, for drawing a mixture
  CGraphicsStreamBuilder::TIndexBuffer mBlendIndices;
  rstl::vector< CReflectionProbeBlendMaterialInstanceData > mBlendMaterials;
  rstl::ncrc_ptr< CGraphicsTextureToken > mBlendTexture;
  rstl::vector< CGraphicsUtil::TFrameBuffer > mBlendFrameBuffers; // for each mip level of the texture
  CMaterialTextureRawData mBlendCubeMap;
  CMaterialTextureRawData mDefaultCubeMap;
  SIntensityStats mStats;
};
CHECK_SIZEOF(CReflectionProbeManager, 0x128);
