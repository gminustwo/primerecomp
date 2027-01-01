#include "Kyoto/Particles/CParticleElectric2DataFactory.hpp"

#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "Kyoto/Particles/CParticleValues.hpp"
#include "Kyoto/Particles/CParticleVariables.hpp"
#include "Kyoto/Particles/CSwooshDescription.hpp"
#include "Kyoto/Particles/NParticle.hpp"
#include "Kyoto/Particles/NParticleDataFactoryUtils.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "rstl/algorithm.hpp"

using namespace NParticleDataFactoryUtils;

const CFactoryFnReturn CParticleElectric2DataFactory::FParticleElectric2DataFactory(
    const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size, IObjectStore* store) {
  const CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  const CChunkDescriptor chunk(in);
  CBuildContext ctx(tag, in, store, CBuildContext::kLC_Unknown0);
  CParticleElectric2Description* const desc = LoadGeneratorDesc(ctx, in);
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CParticleElectric2Description >(desc));
}

CParticleElectric2Description*
CParticleElectric2DataFactory::LoadGeneratorDesc(CBuildContext& ctx, CInputStream& in) {
  if (CParticleDataFactory::GetClassID(in) != 'ELC2') {
    return nullptr;
  }
  CParticleElectric2Description* const desc = NEW CParticleElectric2Description;
  ctx.SetDescription(desc);
  CreateELC2(ctx, desc, in);
  return desc;
}

