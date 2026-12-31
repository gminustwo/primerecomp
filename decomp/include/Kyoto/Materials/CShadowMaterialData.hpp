#pragma once

#include "Kyoto/Graphics/CGraphicsTextureSampler.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Graphics/SScissorTestState.hpp"
#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"

// The shadows one light throws on what is drawn: an image it is seen through, or a shadow map.

// The names of its fields are guesses.
struct SShadowGoboRadialTransformData {
  SShadowGoboRadialTransformData();

  CVector4f mRow0;
  CVector4f mRow1;
  CVector4f mRow2;
  CVector4f mRow3;
};
CHECK_SIZEOF(SShadowGoboRadialTransformData, 0x40);

struct SShadowMaterialData_SpotLight_GoboMap {
  SShadowMaterialData_SpotLight_GoboMap();

  CMatrix4f mViewToGoboMap;
  rstl::optional_object< SShadowGoboRadialTransformData > mRadialTransform;
  const CGraphicsTextureToken* mTexture;
};
CHECK_SIZEOF(SShadowMaterialData_SpotLight_GoboMap, 0x90);

struct SShadowMaterialData_SpotLight_ShadowMap {
  SShadowMaterialData_SpotLight_ShadowMap();

  SProjectionState mProjection;
  CMatrix4f mViewToShadowMap;
  CColor4f mShadowColor;
  rstl::ncrc_ptr< CGraphicsTextureToken > mTexture;
  rstl::rc_ptr< CGraphicsTextureSampler > mSampler;
};
CHECK_SIZEOF(SShadowMaterialData_SpotLight_ShadowMap, 0x98);

struct SShadowMaterialData_PointLight_GoboMap {
  SShadowMaterialData_PointLight_GoboMap();

  CMatrix4f mViewToGoboMap;
  const CGraphicsTextureToken* mTexture;
};
CHECK_SIZEOF(SShadowMaterialData_PointLight_GoboMap, 0x48);

struct SShadowMaterialData_PointLight_ShadowMap {
  SShadowMaterialData_PointLight_ShadowMap();

  SProjectionState mProjection;
  CMatrix4f mViewToLight;
  CColor4f mShadowColor;
  rstl::ncrc_ptr< CGraphicsTextureToken > mTexture;
  rstl::rc_ptr< CGraphicsTextureSampler > mSampler;
};
CHECK_SIZEOF(SShadowMaterialData_PointLight_ShadowMap, 0x98);

struct SShadowMaterialData_DirectionalLight_GoboMap {
  SShadowMaterialData_DirectionalLight_GoboMap();

  CMatrix4f mViewToGoboMap;
  const CGraphicsTextureToken* mTexture;
};
CHECK_SIZEOF(SShadowMaterialData_DirectionalLight_GoboMap, 0x48);

struct SShadowMaterialData_DirectionalLight_ShadowMapCascade {
  SShadowMaterialData_DirectionalLight_ShadowMapCascade();

  float mRangeStart; // the names of these two are guesses
  float mRangeEnd;
  SProjectionState mProjection;
  CMatrix4f mViewToShadowMap;
};
CHECK_SIZEOF(SShadowMaterialData_DirectionalLight_ShadowMapCascade, 0x6c);

struct SShadowMaterialData_DirectionalLight_ShadowMap {
  SShadowMaterialData_DirectionalLight_ShadowMap();

  rstl::vector< SShadowMaterialData_DirectionalLight_ShadowMapCascade > mCascades;
  CColor4f mShadowColor;
  rstl::ncrc_ptr< CGraphicsTextureToken > mTexture;
  rstl::rc_ptr< CGraphicsTextureSampler > mSampler;
};
CHECK_SIZEOF(SShadowMaterialData_DirectionalLight_ShadowMap, 0x40);

class CShadowMaterialData : public CMaterialData {
public:
  enum EShadowMode {
    kSM_SpotLight_GoboMap,
    kSM_SpotLight_ShadowMap,
    kSM_PointLight_GoboMap,
    kSM_PointLight_ShadowMap,
    kSM_DirectionalLight_GoboMap,
    kSM_DirectionalLight_ShadowMap
  };

  CShadowMaterialData(EMaterialDataId id);
  ~CShadowMaterialData() override;
  virtual EShadowMode GetShadowMode() const = 0;
  virtual const SScissorTestState& GetScissorState() const;

private:
  static const SScissorTestState sScissorTestState;

  uint x10_;
};

