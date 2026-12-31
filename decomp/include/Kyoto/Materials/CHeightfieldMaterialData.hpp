#pragma once

#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"

struct SHeightfieldDataPOD {
  SHeightfieldDataPOD();

  CVector4f mDimensions; // what MakeDimensionData makes, or so it seems
  CVector4f mUp;
  CTransform4f mTransform;
};
CHECK_SIZEOF(SHeightfieldDataPOD, 0x50);

class CHeightfieldMaterialData : public CMaterialData {
public:
  CHeightfieldMaterialData(EMaterialDataId id);
  CHeightfieldMaterialData(EMaterialDataId id, const SHeightfieldDataPOD& data);
  bool IsReady() const override;

  static CVector4f MakeDimensionData(float x, float samples, float z, float w);

  inline const SHeightfieldDataPOD& GetHeightfieldData() const { return mData; }
  inline SHeightfieldDataPOD& HeightfieldData() { return mData; }

private:
  SHeightfieldDataPOD mData;
};
CHECK_SIZEOF(CHeightfieldMaterialData, 0x60);
