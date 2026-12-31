#pragma once

#include "Kyoto/Graphics/CGraphicsIndexBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Materials/MaterialTechnique.hpp"
#include "rstl/array.hpp"
#include "rstl/functional.hpp"
#include "rstl/hash_table.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CMaterialInstance;
class CMaterialInstanceData;

// A flat shape that every particle of an effect is an instance of.
struct SParticleBufferInfo {
  SParticleBufferInfo();

  rstl::ncrc_ptr< CGraphicsVertexBufferToken > mVertexBuffer;
  rstl::ncrc_ptr< CGraphicsIndexBufferToken > mIndexBuffer;
  EPrimitive mPrimitive;
  uint mIndexCount;
};
CHECK_SIZEOF(SParticleBufferInfo, 0x28);

// Which strips the pieces of a swoosh are made of.
struct SSwooshIndexBufferParameters {
  struct SHash {
    inline ulong operator()(const SSwooshIndexBufferParameters& params) const {
      return uint(params.mSides | params.mSegments << 8) | ulong(params.mSeparateSides) << 16;
    }
  };

  inline SSwooshIndexBufferParameters(int sides, int segments, bool separateSides)
  : mSides(sides), mSegments(segments), mSeparateSides(separateSides) {}

  inline bool operator==(const SSwooshIndexBufferParameters& other) const {
    return mSides == other.mSides && mSegments == other.mSegments &&
           mSeparateSides == other.mSeparateSides;
  }

  int mSides;
  int mSegments; // of one side
  bool mSeparateSides;
};
CHECK_SIZEOF(SSwooshIndexBufferParameters, 0xc);

// Textures, meshes and buffers that everything drawn can use.
class CGraphicsUtilCache {
public:
  enum ENoiseTextureType : int { kNTT_Default }; // the name of the value is a guess

  typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;
  typedef rstl::ncrc_ptr< CGraphicsVertexBufferToken > TVertexBuffer;
  typedef rstl::ncrc_ptr< CGraphicsIndexBufferToken > TIndexBuffer;

  static void Initialize();
  static void Shutdown();
  static inline const CGraphicsUtilCache* Get() { return spInstance; }

  CGraphicsUtilCache();
  ~CGraphicsUtilCache();

  const TTexture& GetWhiteTexture() const;
  const TTexture& GetBlackTexture() const;
  const TTexture& GetGreyTexture() const;
  const TTexture& GetGreyTextureSrgb() const;
  const TTexture& GetErrorTexture() const;
  const TTexture& GetBlackCubeMap() const;
  const TTexture& GetWhiteCubeMap() const;
  const TTexture& GetBlackTextureArray() const;
  const TTexture& GetBlackTextureVolume() const;
  const TTexture& GetDefaultFogRegionTextureVolume() const;
  const TTexture& GetDefaultFogProbeLightingTextureVolume() const;
  const TTexture& GetNeutralNormalMap() const;
  const TTexture& GetDebugScreenFillTexture() const;
  const TTexture& GetDiscTexture() const;
  const TTexture& GetPureDielectricMaxRoughTexture() const;
  const TTexture& GetPureMetalMidRoughTexture() const;
  const TTexture& GetCheckerTexture() const;
  const TTexture& GetCheckerColorTexture() const;
  const TTexture& GetNoiseTexture(ENoiseTextureType type) const;
  const TTexture& GetLinearScalarRampTexture128() const;
  const TTexture& GetZeroTexture() const;
  const TTexture& GetReflectionBrdfTexture() const;
  const TTexture& GetDefaultDepthTexture() const;

  // Of one of the shapes; the first for a number that has none. The name is a guess.
  inline const SParticleBufferInfo& GetParticleBuffers(int shape) const {
    switch (shape) {
    case 1:
      return mParticleBuffers[1];
    case 2:
      return mParticleBuffers[2];
    case 3:
      return mParticleBuffers[3];
    case 4:
      return mParticleBuffers[4];
    case 5:
      return mParticleBuffers[5];
    case 6:
      return mParticleBuffers[6];
    default:
      return mParticleBuffers[0];
    }
  }
  // For so many quads; null when there are too many.
  const TIndexBuffer& GetParticleRibbonIndexBuffer(uint quads) const;
  // For so many swooshes. A new one when none that is big enough is kept, or when there are breaks:
  // the numbers of the pieces that aren't joined with the one before.
  TIndexBuffer GetParticleSwooshIndexBuffer(const SSwooshIndexBufferParameters& params, uint count,
                                            rstl::memory_array< uint > breaks) const;

