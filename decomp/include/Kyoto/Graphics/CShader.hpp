#pragma once

#include "Kyoto/Graphics/CShaderCore.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsConstantBufferToken;
class CGraphicsDeviceContext;
class CInputStream;
class CShaderMaterial;
class IShaderVariableBinder;

// A program of the graphics card. What comes after it gives it its variables.
class CShader {
public:
  CShader();
  virtual ~CShader();
  virtual bool Destroy();
  // False when the material misses something.
  virtual bool BindShaderVariables(const CShaderMaterial& material,
                                   IShaderVariableBinder& binder) const = 0;
  virtual bool BindShaderVariables_IgnoreFailure(const CShaderMaterial& material,
                                                 IShaderVariableBinder& binder) const = 0;
  virtual bool LoadAdditionalDataFromStream_AnyThread(CInputStream& in);

  bool BindInstance(CGraphicsDeviceContext& context, const CShaderMaterial& material);
  bool SetupForCache(CGraphicsDeviceContext& context, const CShaderMaterial& material,
                     CGraphicsConstantBufferToken& buffer, uint slot) const;

  void SetShaderHash(ulong hash);
  ulong GetShaderHash() const;

  CShaderCore* ShaderCore();
  const CShaderCore* GetShaderCore() const;

private:
  rstl::single_ptr< CShaderCore > mShaderCore;
  rstl::optional_object< ulong > mShaderHash;
};
CHECK_SIZEOF(CShader, 0x20);
