#include "Kyoto/Particles/CDecalDataFactory.hpp"

#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CDecalDescription.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"
#include "Kyoto/Particles/NParticleDataFactoryUtils.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"

using namespace NParticleDataFactoryUtils;

const CFactoryFnReturn CDecalDataFactory::FDecalDataFactory(const CObjectTag& tag,
                                                            const rstl::auto_ptr< uchar >& data,
                                                            int size, IObjectStore* store) {
  const CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  const CChunkDescriptor chunk(in);
  CBuildContext ctx(tag, in, store, CBuildContext::kLC_Unknown0);
  CDecalDescription* const desc = LoadGeneratorDesc(ctx, in);
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CDecalDescription >(desc));
}

CDecalDescription* CDecalDataFactory::LoadGeneratorDesc(CBuildContext& ctx, CInputStream& in) {
  if (CParticleDataFactory::GetClassID(in) != 'DPSM') {
    return nullptr;
  }

  CDecalDescription* const desc = NEW CDecalDescription;
  SDecalDescriptionContext context;
  for (;;) {
    const uint id = CParticleDataFactory::GetClassID(in);
    CParticleDataFactory::GetInputHeader(ctx, in, id);
    switch (id) {
    // The three pictures of the older games' decals: read and thrown away.
    case '1LFT':
    case '2LFT':
    case '3LFT':
      delete CParticleDataFactory::GetIntElement(ctx, in).get();
      break;
    case '1SZE':
    case '2SZE':
    case '3SZE':
    case '1ROT':
    case '2ROT':
    case '3ROT':
    case '1ERO':
    case '2ERO':
    case '3ERO':
      delete CParticleDataFactory::GetRealElement(ctx, in).get();
      break;
    case '1OFF':
    case '2OFF':
    case '3OFF':
      delete CParticleDataFactory::GetVectorElement(ctx, in).get();
      break;
    case '1CLR':
    case '2CLR':
    case '3CLR':
      delete ReadColorElement(ctx, in).get();
      break;
    case '1TEX':
    case '2TEX':
    case '3TEX':
      delete ReadTexture(ctx, in).get();
      break;
    case '1ADD':
    case '2ADD':
    case '3ADD':
      CParticleDataFactory::GetBool(in);
      break;

    case 'MSTL':
      desc->mMSTL = CParticleDataFactory::GetIntElement(ctx, in);
      break;
    case 'MSTR':
      desc->mMSTR = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'MSTW':
      desc->mMSTW = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'MSTH':
      desc->mMSTH = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'DUL1':
      desc->mDUL1 = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'DUL2':
      desc->mDUL2 = CParticleDataFactory::GetRealElement(ctx, in);
      break;
    case 'MTIN': {
      const signed char layer = in.ReadInt8();
      context.mMaterials[layer] = CObjectId(in);
      break;
    }
    case 'SMTR': {
      const signed char layer = in.ReadInt8();
      desc->mLayers[layer].mCustomData.reset(
          NEW CCustomMaterialDataDescription(NEvaluator::kVC_System, ctx, in));
      break;
    }
    case 'TMTR': {
      const signed char layer = in.ReadInt8();
      desc->mLayers[layer].mTextureTransforms.reset(
          NEW CTextureTransformCustomMaterialDataDescription(NEvaluator::kVC_System, ctx, in));
      break;
    }

    case 'DMDL': {
      const rstl::optional_object< CToken > token = CParticleDataFactory::GetModelToken(ctx, in);
      if (token.valid()) {
        SetToken(desc->mDMDL, token);
      }
      break;
    }
    case 'DLFT':
      desc->mDLFT = CParticleDataFactory::GetIntElement(ctx, in);
      break;
    case 'DMOP':
      desc->mDMOP = CParticleDataFactory::GetVectorElement(ctx, in);
      break;
    case 'DMRT':
      desc->mDMRT = CParticleDataFactory::GetVectorElement(ctx, in);
      break;
    case 'DMSC':
      desc->mDMSC = CParticleDataFactory::GetVectorElement(ctx, in);
      break;
    case 'DMCL':
      desc->mDMCL = ReadColorElement(ctx, in);
      break;
    case 'DMAB':
      desc->mDMAB = CParticleDataFactory::GetBool(in);
      break;
    case 'DMOO':
      desc->mDMOO = CParticleDataFactory::GetBool(in);
      break;
    case 'DVVN':
      desc->mDVVN = in.ReadUint8();
      break;

    case '_END':
      desc->Compile(ctx, context);
      return desc;
    default:
      return desc;
    }
  }
}
