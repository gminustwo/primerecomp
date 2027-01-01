#include "Kyoto/Particles/CCollisionResponseData.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CDecalDescription.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"

static const int skResponseTypes = 116;

const EWeaponCollisionResponseTypes CCollisionResponseData::skWorldMaterialTable[32] = {
    kWCR_Default, kWCR_Unknown2, kWCR_Metal,   kWCR_Grass,   kWCR_Ice,     kWCR_Goo,
    kWCR_Metal,   kWCR_Wood,     kWCR_Grass,   kWCR_Lava,    kWCR_Lava,    kWCR_Ice,
    kWCR_Mud,     kWCR_Metal,    kWCR_Default, kWCR_Goo,     kWCR_Goo,     kWCR_Sand,
    kWCR_Default, kWCR_Default,  kWCR_Default, kWCR_Metal,   kWCR_Default, kWCR_Default,
    kWCR_Default, kWCR_Default,  kWCR_Default, kWCR_Default, kWCR_Default, kWCR_Default,
    kWCR_Default, kWCR_Default,
};

const CFactoryFnReturn CCollisionResponseData::FCollisionResponseDataFactory(
    const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size, IObjectStore* store) {
  const CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  const CChunkDescriptor chunk(in);
  CBuildContext ctx(tag, in, store, CBuildContext::kLC_Unknown0);
  CCollisionResponseData* const desc = LoadGeneratorDesc(ctx, in);
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CCollisionResponseData >(desc));
}

CCollisionResponseData* CCollisionResponseData::LoadGeneratorDesc(CBuildContext& ctx,
                                                                  CInputStream& in) {
  if (CParticleDataFactory::GetClassID(in) != 'CRSM') {
    return nullptr;
  }
  CCollisionResponseData* const data = NEW CCollisionResponseData;
  CreateCRSM(ctx, *data, in);
  return data;
}

bool CCollisionResponseData::CreateCRSM(CBuildContext& ctx, CCollisionResponseData& data,
                                        CInputStream& in) {
  data.mGeneratorTokens.assign(skResponseTypes,
                               rstl::optional_object< TToken< CGenDescription > >());
  data.mSoundEffectTokens.assign(skResponseTypes,
                                 rstl::optional_object< TToken< CAudioSoundEffect > >());
  data.mDecalTokens.assign(skResponseTypes,
                           rstl::optional_object< TToken< CDecalDescription > >());

  for (;;) {
    const uint id = CParticleDataFactory::GetClassID(in);
    CParticleDataFactory::GetInputHeader(ctx, in, id);
    if (data.CheckAndAddResourcesToResponse(id, ctx, in)) {
      continue;
    }

    switch (id) {
    case 'RNGE':
      CParticleDataFactory::GetClassID(in);
      data.mAudibleRange = CParticleDataFactory::GetReal(in);
      break;
    case 'FOFF':
      CParticleDataFactory::GetClassID(in);
      data.mAudibleFallOff = CParticleDataFactory::GetReal(in);
      break;
    case 'DVVN':
      data.mDVVN = in.ReadUint8();
      break;
    case '_END':
      return true;
    default:
      return false;
    }
  }
}

bool CCollisionResponseData::CheckAndAddResourcesToResponse(uint id, CBuildContext& ctx,
                                                            CInputStream& in) {
  if (CheckAndAddParticleSystemToResponse(id, ctx, in)) {
    return true;
  }
  if (CheckAndAddSoundFXToResponse(id, ctx, in)) {
    return true;
  }
  return CheckAndAddDecalToResponse(id, ctx, in);
}

CCollisionResponseData::CCollisionResponseData()
: mAudibleRange(50.f), mAudibleFallOff(0.2f), mDVVN(0) {}

CCollisionResponseData::~CCollisionResponseData() {}

uint CCollisionResponseData::ResType() { return 'CRSM'; }

