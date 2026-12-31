#include "Kyoto/Graphics/CShader.hpp"

#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"

CShader::CShader() : mShaderCore(CGraphicsServerDevice::CreateShaderCore()) {}

CShader::~CShader() { CShader::Destroy(); }

bool CShader::Destroy() {
  if (mShaderCore.get() != nullptr) {
    CGraphicsServerDevice::DestroyShaderCore(*this, *mShaderCore);
  }
  return true;
}

bool CShader::BindInstance(CGraphicsDeviceContext& context, const CShaderMaterial& material) {
  return mShaderCore->SetupForInstance(context, *this, material);
}

void CShader::SetShaderHash(ulong hash) { mShaderHash = hash; }

ulong CShader::GetShaderHash() const { return *mShaderHash; }

CShaderCore* CShader::ShaderCore() { return mShaderCore.get(); }

const CShaderCore* CShader::GetShaderCore() const { return mShaderCore.get(); }

bool CShader::SetupForCache(CGraphicsDeviceContext& context, const CShaderMaterial& material,
                            CGraphicsConstantBufferToken& buffer, uint slot) const {
  return mShaderCore->SetupForCache(context, *this, material, buffer, slot);
}

bool CShader::LoadAdditionalDataFromStream_AnyThread(CInputStream&) { return true; }