  void DrawQuad_PositionOnly(CGraphicsDeviceContext& context,
                             const CMaterialInstance& material) const;
  void DrawQuad_PositionOnly(CGraphicsDeviceContext& context,
                             const CMaterialInstanceData& material) const;
  void DrawUniformQuad_PositionOnly(CGraphicsDeviceContext& context,
                                    const CMaterialInstance& material) const;
  void DrawUniformQuad_PositionOnly(CGraphicsDeviceContext& context,
                                    const CMaterialInstanceData& material) const;
  void DrawUniformQuad_PositionTexCoordOnly(CGraphicsDeviceContext& context,
                                            const CMaterialInstance& material) const;
  void DrawUniformQuad_PositionTexCoordOnly(CGraphicsDeviceContext& context,
                                            const CMaterialInstanceData& material) const;
  void DrawUniformQuad_Instanced_PositionTexCoordOnly(CGraphicsDeviceContext& context,
                                                      const CMaterialInstance& material,
                                                      const CGraphicsVertexBufferToken& instances,
                                                      uint firstInstance, uint count) const;
  void DrawUniformQuad_Instanced_PositionTexCoordOnly(CGraphicsDeviceContext& context,
                                                      const CMaterialInstanceData& material,
                                                      const CGraphicsVertexBufferToken& instances,
                                                      uint firstInstance, uint count) const;
  void DrawUniformQuad_PositionOnly_Untransformed(CGraphicsDeviceContext& context,
                                                  const CMaterialInstance& material) const;
  void DrawUniformQuad_PositionOnly_Untransformed(CGraphicsDeviceContext& context,
                                                  const CMaterialInstanceData& material) const;
  void DrawUniformQuad_PositionTexCoordOnly_Untransformed(CGraphicsDeviceContext& context,
                                                          const CMaterialInstance& material) const;
  void
  DrawUniformQuad_PositionTexCoordOnly_Untransformed(CGraphicsDeviceContext& context,
                                                     const CMaterialInstanceData& material) const;
  void DrawUniformQuad_PositionTexCoordOnly_Untransformed_NoFlip(
      CGraphicsDeviceContext& context, const CMaterialInstance& material) const;
  void DrawUniformQuad_PositionTexCoordOnly_Untransformed_NoFlip(
      CGraphicsDeviceContext& context, const CMaterialInstanceData& material) const;
  void DrawOneTriangleFullscreen_PositionTexCoord(CGraphicsDeviceContext& context,
                                                  const CMaterialInstance& material) const;
  void DrawOneTriangleFullscreen_PositionTexCoord(CGraphicsDeviceContext& context,
                                                  const CMaterialInstanceData& material) const;
  void DrawUniformCube_PositionOnly(CGraphicsDeviceContext& context,
                                    const CMaterialInstance& material,
                                    EMaterialTechnique technique) const;
  void DrawUniformCube_PositionOnly(CGraphicsDeviceContext& context,
                                    const CMaterialInstanceData& material,
                                    EMaterialTechnique technique) const;
  void DrawUniformCube_Instanced_PositionOnly(CGraphicsDeviceContext& context,
                                              const CMaterialInstance& material,
                                              const CGraphicsVertexBufferToken& instances,
                                              uint firstInstance, uint count,
                                              EMaterialTechnique technique) const;
  void DrawUniformCube_Instanced_PositionOnly(CGraphicsDeviceContext& context,
                                              const CMaterialInstanceData& material,
                                              const CGraphicsVertexBufferToken& instances,
                                              uint firstInstance, uint count,
                                              EMaterialTechnique technique) const;
  void DrawApproxCone_PositionOnly(CGraphicsDeviceContext& context,
                                   const CMaterialInstance& material,
                                   EMaterialTechnique technique) const;
  void DrawApproxCone_PositionOnly(CGraphicsDeviceContext& context,
                                   const CMaterialInstanceData& material,
                                   EMaterialTechnique technique) const;
  void DrawApproxSphere_PositionOnly(CGraphicsDeviceContext& context,
                                     const CMaterialInstance& material,
                                     EMaterialTechnique technique) const;
  void DrawApproxSphere_PositionOnly(CGraphicsDeviceContext& context,
                                     const CMaterialInstanceData& material,
                                     EMaterialTechnique technique) const;

