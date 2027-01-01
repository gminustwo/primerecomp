#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "MetroidPrime/CEffectMP1.hpp"
#include "rstl/rc_ptr.hpp"
#include "types.h"

class CColor4f;
class CElectricDescription;
class CGameArea;
class CGenDescription;
class CParticleGen;
class CParticleGenUpdateJobData;

// A particle effect that goes when it is over, or after 15 seconds.
class CExplosionMP1 : public CEffectMP1 {
public:
  // The names are guesses.
  enum EFlags {
    kF_Cold = 1, // in the thermal visor; hot otherwise
    kF_Unknown1 = 2,
    kF_DrawApartInThermal = 4, // by itself, in the thermal visor
    kF_DrawApartInXRay = 8,
    kF_FixedTimeStep = 0x10,
    kF_HideInXRay = 0x20,
  };

  CExplosionMP1(CStateManager& mgr, const TLockedToken< CGenDescription >& particle,
                CGameArea& area, const CEntityInfoMP1& info, const CTransform4f& xf, uint flags,
                const CVector3f& scale, const CColor4f& color);
  CExplosionMP1(CStateManager& mgr, const TLockedToken< CElectricDescription >& electric,
                CGameArea& area, const CEntityInfoMP1& info, const CTransform4f& xf, uint flags,
                const CVector3f& scale, const CColor4f& color);
  ~CExplosionMP1() override;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& planes) override;
  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  void CalculateRenderBounds() override;

  void WaitForParticleUpdateJobComplete();
  void QueueParticleUpdateJob(float dt);
  void OnParticleGenUpdateJobComplete(const CParticleGenUpdateJobData& data);
  uchar GetFaceReflectMode() const;
  bool GetFaceReflectParams(CColor4f& color, float& time) const;
  inline bool GetHasBounds() const { return mHasBounds; }

private:
  rstl::rc_ptr< CParticleGen > mParticle;
  rstl::rc_ptr< CParticleGen > mUpdatedParticle; // while a job has it
  bool mUpdating;                                // read and written by both threads
  CObjectId mParticleId;
  bool mDrawApartInThermal : 1;
  bool mHasBounds : 1;
  bool mDrawApartInXRay : 1;
  bool mFixedTimeStep : 1;
  bool mHideInXRay : 1;
  float mAge;

  friend struct SExplosionMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SExplosionMP1Layout {
  CHECK_OFFSETOF(CExplosionMP1, mParticle, 0x220);
  CHECK_OFFSETOF(CExplosionMP1, mUpdating, 0x240);
  CHECK_OFFSETOF(CExplosionMP1, mParticleId, 0x244);
  CHECK_OFFSETOF(CExplosionMP1, mAge, 0x258);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CExplosionMP1, 0x280);
