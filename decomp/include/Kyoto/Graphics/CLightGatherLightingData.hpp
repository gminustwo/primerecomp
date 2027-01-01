#pragma once

#include "Kyoto/Graphics/CLightPrePassLightingData.hpp"
#include "Kyoto/Materials/CAmbientSourceMaterialData.hpp"
#include "Kyoto/Materials/CClusteredLightingMaterialData.hpp"
#include "Kyoto/Materials/CDirectionalLightingMaterialData.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// All light of a view, as data for the materials. The names of the fields are guesses.
class CLightGatherLightingData : public CMaterialInstanceData_MaterialDataInterface {
public:
  CLightGatherLightingData();
  CLightGatherLightingData(rstl::single_ptr< CAmbientSourceMaterialData >&& ambient,
                           rstl::single_ptr< CClusteredLightingMaterialData >&& clustered,
                           rstl::single_ptr< CDirectionalLightingMaterialData >&& directional,
                           rstl::single_ptr< CLightPrePassLightingData >&& lightPrePass);
  CLightGatherLightingData(CLightGatherLightingData&& other);
  ~CLightGatherLightingData() override;
  CLightGatherLightingData& operator=(CLightGatherLightingData&& other);

  bool IsReady() const override;
  const CMaterialData* GetMaterialData(EMaterialDataId id, EMaterialDataType type) const override;

  CAmbientSourceMaterialData* AmbientLightingMtrlDataPtr();
  const CAmbientSourceMaterialData* GetAmbientLightingMtrlDataPtr() const;
  CClusteredLightingMaterialData* ClusteredLightingMtrlDataPtr();
  const CClusteredLightingMaterialData* GetClusteredLightingMtrlDataPtr() const;
  CDirectionalLightingMaterialData* DirectionalLightingMtrlDataPtr();
  const CDirectionalLightingMaterialData* GetDirectionalLightingMtrlDataPtr() const;
  CLightPrePassLightingData* LightPrePassLightingDataPtr();
  const CLightPrePassLightingData* GetLightPrePassLightingDataPtr() const;

private:
  rstl::single_ptr< CAmbientSourceMaterialData > mAmbient;
  rstl::single_ptr< CClusteredLightingMaterialData > mClustered;
  rstl::single_ptr< CDirectionalLightingMaterialData > mDirectional;
  rstl::single_ptr< CLightPrePassLightingData > mLightPrePass;
};
CHECK_SIZEOF(CLightGatherLightingData, 0x40);
