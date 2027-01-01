#pragma once

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Basics/NHardwareContext.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/ExposureUsage.hpp"
#include "Kyoto/Math/CAABoxOptional.hpp"
#include "Kyoto/Math/CColor4i.hpp"
#include "Kyoto/Math/CCoords.hpp"
#include "Kyoto/Particles/CBoundsEval.hpp"
#include "Kyoto/Particles/CParticleDescription.hpp"
#include "Kyoto/Particles/CParticleExternalData.hpp"
#include "Kyoto/Particles/CParticlePooledArray.hpp"
#include "Kyoto/Particles/CParticleVariables.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "Kyoto/Particles/SVisorEffectData_MP1.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "rstl/list.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAudioEventInstanceData;
class CComponentDescription;
class CComponentInstance;
class CParticleGroupSceneNodeProxy;
class CParticleSceneNodeProxy;
class CParticleSystemParms;
class CRenderSceneNodeProxy;
class CSceneNodeProxy;
class CSceneProxy;
class CWarp;

typedef rstl::optional_object< SVisorEffectData_MP1 > SVisorEffectDataResult; // guess

// A running particle effect: the base of CElementGen and the others.
class CParticleGen {
public:
  enum ERecursive : int { kR_No, kR_Yes }; // a guess
  typedef CParticleGen* const (*TConstructElectric2)(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                     const TLockedToken< CParticleDescription >& desc,
                                                     const CParticleSystemParms& parms);

  CParticleGen(const rstl::ncrc_ptr< CSceneProxy >& scene,
               const TLockedToken< CParticleDescription >& description, uint resType,
               const CParticleSystemParms& parms);
  virtual ~CParticleGen();
  virtual const rstl::ncrc_ptr< CParticleGroupSceneNodeProxy >& GetGroupNodeProxy() const;
  virtual uint GetResType() const; // the result's type is a guess
  virtual CParticleGen* GetParent() const;
  virtual bool IsCParticleGen() const;
  virtual bool Update(double dt, NParticle::TUpdateFlags flags) = 0;
  virtual bool ShouldRender() const;
  virtual bool HasAnyParticlesRecursive() const;
  virtual int GetSystemCount() const;
  virtual int GetTotalParticlesCreated() const;
  virtual bool SystemHasLight() const;
  virtual bool GetSystemEnabled() const;
  virtual bool EnableSystem(bool enable);
  virtual bool EnableSystemLights(bool enable);
  virtual CAABoxOptional GetLightInfluenceBounds() const;
  virtual void EnableSystemNonParticleRenderComponents(bool enable);
  virtual bool SetParticleEmission(bool emit, ERecursive recursive);
  virtual bool GetParticleEmission() const;
  virtual bool ShutdownEffect();
  virtual bool ResumeEffect();
  virtual void ResetSystemTimeRecursive();
  virtual bool IsSystemDeletable() const;
  virtual bool SetModulationColor(const CColor4i& color, bool recursive);
  virtual const CColor4i& GetModulationColor() const;
  virtual void SetGeneratorRateScalar(float scale);
  virtual float GetGeneratorRateScalar() const;
  virtual void SetExternalDataSet(const CVector3f& translation, const CQuaternion& rotation,
                                  const CVector3f& scale, const CColor4f16& color, float time);
  virtual void SetExternalCoords(const CCoords& coords);
  virtual void SetExternalTranslation(const CVector3f& translation);
  virtual void SetExternalRotation(const CQuaternion& rotation);
  virtual void SetExternalScale(const CVector3f& scale);
  virtual CCoords GetExternalCoords() const;
  virtual void MPT_SetOrientation(const CTransform4f& xf) = 0;
  virtual void MPT_SetTranslation(const CVector3f& translation) = 0;
  virtual void MPT_SetGlobalOrientation(const CTransform4f& xf) = 0;
  virtual void MPT_SetGlobalTranslation(const CVector3f& translation) = 0;
  virtual void MPT_SetGlobalScale(const CVector3f& scale) = 0;
  virtual void MPT_SetLocalScale(const CVector3f& scale) = 0;
  virtual CTransform4f MPT_GetOrientation() const = 0;
  virtual const CVector3f& MPT_GetTranslation() const = 0;
  virtual CTransform4f MPT_GetGlobalOrientation() const = 0;
  virtual const CVector3f& MPT_GetGlobalTranslation() const = 0;
  virtual const CVector3f& MPT_GetGlobalScale() const = 0;
  virtual SVisorEffectDataResult MPT_GetVisorEffectData();
  virtual bool ForceParticleCreation(int count, bool recursive);
  virtual void DestroyEffect();
  virtual void DestroyParticles(ERecursive recursive);
  virtual NParticle::EBlendMode GetBlendMode() const;
  virtual uint GetDrawFlags() const;
  virtual void SetMaxLifetime(int ticks);
  virtual rstl::optional_object< double > GetSystemLifetime() const; // in ticks
  virtual void AddChildSystem(CParticleGen* child);
  virtual double GetEmitterTimeSeconds() const;
  virtual CAABox GetTransformedSleepBounds() const;
  virtual void AddModifier(CWarp* warp);
  virtual CParticleGen*
  ConstructChildParticleSystem(const TLockedToken< CParticleDescription >& description,
                               const CComponentDescription* component,
                               NEvaluator::CVarContext& ctx);
  virtual void ConstructChildSystemCoords(CParticleSystemParms& parms,
                                          NEvaluator::CVarContext& ctx) const;
  virtual bool UpdateChildSystems(double dt, NParticle::TUpdateFlags flags,
                                  NEvaluator::CVarContext& ctx);
  virtual bool GetSystemLightsEnabledFlag() const;
  virtual void AddChildSystemsToCollectionRecursive(
      const rstl::ncrc_ptr< CParticleGroupSceneNodeProxy >& group) const;
  virtual void DoShutdownBehavior(NParticle::EShutdownMode mode);
  virtual void DoResumeBehavior();
  virtual void EnableSystemDueToSleepDistance(bool enable);

