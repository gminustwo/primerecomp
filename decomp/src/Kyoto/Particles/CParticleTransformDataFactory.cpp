#include "Kyoto/Particles/CParticleTransformDataFactory.hpp"

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"
#include "Kyoto/Particles/CParticleTransformDesc.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "rstl/single_ptr.hpp"

CParticleTransformDesc* CParticleTransformDataFactory::LoadCustomDesc() {
  rstl::single_ptr< CParticleTransformDesc > desc(NEW CParticleTransformDesc);
  {
    CBuildContext ctx(CBuildContext::kMI_Yes);
    ctx.SetDescription(desc.get());
    desc->mTransformMode = NParticle::kTM_Unknown6;
    if (!desc->Compile(ctx)) {
      return nullptr;
    }
    desc->InitRenderState(ctx, CObjectId::Invalid(), CObjectId::Invalid());
  }
  return desc.release();
}

CParticleTransformDesc* CParticleTransformDataFactory::LoadGeneratorDesc(CBuildContext& ctx, CInputStream& in) {
  if (CParticleDataFactory::GetClassID(in) != 'XFRM') {
    return nullptr;
  }
  const bool isLegacy = CParticleDataFactory::DoLegacySystemCheck(ctx, in);
  CParticleTransformDesc* const desc = NEW CParticleTransformDesc;
  desc->mIsLegacy = isLegacy;
  ctx.SetDescription(desc);
  CParticleDataFactory::GetAssetId(in);

  // Variables of the effect, by their numbers.
  const auto addReal = [&](int id) {
    ctx.AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Real, id,
                      CParticleDataFactory::GetRealElement(ctx, in).get());
  };
  const auto addVector = [&](int id) {
    ctx.AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Vector, id,
                      CParticleDataFactory::GetVectorElement(ctx, in).get());
  };
  const auto addRotation = [&](int id) {
    ctx.AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Rotation, id,
                      CParticleDataFactory::GetRotationElement(ctx, in).get());
  };
  const auto addInt = [&](int id) {
    ctx.AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Int, id,
                      CParticleDataFactory::GetIntElement(ctx, in).get());
  };
  const auto addColor = [&](int id) {
    ctx.AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Color, id,
                      CParticleDataFactory::GetColorElement(ctx, in, NEvaluator::EVarContext(-1)).get());
  };

  while (true) {
    switch (CParticleDataFactory::GetClassID(in)) {
    case 'DVVN':
      desc->x6a_ = in.ReadUint8();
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
    case 'RSV0':
      addRotation(0);
      break;
    case 'RSV1':
      addRotation(1);
      break;
    case 'RSV2':
      addRotation(2);
      break;
    case 'RSV3':
      addRotation(3);
      break;
    case 'SVC0':
      addColor(0);
      break;
    case 'SVC1':
      addColor(1);
      break;
    case 'SVI0':
      addInt(0);
      break;
    case 'SVI1':
      addInt(1);
      break;
    case 'SVR0':
      addReal(0);
      break;
    case 'SVR1':
      addReal(1);
      break;
    case 'SVR2':
      addReal(2);
      break;
    case 'SVR3':
      addReal(3);
      break;
    case 'SVR4':
      addReal(4);
      break;
    case 'SVV0':
      addVector(0);
      break;
    case 'SVV1':
      addVector(1);
      break;
    case 'SVV2':
      addVector(2);
      break;
    case 'SVV3':
      addVector(3);
      break;
    case 'SVV4':
      addVector(4);
      break;
    case '_END':
      if (!desc->Compile(ctx)) {
        delete desc;
        return nullptr;
      }
      return desc;
    default:
      delete desc;
      return nullptr;
    }
  }
}

const CFactoryFnReturn FParticleTransformFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                                 IObjectStore* store) {
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  const CChunkDescriptor chunk(in);
  CBuildContext ctx(tag, in, store, CBuildContext::kLC_Unknown0);
  CParticleTransformDesc* const desc = CParticleTransformDataFactory::LoadGeneratorDesc(ctx, in);
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CParticleTransformDesc >(desc));
}

const SFactoryDefinition FParticleTransformFactoryDef = {&FParticleTransformFactory, 0,
                                                         CParticleTransformDesc::ResType()};