bool CCollisionResponseData::CheckAndAddParticleSystemToResponse(uint id, CBuildContext& ctx,
                                                                 CInputStream& in) {
  static const uint skIds[skResponseTypes] = {
      'NODP', 'DEFS', 'CRTS', 'MTLS', 'GRAS', 'ICEE', 'GOOO', 'WODS', 'WATR', '1MUD', '1LAV',
      '1SAN', '1PRJ', '1DOR', 'DCHR', 'DCHS', 'DCSH', 'DENM', 'DESP', 'DESH', 'BTLE', 'WASP',
      'TALP', 'PTGM', 'SPIR', 'FPIR', 'FFLE', 'PARA', 'BMON', 'BFLR', 'PBOS', 'IBOS', '1SVA',
      '1RPR', '1MTR', '1PDS', '1FLB', '1DRN', '1MRE', 'CHOZ', 'JZAP', '1ISE', '1BSE', '1ATB',
      '1ATA', '1MPR', '1GRN', '1DKS', '1SND', '1MGD', '1SPW', '1SB1', 'BTSP', 'WWSP', 'TASP',
      'TGSP', 'SPSP', 'FPSP', 'FFSP', 'PSSP', 'BMSP', 'BFSP', 'PBSP', 'IBSP', '2SVA', '2RPR',
      '2MTR', '2PDS', '2FLB', '2DRN', '2MRE', 'CHSP', 'JZSP', '3ISE', '3BSE', '3ATB', '3ATA',
      '3MPR', '3GRN', '3DKS', '3SND', '3MGD', '3SPW', '3SB1', 'BTSH', 'WWSH', 'TASH', 'TGSH',
      'SPSH', 'FPSH', 'FFSH', 'PSSH', 'BMSH', 'BFSH', 'PBSH', 'IBSH', '3SVA', '3RPR', '3MTR',
      '3PDS', '3FLB', '3DRN', '3MRE', 'CHSH', 'JZSH', '5ISE', '5BSE', '5ATB', '5ATA', '5MPR',
      '5GRN', '5DKS', '5SND', '5MGD', '5SPW', '5SB1',
  };

  for (int i = 0; i < skResponseTypes; ++i) {
    if (skIds[i] == id) {
      AddParticleSystemToResponse(EWeaponCollisionResponseTypes(i), ctx, in);
      return true;
    }
  }
  return false;
}

bool CCollisionResponseData::CheckAndAddSoundFXToResponse(uint id, CBuildContext& ctx,
                                                          CInputStream& in) {
  static const uint skIds[skResponseTypes] = {
      'NSFX', 'DSFX', 'CSFX', 'MSFX', 'GRFX', 'ICFX', 'GOFX', 'WSFX', 'WTFX', '2MUD', '2LAV',
      '2SAN', '2PRJ', '2DOR', 'DCFX', 'DSF_', 'DSHX', 'DEFX', 'ESFX', 'SHFX', 'BEFX', 'WWFX',
      'TAFX', 'GTFX', 'SPFX', 'FPFX', 'FFFX', 'PAFX', 'BMFX', 'BFFX', 'PBFX', 'IBFX', '4SVA',
      '4RPR', '4MTR', '4PDS', '4FLB', '4DRN', '4MRE', 'CZFX', 'JZAS', '2ISE', '2BSE', '2ATB',
      '2ATA', '2MPR', '2GRN', '2DKS', '2SND', '2MGD', '2SPW', '2SB1', 'BSFX', 'WSF_', 'TSFX',
      'GSFX', 'SSFX', 'FSFX', 'SFFX', 'PSFX', 'MSF_', 'SBFX', 'PBSX', 'IBSX', '5SVA', '5RPR',
      '5MTR', '5PDS', '5FLB', '5DRN', '5MRE', 'CSF_', 'JZPS', '4ISE', '4BSE', '4ATB', '4ATA',
      '4MPR', '4GRN', '4DKS', '4SND', '4MGD', '4SPW', '4SB1', 'BHFX', 'WHFX', 'THFX', 'GHFX',
      'SHF_', 'FHFX', 'HFFX', 'PHFX', 'MHFX', 'HBFX', 'PBHX', 'IBHX', '6SVA', '6RPR', '6MTR',
      '6PDS', '6FLB', '6DRN', '6MRE', 'CHFX', 'JZHS', '6ISE', '6BSE', '6ATB', '6ATA', '6MPR',
      '6GRN', '6DKS', '6SND', '6MGD', '6SPW', '6SB1',
  };

  for (int i = 0; i < skResponseTypes; ++i) {
    if (skIds[i] == id) {
      AddSoundEffectToResponse(EWeaponCollisionResponseTypes(i), ctx, in);
      return true;
    }
  }
  return false;
}

bool CCollisionResponseData::CheckAndAddDecalToResponse(uint id, CBuildContext& ctx,
                                                        CInputStream& in) {
  static const uint skIds[] = {
      'NDCL', 'DDCL', 'CODL', 'MEDL', 'GRDL', 'ICDL', 'GODL', 'WODL',
      'WTDL', '3MUD', '3LAV', '3SAN', '3DOR', 'CHDL', 'ENDL',
  };

  for (int i = 0; i < int(sizeof(skIds) / sizeof(skIds[0])); ++i) {
    if (skIds[i] == id) {
      AddDecalToResponse(EWeaponCollisionResponseTypes(i), ctx, in);
      return true;
    }
  }
  return false;
}

bool CCollisionResponseData::AddParticleSystemToResponse(EWeaponCollisionResponseTypes type,
                                                         CBuildContext& ctx, CInputStream& in) {
  const rstl::optional_object< TToken< CGenDescription > > token =
      CParticleDataFactory::GetChildGeneratorDesc(ctx, in);
  if (token.valid()) {
    mGeneratorTokens[type] = token;
    mGeneratorTokens[type]->Lock();
    return true;
  }
  return false;
}

