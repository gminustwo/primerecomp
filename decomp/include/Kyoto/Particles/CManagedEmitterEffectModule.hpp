#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Particles/CEffectModule.hpp"

class CManagedEmitterEffectModule : public CEffectModule {
public:
  CManagedEmitterEffectModule(const CToken& desc, const NScriptEffect::STransformEffectInfo& info,
                              const IParticleRenderNodeBuilder* builder);

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(0xf), nullptr);
  }
  static inline void* operator new(size_t, void* at) { return at; }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

  static CManagedEmitterEffectModule* Create(const CObjectId& particle, const CObjectId& area,
                                             const NScriptEffect::STransformEffectInfo& info,
                                             const IParticleRenderNodeBuilder* builder);
  bool Update(float dt, const CEntityGOC& entity, const CStateManager& mgr) override;
  bool Update(float dt, const CTransform4f& xf, const CStateManager& mgr) override;
};
CHECK_SIZEOF(CManagedEmitterEffectModule, 0x110);