bool CParticleElectric2DataFactory::CreateELC2(CBuildContext& ctx,
                                               CParticleElectric2Description* desc,
                                               CInputStream& in) {
  CObjectId materialInstance = CObjectId::Invalid();
  for (;;) {
    const uint id = CParticleDataFactory::GetClassID(in);
    CParticleDataFactory::GetInputHeader(ctx, in, id);
    switch (id) {
    case 'AMDF':
      desc->mAmplitudeFalloff = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'AMPD':
      desc->mAmplitudeDelta = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'AMPL':
      desc->mAmplitude = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'BANG':
      desc->mBranchAngle = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'BCFF':
      desc->mBCFF = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'BDEP':
      desc->mBranchDepth = CParticleDataFactory::GetIntElement(ctx, in);
      break;
    case 'BIDF':
      desc->mBIDF = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'BLDF':
      desc->mBranchLengthDifference = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'BLEN':
      desc->mBranchLength = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'BLIT':
      desc->mBLIT = CParticleDataFactory::GetBool(in);
      break;
    case 'BNDI':
      desc->mBranchNodeIndex = CParticleDataFactory::GetIntElement(ctx, in);
      break;
    case 'COLR':
      desc->mColor = ReadColorElement(ctx, in);
      break;
    case 'DDLN':
      in.ReadUint8();
      break;
    case 'DFOG':
      desc->mFogSet = CParticleDataFactory::GetBool(in);
      break;
    case 'DVVN':
      desc->x6a_ = in.ReadUint8();
      break;
    case 'EBDM':
      desc->mBlendMode = NParticle::electric2_blend_to_particle_blend(in.ReadInt8());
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
    case 'FPLB':
      desc->mFPLB = CParticleDataFactory::GetBool(in);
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
    case 'IEXP':
      desc->mIsInverseExposed = in.ReadBool();
      break;
    case 'INTR':
      desc->mGlobalRotation = CParticleDataFactory::GetRotationElement(ctx, in);
      break;
    case 'INTS':
      desc->mGlobalScale = CParticleDataFactory::GetVectorElement(ctx, in);
      break;
    case 'INTT':
      desc->mGlobalTranslation = CParticleDataFactory::GetVectorElement(ctx, in);
      break;
    case 'ITEN': {
      CElementTypeReal intensity = CParticleDataFactory::GetRealElement(ctx, in);
      const NEvaluator::EVarContext context =
          CParticleDataFactory::GetStorageGranularityForInputGranularity(
              intensity.get(), NEvaluator::EVarContext(ctx.mVarContext));
      desc->mIntensityVar = ctx.AddDefinedVar(context, NEvaluator::kVT_Real, 0x10, intensity.get());
      break;
    }
    case 'LIFE':
      desc->mLifetime = CParticleDataFactory::GetIntElement(ctx, in);
      break;
    case 'LLRD':
      desc->mLinksRadii = CParticleDataFactory::GetBool(in);
      break;
    case 'LRAD':
      desc->mLeftRadius = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'LWQD': {
      const int count = CParticleDataFactory::GetIntElementAsConst(
          rstl::string_l("NumLengthwiseQuads"), ctx, in, 1);
      desc->mLengthwiseQuads = rstl::max_val(rstl::min_val(count, 10), 1);
      break;
    }
    case 'MTIN':
      in.ReadUint8();
      materialInstance = CObjectId(in);
      break;
    case 'NCLR':
      desc->mNodeColor = ReadColorElement(ctx, in);
      break;
    case 'NFOM':
      desc->mNormalFormat = in.ReadUint8();
      break;
    case 'OSDM':
      desc->mPassOnShutdownMode = in.ReadBool();
      break;
    case 'PMTR':
      in.ReadUint8();
      desc->mParticleCustomMaterialData.reset(NEW CCustomMaterialDataDescription(NEvaluator::kVC_SubParticle, ctx, in));
      break;
    case 'PTAV':
    case 'SBAV':
    case 'SYAV':
      CParticleDataFactory::ReadAdditionalVariablesParticleInput(
          ctx, in, NEvaluator::EVarContext(ctx.mVarContext));
      break;
    case 'PVAR':
      desc->mVariables.reset(NEW CParticleVariablesDescription(ctx, in));
      ctx.mVariables = desc->mVariables.get();
      break;
    case 'RADS':
      desc->mRadiusScale = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'RRAD':
      desc->mRightRadius = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'SCNT':
      desc->mBoltCount = CParticleDataFactory::GetIntElement(ctx, in);
      break;
    case 'SHTM':
      desc->mShutdownMode = NParticle::EShutdownMode(in.ReadUint8());
      break;
    case 'SIDE':
      desc->mSides = CParticleDataFactory::GetIntElement(ctx, in);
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
    case 'SLVF':
      desc->mSLFV = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'SMTR':
      in.ReadUint8();
      desc->mSystemCustomMaterialData.reset(NEW CCustomMaterialDataDescription(NEvaluator::kVC_System, ctx, in));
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
    case 'TEXW':
      desc->mTEXW = CParticleDataFactory::GetBool(in);
      break;
    case 'TMTR':
      in.ReadUint8();
      desc->mTextureTransforms.reset(
          NEW CTextureTransformCustomMaterialDataDescription(NEvaluator::kVC_Particle, ctx, in));
      break;
    case 'TSPN':
      desc->mTextureSpan = CParticleDataFactory::GetIntElement(ctx, in);
      break;
    case 'VEBS':
      desc->mVisorEffect.mBloomScale = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'VEDT':
      desc->mVisorEffect.mDuration = CParticleDataFactory::GetIntElementAsConst(
          rstl::string_l("VisorEffectOverrideTimeTicks"), ctx, in, CParticleValues::skVisorEffectOverrideTimeTicks);
      break;
    case 'VEMC':
      desc->mVisorEffect.mInnerTint = CParticleDataFactory::GetColorElement(ctx, in, NEvaluator::EVarContext(0));
      break;
    case 'VESC':
      desc->mVisorEffect.mOuterTint = CParticleDataFactory::GetColorElement(ctx, in, NEvaluator::EVarContext(0));
      break;
    case 'VESM':
      desc->mVisorEffect.mSplatSize2 = CParticleDataFactory::GetRealElementAsConst(
          rstl::string_l("VisorEffectParticleMaxScale"), ctx, in, CParticleValues::skVisorEffectParticleMaxScale);
      break;
    case 'VESN':
      desc->mVisorEffect.mSplatSize1 = CParticleDataFactory::GetRealElementAsConst(
          rstl::string_l("VisorEffectParticleMinScale"), ctx, in, CParticleValues::skVisorEffectParticleMinScale);
      break;
    case 'VETC':
      desc->mVisorEffect.mTint = CParticleDataFactory::GetColorElement(ctx, in, NEvaluator::EVarContext(0));
      break;
    case 'WSTP':
      desc->mWaterSortMode = CParticleDataFactory::ConvertWaterSortMode(
          NParticle::EWaterSortMode(CParticleDataFactory::GetIntElementAsConst(
          rstl::string_l("WaterSortType"), ctx, in, -1)));
      break;
    case 'XFMD':
      desc->mTransformMode = NParticle::ETransformMode(
          CParticleDataFactory::GetIntElementAsConst(
          rstl::string_l("TransformMode"), ctx, in, NParticle::kTM_EmitterOnly));
      break;
    case 'ZBUF':
      desc->mZBUF = CParticleDataFactory::GetBool(in);
      break;
    case 'ZERY':
      desc->mZERY = CParticleDataFactory::GetBool(in);
      break;
    case '_END':
      if (desc->mSwoosh.valid() && materialInstance != gkInvalidAssetId) {
        desc->mSwoosh.clear();
      }
      desc->Compile(ctx);
      desc->InitRenderState(ctx, CObjectId(CObjectId::Invalid()), materialInstance);
      return true;
    default:
      return false;
    }
  }
}

// The particle factory only knows these effects by this function.
static CParticleDescription* const LoadElectric2(CBuildContext& ctx, CInputStream& in) {
  return CParticleElectric2DataFactory::LoadGeneratorDesc(ctx, in);
}

static const bool skIsRegistered = (CParticleDataFactory::SetElectric2LoadGeneratorDescFunc(LoadElectric2), true);
