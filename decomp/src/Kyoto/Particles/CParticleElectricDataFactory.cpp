#include "Kyoto/Particles/CParticleElectricDataFactory.hpp"

#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CElectricDescription.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"
#include "Kyoto/Particles/CSwooshDescription.hpp"
#include "Kyoto/Particles/NParticleDataFactoryUtils.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"

using namespace NParticleDataFactoryUtils;

const CFactoryFnReturn CParticleElectricDataFactory::FParticleElectricDataFactory(
    const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size, IObjectStore* store) {
  const CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  const CChunkDescriptor chunk(in);
  CBuildContext ctx(tag, in, store, CBuildContext::kLC_Unknown0);
  CElectricDescription* const desc = LoadGeneratorDesc(ctx, in);
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CElectricDescription >(desc));
}

CElectricDescription* CParticleElectricDataFactory::LoadGeneratorDesc(CBuildContext& ctx,
                                                                      CInputStream& in) {
  if (CParticleDataFactory::GetClassID(in) != 'ELSM') {
    return nullptr;
  }
  CElectricDescription* const desc = NEW CElectricDescription;
  ctx.SetDescription(desc);
  CreateELSM(ctx, desc, in);
  return desc;
}

bool CParticleElectricDataFactory::CreateELSM(CBuildContext& ctx, CElectricDescription* desc,
                                              CInputStream& in) {
  for (;;) {
    const uint id = CParticleDataFactory::GetClassID(in);
    CParticleDataFactory::GetInputHeader(ctx, in, id);
    switch (id) {
    case 'AMPD':
      desc->mAmplitudeDelta = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'AMPL':
      desc->mAmplitude = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'COLR':
      desc->mColor = ReadColorElement(ctx, in);
      break;
    case 'DVVN':
      desc->x6a_ = in.ReadUint8();
      break;
    case 'EPSM': {
      const auto token = CParticleDataFactory::GetChildGeneratorDesc(ctx, in);
      if (token.valid()) {
        SetToken(desc->mEndParticles, token);
      }
      break;
    }
    case 'FEMT':
      desc->mEndEmitter = CParticleDataFactory::GetEmitterElement(ctx, in);
      break;
    case 'GPSM': {
      const auto token = CParticleDataFactory::GetChildGeneratorDesc(ctx, in);
      if (token.valid()) {
        SetToken(desc->mStartParticles, token);
      }
      break;
    }
    case 'GRAT':
      desc->mRate = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'IEMT':
      desc->mStartEmitter = CParticleDataFactory::GetEmitterElement(ctx, in);
      break;
    case 'LCL1':
      desc->mLineColor1 = ReadColorElement(ctx, in);
      break;
    case 'LCL2':
      desc->mLineColor2 = ReadColorElement(ctx, in);
      break;
    case 'LCL3':
      desc->mLineColor3 = ReadColorElement(ctx, in);
      break;
    case 'LIFE':
      desc->mLifetime = CParticleDataFactory::GetIntElement(ctx, in);
      break;
    case 'LWD1':
      desc->mLineWidth1 = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'LWD2':
      desc->mLineWidth2 = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'LWD3':
      desc->mLineWidth3 = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'LWDS':
      desc->x148_ = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'OSDM':
      desc->mPassOnShutdownMode = in.ReadBool();
      break;
    case 'SCNT':
      desc->mLineCount = CParticleDataFactory::GetIntElement(ctx, in);
      break;
    case 'SHTM':
      desc->mShutdownMode = NParticle::EShutdownMode(in.ReadUint8());
      break;
    case 'SLDS': {
      const float distance = CParticleDataFactory::GetRealElementAsConst(
          rstl::string_l("SleepDistance"), ctx, in, 0.0f);
      desc->mSleepDistanceSq = distance * distance;
      break;
    }
    case 'SLIF':
      desc->mSystemLifetime = CParticleDataFactory::GetIntElement(ctx, in);
      break;
    case 'SSEG':
      desc->mSegmentCount = CParticleDataFactory::GetIntElement(ctx, in);
      break;
    case 'SSWH': {
      const auto token = CParticleDataFactory::GetSwooshGeneratorDesc(ctx, in);
      if (token.valid()) {
        SetToken(desc->mSwoosh, token);
      }
      break;
    }
    case 'WSTP':
      desc->mWaterSortMode = CParticleDataFactory::ConvertWaterSortMode(
          NParticle::EWaterSortMode(CParticleDataFactory::GetIntElementAsConst(
          rstl::string_l("WaterSortType"), ctx, in, -1)));
      break;
    case 'ZERY':
      desc->mZERY = CParticleDataFactory::GetBool(in);
      break;
    case '_END':
      desc->Compile(ctx);
      return true;
    default:
      return false;
    }
  }
}
