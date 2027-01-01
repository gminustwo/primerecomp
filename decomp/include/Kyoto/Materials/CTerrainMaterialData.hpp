#pragma once

#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"

class CVector2f;

struct STerrainDataPOD {
  static const int kToroidalUVs = 16;

  STerrainDataPOD();

  float mClipMapPosition[2];
  float x8_;
  float mSplatBlendDelta;
  float mBaseMetersPerSample;
  float mClipMapScalar[2];
  float mElevationAnchor;
  float mImageryValues[2];
  float mBlendValues[2];
  float mClutterConstants[4];
  CMatrix4f x40_;
  int mOrders[8][4]; // eight ways to go through four things
  CVector4f mToroidalUVs[kToroidalUVs];
};
CHECK_SIZEOF(STerrainDataPOD, 0x200);

class CTerrainMaterialData : public CMaterialData {
public:
  CTerrainMaterialData(EMaterialDataId id);
  CTerrainMaterialData(EMaterialDataId id, const STerrainDataPOD& data);
  bool IsReady() const override;

  void SetClipMapPosition(const CVector2f& position);
  void SetSplatBlendDelta(float delta);
  void SetBaseMetersPerSample(float meters);
  void SetClipMapScalar(float a, float b);
  void SetElevationAnchor(float anchor);
  void SetImageryValues(float a, float b);
  void SetBlendValues(float a, float b);
  void SetToroidalUV(int which, const CVector4f& uv);
  void SetClutterConstants(float a, float b, float c, float d);

  STerrainDataPOD& TerrainData();
  const STerrainDataPOD& GetTerrainData() const;
  float GetDefaultBlendDelta() const;

private:
  STerrainDataPOD mData;
};
CHECK_SIZEOF(CTerrainMaterialData, 0x210);