bool CCollisionResponseData::AddSoundEffectToResponse(EWeaponCollisionResponseTypes type,
                                                      CBuildContext& ctx, CInputStream& in) {
  const rstl::optional_object< TToken< CAudioSoundEffect > > token =
      CParticleDataFactory::GetSoundEffectToken(ctx, in);
  if (token.valid()) {
    mSoundEffectTokens[type] = token;
    mSoundEffectTokens[type]->Lock();
    return true;
  }
  return false;
}

static inline rstl::optional_object< TToken< CDecalDescription > >
GetDecalToken(CBuildContext& ctx, CInputStream& in) {
  const rstl::optional_object< CToken > token =
      CParticleDataFactory::GetToken(ctx, in, CDecalDescription::ResType());
  if (!token.valid()) {
    return rstl::optional_object< TToken< CDecalDescription > >();
  }
  return TToken< CDecalDescription >(*token);
}

bool CCollisionResponseData::AddDecalToResponse(EWeaponCollisionResponseTypes type,
                                                CBuildContext& ctx, CInputStream& in) {
  const rstl::optional_object< TToken< CDecalDescription > > token = GetDecalToken(ctx, in);
  if (token.valid()) {
    mDecalTokens[type] = token;
    mDecalTokens[type]->Lock();
    return true;
  }
  return false;
}

// The one for its kind of enemy, the one for any enemy or the usual one.
template < typename T >
static inline int FindResponse(const rstl::vector< rstl::optional_object< T > >& tokens,
                               EWeaponCollisionResponseTypes type) {
  int found = type;
  if (!tokens[found].valid()) {
    bool isEnemy = false;
    if (CCollisionResponseData::ResponseTypeIsEnemyNormal(type)) {
      found = kWCR_EnemyNormal;
      isEnemy = true;
    } else if (CCollisionResponseData::ResponseTypeIsEnemySpecial(type)) {
      found = kWCR_EnemySpecial;
      isEnemy = true;
    } else if (CCollisionResponseData::ResponseTypeIsEnemyShielded(type)) {
      found = kWCR_EnemyShielded;
      isEnemy = true;
    }
    if (isEnemy && !tokens[found].valid()) {
      found = kWCR_EnemyNormal;
    }
  }
  return found;
}

rstl::optional_object< TLockedToken< CGenDescription > >
CCollisionResponseData::GetParticleDescription(EWeaponCollisionResponseTypes type) const {
  int found = FindResponse(mGeneratorTokens, type);
  if (!mGeneratorTokens[found].valid() && found != kWCR_None) {
    found = kWCR_Default;
  }
  if (!mGeneratorTokens[found].valid()) {
    return rstl::optional_object< TLockedToken< CGenDescription > >();
  }
  return TLockedToken< CGenDescription >(*mGeneratorTokens[found]);
}

bool CCollisionResponseData::ResponseTypeIsEnemyNormal(EWeaponCollisionResponseTypes type) {
  return type >= kWCR_Unknown20 && type <= kWCR_Unknown50;
}

bool CCollisionResponseData::ResponseTypeIsEnemySpecial(EWeaponCollisionResponseTypes type) {
  return type >= kWCR_Unknown52 && type <= kWCR_Unknown82;
}

bool CCollisionResponseData::ResponseTypeIsEnemyShielded(EWeaponCollisionResponseTypes type) {
  return type >= kWCR_Unknown84 && type <= kWCR_Unknown114;
}

rstl::optional_object< TLockedToken< CAudioSoundEffect > >
CCollisionResponseData::GetSoundEffect(EWeaponCollisionResponseTypes type) const {
  int found = FindResponse(mSoundEffectTokens, type);
  if (!mSoundEffectTokens[found].valid()) {
    found = kWCR_Default;
  }
  if (!mSoundEffectTokens[found].valid()) {
    return rstl::optional_object< TLockedToken< CAudioSoundEffect > >();
  }
  return TLockedToken< CAudioSoundEffect >(*mSoundEffectTokens[found]);
}

rstl::optional_object< TLockedToken< CDecalDescription > >
CCollisionResponseData::GetDecalDescription(EWeaponCollisionResponseTypes type) const {
  if (!mDecalTokens[type].valid()) {
    return rstl::optional_object< TLockedToken< CDecalDescription > >();
  }
  return TLockedToken< CDecalDescription >(*mDecalTokens[type]);
}

float CCollisionResponseData::GetAudibleRange() const { return mAudibleRange; }

float CCollisionResponseData::GetAudibleFallOff() const { return mAudibleFallOff; }

EWeaponCollisionResponseTypes CCollisionResponseData::GetWorldCollisionResponseType(int material) {
  if (material >= 0 && material < 32) {
    return skWorldMaterialTable[material];
  }
  return kWCR_Default;
}
