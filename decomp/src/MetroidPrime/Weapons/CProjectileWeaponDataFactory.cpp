#include "MetroidPrime/Weapons/CProjectileWeaponDataFactory.hpp"

#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CCollisionResponseData.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"
#include "Kyoto/Particles/CSwooshDescription.hpp"
#include "Kyoto/Particles/CWeaponDescription.hpp"
#include "Kyoto/Particles/NParticleDataFactoryUtils.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"

using namespace NParticleDataFactoryUtils;

const CFactoryFnReturn CProjectileWeaponDataFactory::FProjectileWeaponDataFactory(
    const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size, IObjectStore* store) {
  const CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  const CChunkDescriptor chunk(in);
  CBuildContext ctx(tag, in, store, CBuildContext::kLC_Unknown0);
  CWeaponDescription* const desc = LoadGeneratorDesc(ctx, in);
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CWeaponDescription >(desc));
}

CWeaponDescription* CProjectileWeaponDataFactory::LoadGeneratorDesc(CBuildContext& ctx,
                                                                    CInputStream& in) {
  if (CParticleDataFactory::GetClassID(in) != 'WPSM') {
    return nullptr;
  }
  CWeaponDescription* const desc = NEW CWeaponDescription;
  CreateWPSM(ctx, desc, in);
  return desc;
}

static inline rstl::optional_object< TToken< CCollisionResponseData > >
GetCollisionResponseToken(CBuildContext& ctx, CInputStream& in) {
  const rstl::optional_object< CToken > token =
      CParticleDataFactory::GetToken(ctx, in, CCollisionResponseData::ResType());
  if (!token.valid()) {
    return {};
  }
  return TToken< CCollisionResponseData >(*token);
}

