#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Math/CCoords.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleTransformDesc.hpp"
#include "rstl/shared_ptr.hpp"
#include "types.h"

// Moves the effects it has, which can follow a place that someone else moves.
class CParticleTransform : public CParticleGen {
public:
  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(15), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

  CParticleTransform(const rstl::ncrc_ptr< CSceneProxy >& scene,
                     const TLockedToken< CParticleTransformDesc >& description,
                     const CParticleSystemParms& parms);
  ~CParticleTransform() override;

  bool Update(double dt, NParticle::TUpdateFlags flags) override;
  void MPT_SetOrientation(const CTransform4f& xf) override;
  void MPT_SetTranslation(const CVector3f& translation) override;
  void MPT_SetGlobalOrientation(const CTransform4f& xf) override;
  void MPT_SetGlobalTranslation(const CVector3f& translation) override;
  void MPT_SetGlobalScale(const CVector3f& scale) override;
  void MPT_SetLocalScale(const CVector3f& scale) override;
  CTransform4f MPT_GetOrientation() const override;
  const CVector3f& MPT_GetTranslation() const override;
  CTransform4f MPT_GetGlobalOrientation() const override;
  const CVector3f& MPT_GetGlobalTranslation() const override;
  const CVector3f& MPT_GetGlobalScale() const override;
  void AddChildSystem(CParticleGen* child) override;
  bool UpdateChildSystems(double dt, NParticle::TUpdateFlags flags,
                          NEvaluator::CVarContext& ctx) override;
  virtual void Render();

  void TickSystem(NEvaluator::CVarContext& ctx);
  void SetSharedCoords(const rstl::strong_ptr< CCoords >& coords);
  void Internal_CopySharedPtrData();

private:
  const CParticleTransformDesc* mTransformDesc;
  rstl::strong_ptr< CCoords > mSharedCoords;
};
CHECK_SIZEOF(CParticleTransform, 0x150);
