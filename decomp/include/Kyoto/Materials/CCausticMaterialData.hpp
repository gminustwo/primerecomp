#pragma once

#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Math/CVector4f.hpp"

struct SCausticDataPOD {
  SCausticDataPOD();

  CVector4f x0_;
  CVector4f x10_;
  CVector4f x20_;
  CVector4f x30_;
  CVector4f x40_;
  CVector4f x50_;
};
CHECK_SIZEOF(SCausticDataPOD, 0x60);

class CCausticMaterialData : public CMaterialData {
public:
  CCausticMaterialData(EMaterialDataId id);
  bool IsReady() const override;

  inline const SCausticDataPOD& GetCausticData() const { return mData; }
  inline SCausticDataPOD& CausticData() { return mData; } // this name and the next are guesses
  inline void SetTextureData(const CMaterialTextureData* texture) { mTexture = texture; }
  inline const CMaterialTextureData* GetTextureData() const { return mTexture; }

private:
  SCausticDataPOD mData;
  const CMaterialTextureData* mTexture;
};
CHECK_SIZEOF(CCausticMaterialData, 0x78);
