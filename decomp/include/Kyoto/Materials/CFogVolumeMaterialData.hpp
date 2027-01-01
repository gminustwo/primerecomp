#pragma once

#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/auto_ptr.hpp"

class CGraphicsTextureSampler;
class CGraphicsTextureToken;
class CToken;
class CVector3f;
struct STextureUsageInfo;
namespace rstl {
template < typename T >
class ncrc_ptr;
template < typename T >
class rc_ptr;
} // namespace rstl

class CFogVolumeMaterialData : public CMaterialData {
public:
  CFogVolumeMaterialData(EMaterialDataId id, CToken texture, const STextureUsageInfo& usage,
                         const CVector3f& densityScale, const CVector3f& densityOffset);
  CFogVolumeMaterialData(EMaterialDataId id, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                         const rstl::rc_ptr< CGraphicsTextureSampler >& sampler,
                         const CVector3f& densityScale, const CVector3f& densityOffset);
  ~CFogVolumeMaterialData() override;
  bool IsReady() const override;

  inline const CMaterialTextureData* GetDensityTexture() const { return mDensityTexture.get(); }
  inline const CVector4f& GetDensityScale() const { return mDensityScale; }
  inline const CVector4f& GetDensityOffset() const { return mDensityOffset; }
  inline const CMatrix4f& GetViewToModel() const { return mViewToModel; }
  // The names are guesses.
  inline void SetDensityOffset(const CVector3f& offset) {
    mDensityOffset = CVector4f(offset.GetX(), offset.GetY(), offset.GetZ(), 1.f);
  }
  inline void SetViewToModel(const CMatrix4f& viewToModel) { mViewToModel = viewToModel; }

private:
  rstl::auto_ptr< CMaterialTextureData > mDensityTexture;
  CVector4f mDensityScale;
  CVector4f mDensityOffset;
  CMatrix4f mViewToModel;
};
CHECK_SIZEOF(CFogVolumeMaterialData, 0x80);