bool CProjectileWeaponDataFactory::CreateWPSM(CBuildContext& ctx, CWeaponDescription* desc,
                                              CInputStream& in) {
  for (;;) {
    const uint id = CParticleDataFactory::GetClassID(in);
    CParticleDataFactory::GetInputHeader(ctx, in, id);
    switch (id) {
    case 'AP11':
      desc->mAP11 = CParticleDataFactory::GetBool(in);
      break;
    case 'AP21':
      desc->mAP21 = CParticleDataFactory::GetBool(in);
      break;
    case 'APS2':
      SetToken(desc->mAPS2, CParticleDataFactory::GetChildGeneratorDesc(ctx, in));
      break;
    case 'APSM':
      SetToken(desc->mAPSM, CParticleDataFactory::GetChildGeneratorDesc(ctx, in));
      break;
    case 'APSO':
      desc->mAPSO = CParticleDataFactory::GetBool(in);
      break;
    case 'AS11':
      desc->mAS11 = CParticleDataFactory::GetBool(in);
      break;
    case 'AS12':
      desc->mAS12 = CParticleDataFactory::GetBool(in);
      break;
    case 'AS13':
      desc->mAS13 = CParticleDataFactory::GetBool(in);
      break;
    case 'ASW1':
      SetToken(desc->mASW1, CParticleDataFactory::GetSwooshGeneratorDesc(ctx, in));
      break;
    case 'ASW2':
      SetToken(desc->mASW2, CParticleDataFactory::GetSwooshGeneratorDesc(ctx, in));
      break;
    case 'ASW3':
      SetToken(desc->mASW3, CParticleDataFactory::GetSwooshGeneratorDesc(ctx, in));
      break;
    case 'B1CL':
      desc->mB1CL = ReadColorElement(ctx, in);
      break;
    case 'B1PO':
      desc->mB1PO = CParticleDataFactory::GetVectorElement(ctx, in);
      break;
    case 'B1RT':
      desc->mB1RT = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'B1SE':
      desc->mB1SE = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'B1TX':
      desc->mB1TX = ReadTexture(ctx, in);
      break;
    case 'B2CL':
      desc->mB2CL = ReadColorElement(ctx, in);
      break;
    case 'B2PO':
      desc->mB2PO = CParticleDataFactory::GetVectorElement(ctx, in);
      break;
    case 'B2RT':
      desc->mB2RT = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'B2SE':
      desc->mB2SE = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'B2TX':
      desc->mB2TX = ReadTexture(ctx, in);
      break;
    case 'BEAM':
      desc->mBEAM = CParticleDataFactory::GetBool(in);
      break;
    case 'BHBT':
      desc->mBHBT = CParticleDataFactory::GetBool(in);
      break;
    case 'COLR':
      SetToken(desc->mCOLR, GetCollisionResponseToken(ctx, in));
      break;
    case 'DOP1':
      desc->mDOP1 = in.ReadUint8();
      break;
    case 'DOP2':
      desc->mDOP2 = in.ReadUint8();
      break;
    case 'DOS1':
      desc->mDOS1 = in.ReadUint8();
      break;
    case 'DOS2':
      desc->mDOS2 = in.ReadUint8();
      break;
    case 'DOS3':
      desc->mDOS3 = in.ReadUint8();
      break;
    case 'DP1C':
      desc->mDP1C = CParticleDataFactory::GetBool(in);
      break;
    case 'DP2C':
      desc->mDP2C = CParticleDataFactory::GetBool(in);
      break;
    case 'DVVN':
      desc->mDVVN = in.ReadUint8();
      break;
    case 'EELT':
      desc->mEELT = CParticleDataFactory::GetBool(in);
      break;
    case 'EWTR':
      desc->mEWTR = CParticleDataFactory::GetBool(in);
      break;
    case 'FADD':
      desc->mFADD = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'FADS':
      desc->mFADS = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'FC60':
      desc->mFC60 = CParticleDataFactory::GetBool(in);
      break;
    case 'FOFF':
      desc->mFOFF = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'HOMG':
      desc->mHOMG = CParticleDataFactory::GetBool(in);
      break;
    case 'INRT':
      desc->mINRT = CParticleDataFactory::GetRotationElement(ctx, in);
      break;
    case 'IORN':
      desc->mIORN = CParticleDataFactory::GetVectorElement(ctx, in);
      break;
    case 'IVEC':
      desc->mIVEC = CParticleDataFactory::GetVectorElement(ctx, in);
      break;
    case 'LWTR':
      desc->mLWTR = CParticleDataFactory::GetBool(in);
      break;
    case 'OFST':
      desc->mOFST = CParticleDataFactory::GetVectorElement(ctx, in);
      break;
    case 'OHEF':
      SetToken(desc->mOHEF, CParticleDataFactory::GetModelToken(ctx, in));
      break;
    case 'PCOL':
      desc->mPCOL = ReadColorElement(ctx, in);
      break;
    case 'PJFX':
      if (CParticleDataFactory::GetClassID(in) != 'NONE') {
        in.ReadUint32();
      }
      break;
    case 'POFS':
      desc->mPOFS = CParticleDataFactory::GetVectorElement(ctx, in);
      break;
    case 'PSCL':
      desc->mPSCL = CParticleDataFactory::GetVectorElement(ctx, in);
      break;
    case 'PSFX':
      SetToken(desc->mPSFX, CParticleDataFactory::GetSoundEffectToken(ctx, in));
      break;
    case 'PSLT':
      desc->mPSLT = CParticleDataFactory::GetIntElement(ctx, in);
      break;
    case 'PSOV':
      desc->mPSOV = CParticleDataFactory::GetVectorElement(ctx, in);
      break;
    case 'PSRV':
      desc->mPSRV = CParticleDataFactory::GetRotationElement(ctx, in);
      break;
    case 'PSVM':
      desc->mPSVM = CParticleDataFactory::GetModVectorElement(ctx, in);
      break;
    case 'RB1A':
      desc->mRB1A = CParticleDataFactory::GetBool(in);
      break;
    case 'RB2A':
      desc->mRB2A = CParticleDataFactory::GetBool(in);
      break;
    case 'RNGE':
      desc->mRNGE = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'RTLA':
      desc->mRTLA = CParticleDataFactory::GetBool(in);
      break;
    case 'RWPE':
      desc->mRWPE = CParticleDataFactory::GetBool(in);
      break;
    case 'SPS1':
      desc->mSPS1 = CParticleDataFactory::GetBool(in);
      break;
    case 'SPS2':
      desc->mSPS2 = CParticleDataFactory::GetBool(in);
      break;
    case 'SREL':
      desc->mSREL = CParticleDataFactory::GetBool(in);
      break;
    case 'SWTR':
      desc->mSWTR = CParticleDataFactory::GetBool(in);
      break;
    case 'TCND':
      desc->mTCND = CParticleDataFactory::GetBool(in);
      break;
    case 'TECL':
      desc->mTECL = ReadColorElement(ctx, in);
      break;
    case 'TLEN':
      desc->mTLEN = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'TLPO':
      desc->mTLPO = CParticleDataFactory::GetVectorElement(ctx, in);
      break;
    case 'TRAT':
      desc->mTRAT = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'TSCL':
      desc->mTSCL = ReadColorElement(ctx, in);
      break;
    case 'TSZE':
      desc->mTSZE = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'TTEX':
      desc->mTTEX = ReadTexture(ctx, in);
      break;
    case 'VISI':
      in.ReadUint8();
      break;
    case 'VMD2':
      desc->mVMD2 = CParticleDataFactory::GetBool(in);
      break;
    case '_END':
      desc->Compile(ctx);
      return true;
    default:
      return false;
    }
  }
}