class CShadowMaterialData_SpotLight_GoboMap final : public CShadowMaterialData {
public:
  CShadowMaterialData_SpotLight_GoboMap(EMaterialDataId id);
  ~CShadowMaterialData_SpotLight_GoboMap() override;
  EShadowMode GetShadowMode() const override;
  const SScissorTestState& GetScissorState() const override;

  SScissorTestState& ScissorState();
  SShadowMaterialData_SpotLight_GoboMap& Data();
  const SShadowMaterialData_SpotLight_GoboMap& GetData() const;

private:
  SScissorTestState mScissorState;
  SShadowMaterialData_SpotLight_GoboMap mData;
};
CHECK_SIZEOF(CShadowMaterialData_SpotLight_GoboMap, 0xe8);

class CShadowMaterialData_SpotLight_ShadowMap final : public CShadowMaterialData {
public:
  CShadowMaterialData_SpotLight_ShadowMap(EMaterialDataId id);
  ~CShadowMaterialData_SpotLight_ShadowMap() override;
  EShadowMode GetShadowMode() const override;
  const SScissorTestState& GetScissorState() const override;

  SScissorTestState& ScissorState();
  SShadowMaterialData_SpotLight_ShadowMap& Data();
  const SShadowMaterialData_SpotLight_ShadowMap& GetData() const;

private:
  SScissorTestState mScissorState;
  SShadowMaterialData_SpotLight_ShadowMap mData;
};
CHECK_SIZEOF(CShadowMaterialData_SpotLight_ShadowMap, 0xf0);

class CShadowMaterialData_PointLight_GoboMap final : public CShadowMaterialData {
public:
  CShadowMaterialData_PointLight_GoboMap(EMaterialDataId id);
  ~CShadowMaterialData_PointLight_GoboMap() override;
  EShadowMode GetShadowMode() const override;
  const SScissorTestState& GetScissorState() const override;

  SScissorTestState& ScissorState();
  SShadowMaterialData_PointLight_GoboMap& Data();
  const SShadowMaterialData_PointLight_GoboMap& GetData() const;

private:
  SScissorTestState mScissorState;
  SShadowMaterialData_PointLight_GoboMap mData;
};
CHECK_SIZEOF(CShadowMaterialData_PointLight_GoboMap, 0xa0);

class CShadowMaterialData_PointLight_ShadowMap final : public CShadowMaterialData {
public:
  CShadowMaterialData_PointLight_ShadowMap(EMaterialDataId id);
  ~CShadowMaterialData_PointLight_ShadowMap() override;
  EShadowMode GetShadowMode() const override;
  const SScissorTestState& GetScissorState() const override;

  SScissorTestState& ScissorState();
  SShadowMaterialData_PointLight_ShadowMap& Data();
  const SShadowMaterialData_PointLight_ShadowMap& GetData() const;

private:
  SScissorTestState mScissorState;
  SShadowMaterialData_PointLight_ShadowMap mData;
};
CHECK_SIZEOF(CShadowMaterialData_PointLight_ShadowMap, 0xf0);

// The sun's shadows are everywhere, so nothing is cut off.
class CShadowMaterialData_DirectionalLight_GoboMap final : public CShadowMaterialData {
public:
  CShadowMaterialData_DirectionalLight_GoboMap(EMaterialDataId id);
  ~CShadowMaterialData_DirectionalLight_GoboMap() override {}
  EShadowMode GetShadowMode() const override;

  SShadowMaterialData_DirectionalLight_GoboMap& Data();
  const SShadowMaterialData_DirectionalLight_GoboMap& GetData() const;

private:
  SShadowMaterialData_DirectionalLight_GoboMap mData;
};
CHECK_SIZEOF(CShadowMaterialData_DirectionalLight_GoboMap, 0x60);

class CShadowMaterialData_DirectionalLight_ShadowMap final : public CShadowMaterialData {
public:
  CShadowMaterialData_DirectionalLight_ShadowMap(EMaterialDataId id);
  ~CShadowMaterialData_DirectionalLight_ShadowMap() override;
  EShadowMode GetShadowMode() const override;

  SShadowMaterialData_DirectionalLight_ShadowMap& Data();
  const SShadowMaterialData_DirectionalLight_ShadowMap& GetData() const;

private:
  SShadowMaterialData_DirectionalLight_ShadowMap mData;
};
CHECK_SIZEOF(CShadowMaterialData_DirectionalLight_ShadowMap, 0x58);