  TVertexInputMappingID GetThermalInstanceBufferInputMappingID() const;
  TVertexInputMappingID GetSkinnedThermalInstanceBufferInputMappingID() const;

private:
  typedef rstl::pair< SSwooshIndexBufferParameters, TIndexBuffer > TSwooshIndexBuffer;

  void BuildQuadPositionVB();
  void BuildUniformQuadPositionVB();
  void BuildUniformQuadPositionTexCoordVB();
  void BuildUniformQuadPositionUntransformedVB();
  void BuildUniformQuadPositionTexCoordUntransformedVB();
  void BuildUniformQuadPositionTexCoordUntransformedNoFlipVB();
  void BuildOneTriangleFullscreenPositionTexCoordUntransformedVB();
  void BuildUniformCubePositionVBIB();
  void BuildApproxConeVBIB();
  void BuildApproxSphereVBIB();
  void BuildParticleInstancingBuffers();
  void BuildThermalInstanceBufferInputMappingID();
  void BuildSkinnedThermalInstanceBufferInputMappingID();
  void BuildUniqueSolidColorTextureMaterials();
  inline void AddSwooshIndexBuffer(const SSwooshIndexBufferParameters& params, uint count);

  static CGraphicsUtilCache* spInstance;

  TTexture mWhite;
  TTexture mBlack;
  TTexture mGrey;
  TTexture mGreySrgb;
  TTexture mError;
  TTexture mBlackCubeMap;
  TTexture mWhiteCubeMap;
  TTexture mBlackArray;
  TTexture mBlackVolume;
  TTexture mDefaultFogRegionVolume;
  TTexture mDefaultFogProbeLightingVolume;
  TTexture mChecker;
  TTexture mCheckerColor;
  TTexture mLinearScalarRamp128;
  TTexture mNeutralNormalMap;
  TTexture mDebugScreenFill;
  TTexture mZero;
  TTexture mReflectionBrdf;
  TTexture mDefaultDepth;
  rstl::reserved_vector< TTexture, 5 > mNoise;
  TTexture mDisc;
  TTexture mPureDielectricMaxRough;
  TTexture mPureMetalMidRough;
  TVertexBuffer mQuadPositionVB;
  TVertexBuffer mUniformQuadPositionVB;
  TVertexBuffer mUniformQuadPositionTexCoordVB;
  TVertexBuffer mUniformQuadPositionUntransformedVB;
  TVertexBuffer mUniformQuadPositionTexCoordUntransformedVB;
  TVertexBuffer mUniformQuadPositionTexCoordUntransformedNoFlipVB;
  TVertexBuffer mOneTriangleFullscreenVB;
  TVertexBuffer mUniformCubeVB;
  TIndexBuffer mUniformCubeIB;
  TVertexBuffer mApproxConeVB;
  TIndexBuffer mApproxConeIB;
  TVertexBuffer mApproxSphereVB;
  TIndexBuffer mApproxSphereIB;
  rstl::array< SParticleBufferInfo, 7 > mParticleBuffers;
  TIndexBuffer mParticleRibbonIB;
  rstl::hash_table< SSwooshIndexBufferParameters, TSwooshIndexBuffer, false,
                    rstl::select1st< TSwooshIndexBuffer >, SSwooshIndexBufferParameters::SHash,
                    rstl::equal_to< SSwooshIndexBufferParameters > >
      mSwooshIndexBuffers;
  TVertexInputMappingID mThermalInstanceInputMapping;
  TVertexInputMappingID mSkinnedThermalInstanceInputMapping;
};
CHECK_SIZEOF(CGraphicsUtilCache, 0x3f8);
