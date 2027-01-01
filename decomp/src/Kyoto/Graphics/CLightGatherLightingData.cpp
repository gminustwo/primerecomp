#include "Kyoto/Graphics/CLightGatherLightingData.hpp"

#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"

CLightGatherLightingData::CLightGatherLightingData()
: CMaterialInstanceData_MaterialDataInterface(skUnknownMaterialId, TMaterialFlags()) {}

CLightGatherLightingData::CLightGatherLightingData(rstl::single_ptr< CAmbientSourceMaterialData >&& ambient,
                                                   rstl::single_ptr< CClusteredLightingMaterialData >&& clustered,
                                                   rstl::single_ptr< CDirectionalLightingMaterialData >&& directional,
                                                   rstl::single_ptr< CLightPrePassLightingData >&& lightPrePass)
: CMaterialInstanceData_MaterialDataInterface(skUnknownMaterialId, TMaterialFlags())
, mAmbient(rstl::move(ambient))
, mClustered(rstl::move(clustered))
, mDirectional(rstl::move(directional))
, mLightPrePass(rstl::move(lightPrePass)) {
  if (mAmbient.get() != nullptr) {
    mDataMask.Add(TMaterialDataMask(mAmbient->GetId()));
  }
  if (mClustered.get() != nullptr) {
    mDataMask.Add(TMaterialDataMask(mClustered->GetId()));
  }
  if (mDirectional.get() != nullptr) {
    mDataMask.Add(TMaterialDataMask(mDirectional->GetId()));
  }
}

CLightGatherLightingData::CLightGatherLightingData(CLightGatherLightingData&& other) = default;

CLightGatherLightingData& CLightGatherLightingData::operator=(CLightGatherLightingData&& other) = default;

CLightGatherLightingData::~CLightGatherLightingData() {}

const CMaterialData* CLightGatherLightingData::GetMaterialData(EMaterialDataId id, EMaterialDataType type) const {
  if (mAmbient.get() != nullptr && mAmbient->GetId() == id && mAmbient->GetType() == type) {
    return mAmbient.get();
  }
  if (mClustered.get() != nullptr && mClustered->GetId() == id && mClustered->GetType() == type) {
    return mClustered.get();
  }
  if (mDirectional.get() != nullptr && mDirectional->GetId() == id && mDirectional->GetType() == type) {
    return mDirectional.get();
  }
  return nullptr;
}

bool CLightGatherLightingData::IsReady() const {
  if (mAmbient.get() != nullptr && !mAmbient->IsReady()) {
    return false;
  }
  if (mClustered.get() != nullptr && !mClustered->IsReady()) {
    return false;
  }
  if (mDirectional.get() != nullptr && !mDirectional->IsReady()) {
    return false;
  }
  return true;
}

CAmbientSourceMaterialData* CLightGatherLightingData::AmbientLightingMtrlDataPtr() { return mAmbient.get(); }

const CAmbientSourceMaterialData* CLightGatherLightingData::GetAmbientLightingMtrlDataPtr() const {
  return mAmbient.get();
}

CClusteredLightingMaterialData* CLightGatherLightingData::ClusteredLightingMtrlDataPtr() { return mClustered.get(); }

const CClusteredLightingMaterialData* CLightGatherLightingData::GetClusteredLightingMtrlDataPtr() const {
  return mClustered.get();
}

CDirectionalLightingMaterialData* CLightGatherLightingData::DirectionalLightingMtrlDataPtr() {
  return mDirectional.get();
}

const CDirectionalLightingMaterialData* CLightGatherLightingData::GetDirectionalLightingMtrlDataPtr() const {
  return mDirectional.get();
}

CLightPrePassLightingData* CLightGatherLightingData::LightPrePassLightingDataPtr() { return mLightPrePass.get(); }

const CLightPrePassLightingData* CLightGatherLightingData::GetLightPrePassLightingDataPtr() const {
  return mLightPrePass.get();
}
