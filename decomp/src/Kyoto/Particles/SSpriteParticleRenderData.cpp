#include "Kyoto/Particles/SSpriteParticleRenderData.hpp"

#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticle.hpp"
#include "Kyoto/Particles/SUVData.hpp"

inline SSpriteParticleRenderData::SSpriteParticleRenderData()
: mCount(0)
, mIntensity(1.f)
, mUVs{CParticleValues::skDefaultUVs, CParticleValues::skDefaultUVs}
, mTextureGather(nullptr) {}

SSpriteParticleRenderData::~SSpriteParticleRenderData() {}

SSpriteParticleRenderData* SSpriteParticleRenderData::New(const CGenDescription& description, int maxParticles) {
  const uchar textures = description.mParticle.mRender.mParticleTextures;
  const int textureCount = (textures & 1) + (textures >> 1);
  const int size = (int(sizeof(NParticle::CParticle)) + textureCount * 5 * int(sizeof(SUVElementSet))) * maxParticles +
                   int(sizeof(SSpriteParticleRenderData)) + 0x40;
  void* const memory = CMemoryPooled::AllocPooled(size_t(long(size)), false, IAllocator::ECategory(15), nullptr);
  CBasics::FastZeroMemory(memory, 0x20);
  SSpriteParticleRenderData* const data = new (memory) SSpriteParticleRenderData;
  data->mMaxParticles = maxParticles;
  data->mSize = size;
  data->mParticleTextures = textures;
  data->mOwnTexture = (textures >> 1) & 1;
  data->mUVStrides[0] = data->mUVStrides[1] = uchar(textureCount * 5);
  switch (textures) {
  case 1:
  case 2:
    data->mTextureGather = &TextureGatherOne;
    break;
  case 3:
    data->mTextureGather = &TextureGatherTwo;
    break;
  }
  data->mParticles = reinterpret_cast< NParticle::CParticle* >((size_t(data + 1) + 0x1f) & ~size_t(0x1f));
  return data;
}

void SSpriteParticleRenderData::TextureGatherTwo(SSpriteParticleRenderData* data, int offset, int count,
                                                 const NParticle::SUVData* uvs) {
  float* out = reinterpret_cast< float* >(reinterpret_cast< uchar* >(data->mParticles) + offset);
  data->mUVs[0] = out;
  data->mUVs[1] = out + 5;
  const float* uv = uvs->mUV;
  const float* indUV = uvs->mIndUV;
  for (int i = 0; i < count; ++i) {
    reinterpret_cast< SUVElementSet* >(out)[0] = *reinterpret_cast< const SUVElementSet* >(uv);
    reinterpret_cast< SUVElementSet* >(out)[1] = *reinterpret_cast< const SUVElementSet* >(indUV);
    out += data->mUVStrides[0];
    uv += uvs->mUVStride;
    indUV += uvs->mIndUVStride;
  }
}

void SSpriteParticleRenderData::TextureGatherOne(SSpriteParticleRenderData* data, int offset, int count,
                                                 const NParticle::SUVData* uvs) {
  float* out = reinterpret_cast< float* >(reinterpret_cast< uchar* >(data->mParticles) + offset);
  data->mUVs[data->mOwnTexture] = out;
  const float* uv = (&uvs->mUV)[data->mOwnTexture];
  for (int i = 0; i < count; ++i) {
    *reinterpret_cast< SUVElementSet* >(out) = *reinterpret_cast< const SUVElementSet* >(uv);
    out += data->mUVStrides[data->mOwnTexture];
    uv += (&uvs->mUVStride)[data->mOwnTexture];
  }
}

void fast_aligned_copy(void* dest, int size, const void* src) {
  struct SBlock {
    ulong mWords[4];
  };
  SBlock* to = static_cast< SBlock* >(dest);
  const SBlock* from = static_cast< const SBlock* >(src);
  for (int i = 0; i < (size + 0x1f) >> 5; ++i) {
    *to++ = *from++;
  }
}

void SSpriteParticleRenderData::GatherData(int count, const NParticle::CParticle* particles,
                                           const NParticle::SUVData* uvs) {
  const int size = count * int(sizeof(NParticle::CParticle));
  mCount = count;
  fast_aligned_copy(mParticles, size, particles);
  if (mTextureGather != nullptr) {
    mTextureGather(this, size, count, uvs);
  }
}
