#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Particles/CCustomMaterialDataDescription.hpp"
#include "Kyoto/Particles/CParticleDescription.hpp"
#include "Kyoto/Particles/SVisorEffectDataDescription_MP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGenDescription;
class CSwooshDescription;

// An electric arc of the new engine, as the files describe it. The names of the members are guesses.
class CParticleElectric2Description : public CParticleDescription {
public:
  CParticleElectric2Description();
  ~CParticleElectric2Description() override;

  bool Compile(CBuildContext& ctx) override;
  void GetCustomMaterialDataPtrs(const CTextureTransformCustomMaterialDataDescription*& texture,
                                 const CCustomMaterialDataDescription*& data) const override;
  bool InitStaticRenderStateImpl(uint& flags, CParticleStaticRenderState& state) const override;
  bool IsInverseExposed() const override;
  int GetNumLengthwiseQuads() const override;

  bool ReferencesLight() const;
  static uint ResType();

  CElementTypeInt mLifetime;       // LIFE: a bolt's, in ticks
  CElementTypeInt mSystemLifetime; // SLIF
  CElementTypeReal mRate;          // GRAT
  CElementTypeInt mBoltCount;      // SCNT
  CElementTypeInt mSegmentCount;   // SSEG
  CElementTypeInt mSides;          // SIDE
  CElementTypeReal mLeftRadius;    // LRAD
  CElementTypeReal mRightRadius;   // RRAD
  CElementTypeReal mRadiusScale;   // RADS
  CElementTypeColor mColor;
  CElementTypeColor mNodeColor;      // NCLR
  CElementTypeInt mTextureSpan;      // TSPN
  CElementTypeEmitter mStartEmitter; // IEMT
  CElementTypeEmitter mEndEmitter;   // FEMT
  CElementTypeReal mAmplitude;       // AMPL
  CElementTypeReal mAmplitudeDelta;  // AMPD
  CElementTypeInt mBranchDepth;      // BDEP
  CElementTypeReal mAmplitudeFalloff; // AMDF
  CElementTypeInt mBranchNodeIndex;   // BNDI
  CElementTypeReal mBIDF;
  CElementTypeReal mBranchLength;           // BLEN
  CElementTypeReal mBranchLengthDifference; // BLDF
  CElementTypeReal mBranchAngle;            // BANG
  CElementTypeReal mBCFF;
  CElementTypeReal mSLFV;
  NEvaluator::SAddVarAddress mIntensityVar; // ITEN
  rstl::optional_object< TToken< CSwooshDescription > > mSwoosh;
  rstl::optional_object< TToken< CGenDescription > > mStartParticles; // GPSM
  rstl::optional_object< TToken< CGenDescription > > mEndParticles;   // EPSM
  rstl::single_ptr< CCustomMaterialDataDescription > mSystemCustomMaterialData;
  rstl::single_ptr< CCustomMaterialDataDescription > mParticleCustomMaterialData;
  rstl::single_ptr< CTextureTransformCustomMaterialDataDescription > mTextureTransforms;
  SVisorEffectDataDescription_MP1 mVisorEffect;
  int mLengthwiseQuads; // LWQD
  uchar mNormalFormat;  // NFOM
  NParticle::EBlendMode mBlendMode;
  float mSleepDistanceSq; // 0: it never sleeps
  bool mZERY;
  bool mTEXW;
  bool mZBUF;
  bool mFPLB;
  bool mLinksRadii; // LLRD
  bool mBLIT;
  bool mIsInverseExposed;
  rstl::single_ptr< CAddVarSystem > mSubParticleVars; // of each bolt's nodes
};
CHECK_SIZEOF(CParticleElectric2Description, 0x278);
CHECK_OFFSETOF(CParticleElectric2Description, mIntensityVar, 0x1c0);
CHECK_OFFSETOF(CParticleElectric2Description, mSwoosh, 0x1c4);
CHECK_OFFSETOF(CParticleElectric2Description, mSystemCustomMaterialData, 0x200);
CHECK_OFFSETOF(CParticleElectric2Description, mVisorEffect, 0x218);
CHECK_OFFSETOF(CParticleElectric2Description, mLinksRadii, 0x268);