  void SetupRenderProxies(const rstl::ncrc_ptr< CSceneProxy >& scene, const CParticleSystemParms& parms);
  void ReleaseNodeProxies();
  void OnDelete();
  void InitAdditionalEval();
  const CObjectId& GetAssetId() const;
  const CObjectId& GetRequesterId() const;
  void ShutdownEffectInstantlyWithRecursiveOverride(NParticle::EShutdownMode mode);
  void UpdateEnabledStateForRenderComponents();
  bool PassDrawFlags() const;
  void AddChildSystemWithEventData(CParticleGen* child, CComponentInstance* component);
  void CreateAudioEventsForCurrentTime(int lifetime);
  void CreateAudioEventInstance(const CToken& description);
  void UpdateCountdownTimerForShutdown();
  double CalculateUpdateTicksRequired(NEvaluator::CVarContext& ctx, double dt, const CElementTypeReal& scale) const;
  float GetDistanceSquaredToCamera(const NEvaluator::CVarContext& ctx) const;
  const CParticleGen* GetTopMostParentGenericSystem() const;
  rstl::ncrc_ptr< CRenderSceneNodeProxy > RenderProxy();
  CTransform4f BuildCombinedSystemEmitterTransform() const;

  static void Initialize();
  static int GetTotalParticleSystemsAliveCount();
  static void SetConstructElectric2Func(TConstructElectric2 func);
  static uint GetGlobalDrawFlags();
  static uint GetGlobalDrawMask();

  // Of whatever kind the description is.
  static CParticleGen* ConstructNewParticleSystem(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                  const TLockedToken< CParticleDescription >& description,
                                                  const CParticleSystemParms& parms);

  static const CTransform4f& GetCameraTransformById(int id); // of the state manager
  static void SetCameraTransformById(const CTransform4f& xf, int id);
  static const CTransform4f& GetCameraTransform(const NEvaluator::CVarContext& ctx);
  static const CVector3f& GetDominantLightDirectionById(int id);
  static void SetDominantLightDirectionById(const CVector3f& direction, int id);
  static void SetInverseExposure(float exposure, float other);
  static float GetInverseExposure(EExposureUsage usage);
  static void SetGPUAvailability(float availability);
  static float GetGPUAvailability();
  static void SetHardwareMode(NHardwareContext::EMode mode);
  static NHardwareContext::EMode GetHardwareMode();

  // The game inlines these; the names are guesses.
  inline const CAABoxOptional& GetRenderBounds() const { return mBoundsEval->GetBounds(); }
  inline const TLockedToken< CParticleDescription >& GetDescription() const { return mDescription; }
  inline const TParticlePtrArray< CParticleGen >& GetChildren() const { return mChildren; }
  inline const CParticleVariables& GetParticleVariables() const { return mParticleVariables; }
  inline CParticleVariables& ParticleVariables() { return mParticleVariables; }

  template < typename T >
  inline T& GetVar(const NEvaluator::SAddVarAddress& address) const { // one of the system's
    return *reinterpret_cast< T* >(&mVars.get()[address.mPlace]);
  }

  // The elements read these. The names are guesses.
  TLockedToken< CParticleDescription > mDescription;
  uint mResType;
  uint mSeed;
  CRandom16 mRandom;
  int mTime; // in ticks
  double mTimeLeft; // what is less than a tick
  TParticlePooledPtr< float > mVars;
  int mVarCount;
  rstl::intrusive_ptr< CParticleExternalData > mExternalData;
  CParticleGen* mParent;
  NEvaluator::CVarContext* mVarContext; // while there is one
  TParticlePtrArray< CParticleGen > mChildren;
  TParticlePtrArray< CComponentInstance > mComponents;
  TParticlePtrArray< CAudioEventInstanceData > mAudioEvents;
  CColor4i mModulationColor;
  float mUpdateTimeOffset;
  NParticle::EShutdownMode mShutdownMode;
  int mShutdownTimer; // -1: none
  ushort xa0_0_ : 1;
  ushort xa0_1_ : 1;
  ushort mDeletable : 1;
  ushort mEmit : 1;
  ushort mEnabled : 1;
  ushort mMirrored : 1;
  ushort mUsesGroupNode : 1;
  ushort mNoGroupNode : 1;
  ushort mFogMode : 1;
  ushort xa1_1_ : 1;
  ushort mHasParticleVars : 1;
  ushort mHasParticleVarUpdates : 1;
  ushort mNeedsInit : 1; // of its variables
  ushort xa1_5_ : 3;
  rstl::single_ptr< CBoundsEval > mBoundsEval;
  uint mDrawFlags;
  uint mOwnerId;
  CObjectId mAreaAssetId;
  rstl::ncrc_ptr< CParticleGroupSceneNodeProxy > mGroupNode;
  rstl::ncrc_ptr< CParticleSceneNodeProxy > mNode;
  CRenderSceneNodeProxy* mRenderNode; // one of these two
  CModelLightingData mLighting;
  CParticleVariables mParticleVariables;
  rstl::list< CWarp* > mModifiers;
};
CHECK_SIZEOF(CParticleGen, 0x138);
CHECK_OFFSETOF(CParticleGen, mVars, 0x38);
CHECK_OFFSETOF(CParticleGen, mVarContext, 0x58);
CHECK_OFFSETOF(CParticleGen, mBoundsEval, 0xa8);
CHECK_OFFSETOF(CParticleGen, mNode, 0xd8);
