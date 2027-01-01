#include "Kyoto/Materials/CShadowMaterialData.hpp"

const SScissorTestState CShadowMaterialData::sScissorTestState = SScissorTestState::Disabled();

CShadowMaterialData::CShadowMaterialData(EMaterialDataId id)
: CMaterialData(id, kMDT_CPLX), x10_(0) {}

CShadowMaterialData::~CShadowMaterialData() {}

const SScissorTestState& CShadowMaterialData::GetScissorState() const { return sScissorTestState; }

SShadowGoboRadialTransformData::SShadowGoboRadialTransformData()
: mRow0(0.0f, 0.0f, 0.0f, 0.0f)
, mRow1(0.0f, 0.0f, 0.0f, 1.0f)
, mRow2(0.0f, 0.0f, 0.0f, 0.0f)
, mRow3(0.0f, 0.0f, 0.0f, 1.0f) {}

SShadowMaterialData_SpotLight_GoboMap::SShadowMaterialData_SpotLight_GoboMap()
: mViewToGoboMap(CMatrix4f::skIdentity), mTexture(nullptr) {}

CShadowMaterialData_SpotLight_GoboMap::CShadowMaterialData_SpotLight_GoboMap(EMaterialDataId id)
: CShadowMaterialData(id), mScissorState(SScissorTestState::Disabled()) {}

CShadowMaterialData_SpotLight_GoboMap::~CShadowMaterialData_SpotLight_GoboMap() {}

CShadowMaterialData::EShadowMode CShadowMaterialData_SpotLight_GoboMap::GetShadowMode() const {
  return kSM_SpotLight_GoboMap;
}

SScissorTestState& CShadowMaterialData_SpotLight_GoboMap::ScissorState() { return mScissorState; }

const SScissorTestState& CShadowMaterialData_SpotLight_GoboMap::GetScissorState() const {
  return mScissorState;
}

SShadowMaterialData_SpotLight_GoboMap& CShadowMaterialData_SpotLight_GoboMap::Data() { return mData; }

const SShadowMaterialData_SpotLight_GoboMap& CShadowMaterialData_SpotLight_GoboMap::GetData() const {
  return mData;
}

SShadowMaterialData_SpotLight_ShadowMap::SShadowMaterialData_SpotLight_ShadowMap()
: mProjection(SProjectionState::BuildNormalizedOrthographic())
, mViewToShadowMap(CMatrix4f::skIdentity)
, mShadowColor(0.0f, 0.0f, 0.0f, 1.0f) {}

CShadowMaterialData_SpotLight_ShadowMap::CShadowMaterialData_SpotLight_ShadowMap(EMaterialDataId id)
: CShadowMaterialData(id), mScissorState(SScissorTestState::Disabled()) {}

CShadowMaterialData_SpotLight_ShadowMap::~CShadowMaterialData_SpotLight_ShadowMap() {}

CShadowMaterialData::EShadowMode CShadowMaterialData_SpotLight_ShadowMap::GetShadowMode() const {
  return kSM_SpotLight_ShadowMap;
}

SScissorTestState& CShadowMaterialData_SpotLight_ShadowMap::ScissorState() { return mScissorState; }

const SScissorTestState& CShadowMaterialData_SpotLight_ShadowMap::GetScissorState() const {
  return mScissorState;
}

SShadowMaterialData_SpotLight_ShadowMap& CShadowMaterialData_SpotLight_ShadowMap::Data() { return mData; }

const SShadowMaterialData_SpotLight_ShadowMap& CShadowMaterialData_SpotLight_ShadowMap::GetData() const {
  return mData;
}

SShadowMaterialData_PointLight_GoboMap::SShadowMaterialData_PointLight_GoboMap()
: mViewToGoboMap(CMatrix4f::skIdentity), mTexture(nullptr) {}

CShadowMaterialData_PointLight_GoboMap::CShadowMaterialData_PointLight_GoboMap(EMaterialDataId id)
: CShadowMaterialData(id), mScissorState(SScissorTestState::Disabled()) {}

CShadowMaterialData_PointLight_GoboMap::~CShadowMaterialData_PointLight_GoboMap() {}

CShadowMaterialData::EShadowMode CShadowMaterialData_PointLight_GoboMap::GetShadowMode() const {
  return kSM_PointLight_GoboMap;
}

