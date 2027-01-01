#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Particles/CParticleDescription.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CBuildContext;
class CMaterial;
class CObjectId;
namespace NMaterialInstance {
class CMaterialInstanceResource;
}

// How many places the shaders of a custom material have for each particle.
struct SParticleStaticCustomMaterialData {
  SParticleStaticCustomMaterialData();

  int mTextureTransformSlotCount;
  int mInstancingSlotCount;
};

// How the particles of an effect are drawn, as far as its description decides it. The names of the
// members are guesses.
class CParticleStaticRenderState {
public:
  enum EFlag { // guesses, as far as they have names
    kF_RotatesOrStretches = 0,
    kF_Unknown1 = 1,
    kF_HasAlphaTexture = 2,
    kF_AlphaTextureIsArray = 3,
    kF_Unknown4 = 4,
    kF_Unknown5 = 5,
    kF_Unknown6 = 6,
    kF_Unknown7 = 7,
    kF_DiffuseTextureIsArray = 8,
    kF_Blends = 9,
    kF_Unknown10 = 10,
    kF_Unknown11 = 11,
    kF_Unknown12 = 12,
    kF_Unknown13 = 13, // lit by dynamic lights
    kF_Unknown14 = 14,
    kF_Fogged = 15,
    kF_Unsorted = 16,
    kF_DepthSorted = 17,
    kF_Unknown18 = 18, // goes to the sorted things that can be delayed
    kF_Last
  };
  typedef rstl::enum_bit_field< EFlag, uint, kF_Last > TFlags;

  CParticleStaticRenderState(const CParticleDescription& description, CBuildContext& ctx,
                             const CObjectId& material, const CObjectId& materialInstance);
  ~CParticleStaticRenderState();

  void SetupCustomMaterialData(const CParticleDescription& description, const CBuildContext& ctx);
  bool ProcessBlendMode(int mode, TFlags& flags);
  void ProcessShadingRate(NParticle::EShadingRate rate);

  const SParticleStaticCustomMaterialData* GetCustomMaterialData() const;
  const TToken< NMaterialInstance::CMaterialInstanceResource >*
  GetMaterialInstanceResourceToken() const;
  bool HasCustomMaterial() const;

  inline TFlags GetFlags() const { return mFlags; }
  inline int GetMeshKind() const { return mMeshKind; }
  inline const rstl::vector< CToken >& GetModelAssets() const { return mModelAssets; }
  inline const TLockedToken< CMaterial >* GetMaterial() const { return mMaterial.get(); }
  inline const SBlendModeState& GetBlendState() const { return mBlendState; }
  inline const CVector4f& GetSpriteExtents() const { return mSpriteExtents; }
  inline uchar GetShadingRate() const { return mShadingRate; }
  inline const rstl::optional_object< CToken >& GetDiffuseTexture() const { return mDiffuseTexture; }
  inline const rstl::optional_object< CToken >& GetAlphaTexture() const { return mAlphaTexture; }
  inline int GetSides() const { return mSides; }
  inline int GetSplineNodeCount() const { return mSplineNodeCount; }

private:
  TFlags mFlags;
  int mMeshKind; // 0 to 2 say what a sprite or model is made of, 3: swoosh, 4: the newer electric
                 // effects
  rstl::single_ptr< TLockedToken< CMaterial > > mMaterial;
  rstl::single_ptr< TToken< NMaterialInstance::CMaterialInstanceResource > > mMaterialInstance;
  rstl::single_ptr< SParticleStaticCustomMaterialData > mCustomMaterialData;
  rstl::optional_object< CToken > mDiffuseTexture;
  rstl::optional_object< CToken > mAlphaTexture;
  rstl::vector< CToken > mModelAssets;
  CVector4f mSpriteExtents; // left, bottom, right and top
  signed char mBlendMode;
  SBlendModeState mBlendState;
  uchar mShadingRate;
  int mSides; // of a swoosh; the next one, too
  int mSplineNodeCount;
};
CHECK_SIZEOF(CParticleStaticRenderState, 0xe0);
