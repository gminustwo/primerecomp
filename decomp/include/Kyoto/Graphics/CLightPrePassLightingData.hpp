#pragma once

#include "Kyoto/Graphics/SRenderPass_Deferred_LightTile.hpp"
#include "Kyoto/Materials/CShadowMaterialData.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// The lights that the clusters have no room for. The names of the fields are guesses.
class CLightPrePassLightingData {
public:
  typedef rstl::vector< const CLightSceneNode* > TLightNodes;
  typedef rstl::vector< rstl::auto_ptr< CShadowMaterialData > > TShadowData;
  typedef rstl::vector< SRenderPass_Deferred_LightTile > TLightTiles;

  CLightPrePassLightingData();
  CLightPrePassLightingData(CLightPrePassLightingData&& other);
  ~CLightPrePassLightingData();
  CLightPrePassLightingData& operator=(CLightPrePassLightingData&& other);

  const CVector2i& GetLightTileCount() const;
  const TLightTiles& GetLightTiles() const;
  void SetLightTiles(const CVector2i& count, TLightTiles&& tiles);
  const TLightNodes& GetSimpleLightNodePtrs() const;
  void SetSimpleLightNodePtrs(TLightNodes&& nodes);
  const TLightNodes& GetShadowedLightNodePtrs() const;
  const TShadowData& GetShadowedLightsShadowMtrlDataPtrs() const;
  void SetShadowedLights(TLightNodes&& nodes, TShadowData&& shadows);

private:
  CVector2i mLightTileCount;
  TLightTiles mLightTiles;
  TLightNodes mSimpleLights;
  TLightNodes mShadowedLights;
  TShadowData mShadows; // one for each of them
};
CHECK_SIZEOF(CLightPrePassLightingData, 0x48);
