#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Particles/IElement.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CAudioSoundEffect;
class CBuildContext;
class CCollisionResponseData;
class CGenDescription;
class CSwooshDescription;

// A projectile, as the files describe it. The names of the members are the ones in the files.
class CWeaponDescription {
public:
  CWeaponDescription();
  virtual ~CWeaponDescription();
  virtual int GetWaterSortMode() const;
  virtual float GetSortBias() const;
  virtual bool GetRenderInDepthPass() const;

  bool GatherInputs(CElementDep::TInputs& inputs);
  bool Compile(CBuildContext& ctx);
  bool ClearCompile(const CElementDep::TInputs& inputs);

  inline bool GetHOMG() const { return mHOMG; }
  inline const CElementTypeVector& GetIVEC() const { return mIVEC; }
  inline const CElementTypeReal& GetTRAT() const { return mTRAT; }
  inline bool GetEWTR() const { return mEWTR; } // goes on when it gets into water
  inline bool GetSWTR() const { return mSWTR; } // makes splashes
  // Its explosion goes on by a 60th of a second with each frame, however long the frame is.
  inline bool Get_xe1_17() const { return mFC60; }
  inline const rstl::optional_object< TToken< CAudioSoundEffect > >& GetPJFX() const { return mPSFX; }
  inline const rstl::optional_object< TToken< CGenDescription > >& Get_x100() const { return mAPSM; }

private:
  friend class CProjectileWeapon;
  friend class CProjectileWeaponDataFactory;

  CElementTypeVector mIORN;
  CElementTypeRotation mINRT;
  CElementTypeVector mIVEC;
  CElementTypeVector mPSOV;
  CElementTypeRotation mPSRV;
  CElementTypeVelocityMod mPSVM;
  CElementTypeInt mPSLT;
  CElementTypeVector mPSCL;
  CElementTypeColor mPCOL;
  CElementTypeVector mPOFS;
  CElementTypeVector mOFST;
  CElementTypeTexture mB1TX; // the two beams
  CElementTypeVector mB1PO;
  CElementTypeColor mB1CL;
  CElementTypeReal mB1SE;
  CElementTypeReal mB1RT;
  CElementTypeTexture mB2TX;
  CElementTypeVector mB2PO;
  CElementTypeColor mB2CL;
  CElementTypeReal mB2SE;
  CElementTypeReal mB2RT;
  CElementTypeTexture mTTEX; // the trail
  CElementTypeVector mTLPO;
  CElementTypeColor mTSCL;
  CElementTypeColor mTECL;
  CElementTypeReal mTSZE;
  CElementTypeReal mTLEN;
  uchar mDVVN;
  bool mAPSO : 1;
  bool mHOMG : 1;
  bool mBEAM : 1;
  bool mDP1C : 1;
  bool mAP11 : 1;
  bool mSPS1 : 1;
  bool mDP2C : 1;
  bool mAP21 : 1;
  bool mSPS2 : 1;
  bool mAS11 : 1;
  bool mAS12 : 1;
  bool mAS13 : 1;
  bool mTCND : 1;
  bool mEELT : 1;
  bool mEWTR : 1;
  bool mLWTR : 1;
  bool mSWTR : 1;
  bool mFC60 : 1;
  bool mRWPE : 1;
  bool mVMD2 : 1;
  bool mRB1A : 1;
  bool mRB2A : 1;
  bool mRTLA : 1;
  bool mSREL : 1;
  bool mBHBT : 1;
  CElementTypeReal mTRAT;
  CElementTypeReal mFADS;
  CElementTypeReal mFADD;
  rstl::optional_object< TToken< CGenDescription > > mAPSM; // a plasma beam's own particles
  rstl::optional_object< TToken< CGenDescription > > mAPS2;
  rstl::optional_object< TToken< CSwooshDescription > > mASW1;
  rstl::optional_object< TToken< CSwooshDescription > > mASW2;
  rstl::optional_object< TToken< CSwooshDescription > > mASW3;
  rstl::optional_object< CToken > mOHEF; // its model
  rstl::optional_object< TToken< CCollisionResponseData > > mCOLR;
  rstl::optional_object< TToken< CAudioSoundEffect > > mPSFX; // what it sounds like in flight
  uchar mDOP1;
  uchar mDOP2;
  uchar mDOS1;
  uchar mDOS2;
  uchar mDOS3;
  CElementTypeReal mRNGE;
  CElementTypeReal mFOFF;

  friend struct SWeaponDescriptionLayout;
};
CHECK_SIZEOF(CWeaponDescription, 0x1b8);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SWeaponDescriptionLayout {
  CHECK_OFFSETOF(CWeaponDescription, mTRAT, 0xe8);
  CHECK_OFFSETOF(CWeaponDescription, mPSFX, 0x18c);
  CHECK_OFFSETOF(CWeaponDescription, mRNGE, 0x1a8);
};
#pragma clang diagnostic pop
