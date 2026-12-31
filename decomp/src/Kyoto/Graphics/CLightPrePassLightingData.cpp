#include "Kyoto/Graphics/CLightPrePassLightingData.hpp"

CLightPrePassLightingData::CLightPrePassLightingData() : mLightTileCount(CVector2i::skZeroVector) {}

CLightPrePassLightingData::CLightPrePassLightingData(CLightPrePassLightingData&& other) = default;

CLightPrePassLightingData::~CLightPrePassLightingData() {}

CLightPrePassLightingData& CLightPrePassLightingData::operator=(CLightPrePassLightingData&& other) = default;

const CVector2i& CLightPrePassLightingData::GetLightTileCount() const { return mLightTileCount; }

const CLightPrePassLightingData::TLightTiles& CLightPrePassLightingData::GetLightTiles() const { return mLightTiles; }

void CLightPrePassLightingData::SetLightTiles(const CVector2i& count, TLightTiles&& tiles) {
  mLightTileCount = count;
  mLightTiles = rstl::move(tiles);
}

const CLightPrePassLightingData::TLightNodes& CLightPrePassLightingData::GetSimpleLightNodePtrs() const {
  return mSimpleLights;
}

void CLightPrePassLightingData::SetSimpleLightNodePtrs(TLightNodes&& nodes) { mSimpleLights = rstl::move(nodes); }

const CLightPrePassLightingData::TLightNodes& CLightPrePassLightingData::GetShadowedLightNodePtrs() const {
  return mShadowedLights;
}

const CLightPrePassLightingData::TShadowData& CLightPrePassLightingData::GetShadowedLightsShadowMtrlDataPtrs() const {
  return mShadows;
}

void CLightPrePassLightingData::SetShadowedLights(TLightNodes&& nodes, TShadowData&& shadows) {
  mShadowedLights = rstl::move(nodes);
  mShadows = rstl::move(shadows);
}
