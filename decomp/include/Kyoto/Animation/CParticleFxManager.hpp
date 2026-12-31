#pragma once

#include "Kyoto/Animation/CFxManager.hpp"
#include "Kyoto/Particles/CParticleExternalData.hpp"
#include "Kyoto/Particles/IParticleChar.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CActorInfoProxy;
class CChar;
class CColor4f;
class CParticleGen;
class CSceneProxy;

// A particle effect that an animation started. The names of the fields are guesses.
class CParticleFxInst : public CFxInst {
public:
  bool StartPrior(CChar& chr); // whether it could be started again

  static int Destruct_Func(CFxManager* manager, const uchar* ops, CFxInst* inst);
  static int UpdateEffect_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data);
  static int Stop_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data);
  static int ConstructEffect_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data);

  inline CParticleGen* GetGen() const { return mGen; }

private:
  friend class CParticleFxManager;

  CParticleGen* mGen;
};
CHECK_SIZEOF(CParticleFxInst, 0x20);

// What effects are told about the character's skeleton.
class CCharParticleIf : public IParticleChar {
public:
  inline CCharParticleIf(CChar& chr) : mChar(&chr) {}

  int GetBoneId(const CStringHashedCase& name, bool mirrored) const override;
  int GetBoolId(const CStringHashedCase& name) const override;
  bool GetBool(bool* out, int id) const override;
  bool GetBoneLocation(CVector3f* out, int id) const override;
  bool GetBoneRotation(CQuaternion* out, int id) const override;

private:
  CChar* mChar;
};
CHECK_SIZEOF(CCharParticleIf, 0x10);

// The particle effects of a character. The names of the fields are guesses.
class CParticleFxManager : public CFxManager {
public:
  CParticleFxManager(const CCharInfo& info, CChar& chr);
  ~CParticleFxManager();

  static int NewInstance_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data);
  // What to do with one of the same group that is there already.
  static int ResumePrior_Func(const uchar* ops, NFxOp::SFxContext* ctx, CFxManager* manager);
  static int UsePrior_Func(const uchar* ops, NFxOp::SFxContext* ctx, CFxManager* manager);
  static int StopPrior_Func(const uchar* ops, NFxOp::SFxContext* ctx, CFxManager* manager);
  static int KillPrior_Func(const uchar* ops, NFxOp::SFxContext* ctx, CFxManager* manager);
  static int IgnorePrior_Func(const uchar* ops, NFxOp::SFxContext* ctx, CFxManager* manager);

  void SetActorProxy(CActorInfoProxy* proxy);
  bool SetActive(bool active);
  bool KeepOnlyDeathEffects();
  bool SetModulationColorAllActiveEffects(const CColor4f& color);
  bool IsDeletable() const;

  // The game inlines these; the names are guesses.
  inline CParticleFxInst* GetInst(int i) const { return static_cast< CParticleFxInst* >(mInsts[i]); }
  inline const rstl::ncrc_ptr< CSceneProxy >& GetScene() const { return mScene; }
  inline const rstl::intrusive_ptr< CParticleExternalData >& GetExternalData() const { return mExternalData; }

private:
  rstl::ncrc_ptr< CSceneProxy > mScene;
  CActorInfoProxy* mActorInfoProxy;
  rstl::intrusive_ptr< CParticleExternalData > mExternalData;
  rstl::single_ptr< CCharParticleIf > mCharIf;
};
CHECK_SIZEOF(CParticleFxManager, 0x48);
