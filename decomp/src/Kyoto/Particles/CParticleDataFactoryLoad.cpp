#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CElectricDescription.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"
#include "Kyoto/Particles/CParticleElectricDataFactory.hpp"
#include "Kyoto/Particles/CParticleSwooshDataFactory.hpp"
#include "Kyoto/Particles/CSwooshDescription.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"

// CParticleDataFactory: whole effects, with those that they start.

static CParticleDataFactory::TLoadGeneratorDesc sLoadElectric2Desc;

void CParticleDataFactory::SetElectric2LoadGeneratorDescFunc(TLoadGeneratorDesc load) {
  sLoadElectric2Desc = load;
}

const CFactoryFnReturn CParticleDataFactory::ElementGenFactory(const CObjectTag& tag,
                                                               const rstl::auto_ptr< uchar >& data,
                                                               int size, IObjectStore* store) {
  const CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  const CChunkDescriptor chunk(in);
  CBuildContext ctx(tag, in, store, CBuildContext::kLC_Unknown0);
  CGenDescription* const desc = LoadGeneratorDesc(ctx, in, kLC_Yes);
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CGenDescription >(desc));
}

CGenDescription* CParticleDataFactory::LoadGeneratorDesc(CBuildContext& ctx, CInputStream& in,
                                                         ELoadChildren loadChildren) {
  if (GetClassID(in) != 'GPSM') {
    return nullptr;
  }
  in.ReadUint8();
  const CObjectId id(in);
  const uint type = in.ReadUint32();
  CGenDescription* const desc = NEW CGenDescription(NParticle::EPrimitiveType(type - 1));
  desc->mIsLegacy = false;
  ctx.mDescription = desc;
  if (!CreateGPSM(ctx, in, desc, id)) {
    delete desc;
    return nullptr;
  }
  if (loadChildren == kLC_Yes) {
    LoadChildren(ctx, in, desc);
  }
  return desc;
}

void CParticleDataFactory::LoadChildren(CBuildContext& ctx, CInputStream& in,
                                        CGenDescription* desc) {
  const int count = in.ReadInt32();
  if (count <= 0) {
    return;
  }
  rstl::vector< TLockedToken< CParticleDescription > >& tokens = desc->mChildSystems.mTokens;
  tokens.reserve(count);
  {
    const CMemory::COverrideAllocationHintPusher hint(IAllocator::EHint(0x100));
    ctx.mChildren.reserve(count);
  }
  for (int i = 0; i < count; ++i) {
    const CObjectId id(in);
    CObjectTag tag;
    CParticleDescription* child = nullptr;
    switch (in.ReadUint32(CInputStream::kRA_Peek)) {
    case 'GPSM':
      tag = CObjectTag('GENP', id, ctx.mTag.GetRequester(), nullptr);
      ctx.mChildren.emplace_back(CBuildContext::kPIC_Yes, tag, ctx);
      child = LoadGeneratorDesc(ctx.mChildren.back(), in, kLC_No);
      break;
    case 'SWSH':
      tag = CObjectTag('SWSH', id, ctx.mTag.GetRequester(), nullptr);
      ctx.mChildren.emplace_back(CBuildContext::kPIC_Yes, tag, ctx);
      child = CParticleSwooshDataFactory::LoadGeneratorDesc(ctx.mChildren.back(), in);
      break;
    case 'ELSM':
      tag = CObjectTag('ELSM', id, ctx.mTag.GetRequester(), nullptr);
      ctx.mChildren.emplace_back(CBuildContext::kPIC_Yes, tag, ctx);
      child = CParticleElectricDataFactory::LoadGeneratorDesc(ctx.mChildren.back(), in);
      break;
    case 'ELC2':
      tag = CObjectTag('ELC2', id, ctx.mTag.GetRequester(), nullptr);
      ctx.mChildren.emplace_back(CBuildContext::kPIC_Yes, tag, ctx);
      child = sLoadElectric2Desc(ctx.mChildren.back(), in);
      break;
    }
    tokens.emplace_back(child, tag);
  }

  desc->InitAllChildSystemTokens(ctx, tokens);
  for (const TLockedToken< CParticleDescription >& token : tokens) {
    if (token->mType == NParticle::kPT_Element) {
      static_cast< CGenDescription* >(*token)->InitAllChildSystemTokens(ctx, tokens);
    }
  }
}
