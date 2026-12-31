#include "Kyoto/Particles/CWeaponDescription.hpp"

#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CCollisionResponseData.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CSwooshDescription.hpp"
#include "rstl/algorithm.hpp"

template < typename T > static inline void Destroy(T& element) {
  delete element.get();
  element = T(nullptr);
}

CWeaponDescription::CWeaponDescription()
: mIORN(nullptr)
, mINRT(nullptr)
, mIVEC(nullptr)
, mPSOV(nullptr)
, mPSRV(nullptr)
, mPSVM(nullptr)
, mPSLT(nullptr)
, mPSCL(nullptr)
, mPCOL(nullptr)
, mPOFS(nullptr)
, mOFST(nullptr)
, mB1TX(nullptr)
, mB1PO(nullptr)
, mB1CL(nullptr)
, mB1SE(nullptr)
, mB1RT(nullptr)
, mB2TX(nullptr)
, mB2PO(nullptr)
, mB2CL(nullptr)
, mB2SE(nullptr)
, mB2RT(nullptr)
, mTTEX(nullptr)
, mTLPO(nullptr)
, mTSCL(nullptr)
, mTECL(nullptr)
, mTSZE(nullptr)
, mTLEN(nullptr)
, mDVVN(0)
, mAPSO(false)
, mHOMG(false)
, mBEAM(false)
, mDP1C(false)
, mAP11(false)
, mSPS1(false)
, mDP2C(false)
, mAP21(false)
, mSPS2(false)
, mAS11(false)
, mAS12(false)
, mAS13(false)
, mTCND(true)
, mEELT(false)
, mEWTR(true)
, mLWTR(true)
, mSWTR(true)
, mFC60(false)
, mRWPE(false)
, mVMD2(false)
, mRB1A(true)
, mRB2A(true)
, mRTLA(true)
, mSREL(false)
, mBHBT(true)
, mTRAT(nullptr)
, mFADS(nullptr)
, mFADD(nullptr)
, mDOP1(0)
, mDOP2(1)
, mDOS1(2)
, mDOS2(3)
, mDOS3(4)
, mRNGE(nullptr)
, mFOFF(nullptr) {}

CWeaponDescription::~CWeaponDescription() {
  Destroy(mIVEC);
  Destroy(mIORN);
  Destroy(mINRT);
  Destroy(mPSVM);
  Destroy(mPSOV);
  Destroy(mPSRV);
  Destroy(mPSLT);
  Destroy(mPSCL);
  Destroy(mPCOL);
  Destroy(mPOFS);
  Destroy(mOFST);
  Destroy(mB1TX);
  Destroy(mB1PO);
  Destroy(mB1CL);
  Destroy(mB1SE);
  Destroy(mB1RT);
  Destroy(mB2TX);
  Destroy(mB2PO);
  Destroy(mB2CL);
  Destroy(mB2SE);
  Destroy(mB2RT);
  Destroy(mTTEX);
  Destroy(mTLPO);
  Destroy(mTSCL);
  Destroy(mTECL);
  Destroy(mTSZE);
  Destroy(mTLEN);
  Destroy(mTRAT);
  Destroy(mFADS);
  Destroy(mFADD);
  Destroy(mRNGE);
  Destroy(mFOFF);
}

int CWeaponDescription::GetWaterSortMode() const { return 0; }

float CWeaponDescription::GetSortBias() const { return 0.0f; }

bool CWeaponDescription::GetRenderInDepthPass() const { return false; }

bool CWeaponDescription::GatherInputs(CElementDep::TInputs& inputs) {
  mIORN.AccumulateToInputList(inputs);
  mINRT.AccumulateToInputList(inputs);
  mIVEC.AccumulateToInputList(inputs);
  mPSOV.AccumulateToInputList(inputs);
  mPSRV.AccumulateToInputList(inputs);
  mPSVM.AccumulateToInputList(inputs);
  mPSLT.AccumulateToInputList(inputs);
  mPSCL.AccumulateToInputList(inputs);
  mPCOL.AccumulateToInputList(inputs);
  mPOFS.AccumulateToInputList(inputs);
  mOFST.AccumulateToInputList(inputs);
  mB1TX.AccumulateToInputList(inputs);
  mB1PO.AccumulateToInputList(inputs);
  mB1CL.AccumulateToInputList(inputs);
  mB1SE.AccumulateToInputList(inputs);
  mB1RT.AccumulateToInputList(inputs);
  mB2TX.AccumulateToInputList(inputs);
  mB2PO.AccumulateToInputList(inputs);
  mB2CL.AccumulateToInputList(inputs);
  mB2SE.AccumulateToInputList(inputs);
  mB2RT.AccumulateToInputList(inputs);
  mTTEX.AccumulateToInputList(inputs);
  mTLPO.AccumulateToInputList(inputs);
  mTSCL.AccumulateToInputList(inputs);
  mTECL.AccumulateToInputList(inputs);
  mTSZE.AccumulateToInputList(inputs);
  mTLEN.AccumulateToInputList(inputs);
  mTRAT.AccumulateToInputList(inputs);
  mFADS.AccumulateToInputList(inputs);
  mFADD.AccumulateToInputList(inputs);
  mRNGE.AccumulateToInputList(inputs);
  mFOFF.AccumulateToInputList(inputs);
  return true;
}

void CElementTypeBase::AccumulateToInputList(CElementDep::TInputs& inputs) {
  if (mElement != nullptr) {
    const uint count = inputs.size();
    if (count + 1 > uint(inputs.capacity())) {
      inputs.reserve(rstl::max_val(count / 4, 4u) + ulong(inputs.capacity()));
    }
    inputs.push_back(mElement);
  }
}

bool CWeaponDescription::Compile(CBuildContext&) {
  CElementDep::TInputs inputs;
  GatherInputs(inputs);
  for (IElement* const element : inputs) {
    if (element != nullptr && element->GetDep() == nullptr) {
      element->InitInputs(nullptr);
    }
  }
  ClearCompile(inputs);
  return true;
}

bool CWeaponDescription::ClearCompile(const CElementDep::TInputs& inputs) {
  for (IElement* const element : inputs) {
    if (element != nullptr) {
      element->ClearCompile();
    }
  }
  return true;
}
