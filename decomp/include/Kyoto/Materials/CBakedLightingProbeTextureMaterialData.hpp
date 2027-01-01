#pragma once

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/array.hpp"
#include "rstl/ncrc_ptr.hpp"

// Baked light as textures: a probe in each texel.
class CBakedLightingProbeTextureMaterialData : public CMaterialData {
public:
  enum ETexture {
    kT_Ambient, // or the midpoint's color
    kT_RangeRGB,
    kT_ExponentRGB,
    kT_GradientDirR,
    kT_GradientDirG,
    kT_GradientDirB,
    kT_Count
  };

  typedef rstl::array< rstl::ncrc_ptr< CGraphicsTextureToken >, kT_Count > TTextures;

  CBakedLightingProbeTextureMaterialData(EMaterialDataId id);
  ~CBakedLightingProbeTextureMaterialData() override;

  inline const CTransform4f& GetViewToTexture() const { return mViewToTexture; }
  inline const CTransform4f& GetViewToProbeSpaceInverseTranspose() const {
    return mViewToProbeSpaceInverseTranspose;
  }
  inline const CGraphicsTextureToken* GetTexture(ETexture which) const {
    return mTextures[which].get();
  }
  // The names are guesses.
  inline void SetTransforms(const CTransform4f& viewToTexture, const CTransform4f& inverseTranspose) {
    mViewToTexture = viewToTexture;
    mViewToProbeSpaceInverseTranspose = inverseTranspose;
  }
  inline TTextures& Textures() { return mTextures; }

private:
  CTransform4f mViewToTexture;
  CTransform4f mViewToProbeSpaceInverseTranspose;
  TTextures mTextures;
};
CHECK_SIZEOF(CBakedLightingProbeTextureMaterialData, 0xd0);
