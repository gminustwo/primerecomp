#include "Kyoto/Materials/CTerrainMaterialData.hpp"

#include "Kyoto/Math/CVector2f.hpp"

namespace NRenderDebugDefaults {
extern const float skTerrainSplatBlendDelta;
}

STerrainDataPOD::STerrainDataPOD()
: mClipMapPosition{0.0f, 0.0f}
, x8_(0.0f)
, mSplatBlendDelta(0.15f)
, mBaseMetersPerSample(0.0f)
, mClipMapScalar{0.0f, 0.0f}
, mElevationAnchor(0.0f)
, mImageryValues{0.0f, 0.0f}
, mBlendValues{0.0f, 0.0f}
, mClutterConstants{0.2f, 0.1f, 0.0f, 8.0f}
, x40_(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
       1.0f)
, mOrders{{3, 2, 0, 1}, {2, 3, 1, 0}, {1, 0, 2, 3}, {0, 1, 3, 2},
          {0, 3, 2, 1}, {1, 2, 3, 0}, {2, 1, 3, 0}, {3, 0, 2, 1}} {
  for (CVector4f& uv : mToroidalUVs) {
    uv = CVector4f::skZeroVector;
  }
}

CTerrainMaterialData::CTerrainMaterialData(EMaterialDataId id) : CMaterialData(id, kMDT_CPLX) {}
CTerrainMaterialData::CTerrainMaterialData(EMaterialDataId id, const STerrainDataPOD& data)
: CMaterialData(id, kMDT_CPLX), mData(data) {}

bool CTerrainMaterialData::IsReady() const { return true; }

void CTerrainMaterialData::SetClipMapPosition(const CVector2f& position) {
  mData.mClipMapPosition[0] = position.GetX();
  mData.mClipMapPosition[1] = position.GetY();
}
void CTerrainMaterialData::SetSplatBlendDelta(float delta) { mData.mSplatBlendDelta = delta; }
void CTerrainMaterialData::SetBaseMetersPerSample(float meters) {
  mData.mBaseMetersPerSample = meters;
}
void CTerrainMaterialData::SetClipMapScalar(float a, float b) {
  mData.mClipMapScalar[0] = a;
  mData.mClipMapScalar[1] = b;
}
void CTerrainMaterialData::SetElevationAnchor(float anchor) { mData.mElevationAnchor = anchor; }
void CTerrainMaterialData::SetImageryValues(float a, float b) {
  mData.mImageryValues[0] = a;
  mData.mImageryValues[1] = b;
}
void CTerrainMaterialData::SetBlendValues(float a, float b) {
  mData.mBlendValues[0] = a;
  mData.mBlendValues[1] = b;
}
void CTerrainMaterialData::SetToroidalUV(int which, const CVector4f& uv) {
  if (which < STerrainDataPOD::kToroidalUVs) {
    mData.mToroidalUVs[which] = uv;
  }
}
void CTerrainMaterialData::SetClutterConstants(float a, float b, float c, float d) {
  mData.mClutterConstants[0] = a;
  mData.mClutterConstants[1] = b;
  mData.mClutterConstants[2] = c;
  mData.mClutterConstants[3] = d;
}

STerrainDataPOD& CTerrainMaterialData::TerrainData() { return mData; }
const STerrainDataPOD& CTerrainMaterialData::GetTerrainData() const { return mData; }
float CTerrainMaterialData::GetDefaultBlendDelta() const {
  return NRenderDebugDefaults::skTerrainSplatBlendDelta;
}