SScissorTestState& CShadowMaterialData_PointLight_GoboMap::ScissorState() { return mScissorState; }

const SScissorTestState& CShadowMaterialData_PointLight_GoboMap::GetScissorState() const {
  return mScissorState;
}

SShadowMaterialData_PointLight_GoboMap& CShadowMaterialData_PointLight_GoboMap::Data() { return mData; }

const SShadowMaterialData_PointLight_GoboMap& CShadowMaterialData_PointLight_GoboMap::GetData() const {
  return mData;
}

SShadowMaterialData_PointLight_ShadowMap::SShadowMaterialData_PointLight_ShadowMap()
: mProjection(SProjectionState::BuildNormalizedOrthographic())
, mViewToLight(CMatrix4f::skIdentity)
, mShadowColor(0.0f, 0.0f, 0.0f, 1.0f) {}

CShadowMaterialData_PointLight_ShadowMap::CShadowMaterialData_PointLight_ShadowMap(EMaterialDataId id)
: CShadowMaterialData(id), mScissorState(SScissorTestState::Disabled()) {}

CShadowMaterialData_PointLight_ShadowMap::~CShadowMaterialData_PointLight_ShadowMap() {}

CShadowMaterialData::EShadowMode CShadowMaterialData_PointLight_ShadowMap::GetShadowMode() const {
  return kSM_PointLight_ShadowMap;
}

SScissorTestState& CShadowMaterialData_PointLight_ShadowMap::ScissorState() { return mScissorState; }

const SScissorTestState& CShadowMaterialData_PointLight_ShadowMap::GetScissorState() const {
  return mScissorState;
}

SShadowMaterialData_PointLight_ShadowMap& CShadowMaterialData_PointLight_ShadowMap::Data() { return mData; }

const SShadowMaterialData_PointLight_ShadowMap& CShadowMaterialData_PointLight_ShadowMap::GetData() const {
  return mData;
}

SShadowMaterialData_DirectionalLight_GoboMap::SShadowMaterialData_DirectionalLight_GoboMap()
: mViewToGoboMap(CMatrix4f::skIdentity), mTexture(nullptr) {}

CShadowMaterialData_DirectionalLight_GoboMap::CShadowMaterialData_DirectionalLight_GoboMap(EMaterialDataId id)
: CShadowMaterialData(id) {}

CShadowMaterialData::EShadowMode CShadowMaterialData_DirectionalLight_GoboMap::GetShadowMode() const {
  return kSM_DirectionalLight_GoboMap;
}

SShadowMaterialData_DirectionalLight_GoboMap& CShadowMaterialData_DirectionalLight_GoboMap::Data() { return mData; }

const SShadowMaterialData_DirectionalLight_GoboMap& CShadowMaterialData_DirectionalLight_GoboMap::GetData() const {
  return mData;
}

SShadowMaterialData_DirectionalLight_ShadowMapCascade::
    SShadowMaterialData_DirectionalLight_ShadowMapCascade()
: mRangeStart(0.0f)
, mRangeEnd(0.0f)
, mProjection(SProjectionState::BuildNormalizedOrthographic())
, mViewToShadowMap(CMatrix4f::skIdentity) {}

SShadowMaterialData_DirectionalLight_ShadowMap::SShadowMaterialData_DirectionalLight_ShadowMap()
: mShadowColor(0.0f, 0.0f, 0.0f, 1.0f) {}

CShadowMaterialData_DirectionalLight_ShadowMap::CShadowMaterialData_DirectionalLight_ShadowMap(EMaterialDataId id)
: CShadowMaterialData(id) {}

CShadowMaterialData_DirectionalLight_ShadowMap::~CShadowMaterialData_DirectionalLight_ShadowMap() {}

CShadowMaterialData::EShadowMode CShadowMaterialData_DirectionalLight_ShadowMap::GetShadowMode() const {
  return kSM_DirectionalLight_ShadowMap;
}

SShadowMaterialData_DirectionalLight_ShadowMap& CShadowMaterialData_DirectionalLight_ShadowMap::Data() { return mData; }

const SShadowMaterialData_DirectionalLight_ShadowMap& CShadowMaterialData_DirectionalLight_ShadowMap::GetData() const {
  return mData;
}
