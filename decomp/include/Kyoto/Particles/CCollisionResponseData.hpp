#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "MetroidPrime/Weapons/WeaponTypes.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAudioSoundEffect;
class CBuildContext;
class CDecalDescription;
class CGenDescription;
class CInputStream;
class CObjectTag;
class IObjectStore;

// What a weapon shows and sounds like when it hits.
class CCollisionResponseData {
public:
  CCollisionResponseData();
  ~CCollisionResponseData();

  static const CFactoryFnReturn FCollisionResponseDataFactory(const CObjectTag& tag,
                                                              const rstl::auto_ptr< uchar >& data,
                                                              int size, IObjectStore* store);
  static CCollisionResponseData* LoadGeneratorDesc(CBuildContext& ctx, CInputStream& in);
  static bool CreateCRSM(CBuildContext& ctx, CCollisionResponseData& data, CInputStream& in);

  static uint ResType();
  // By the ground's lowest material.
  static EWeaponCollisionResponseTypes GetWorldCollisionResponseType(int material);
  static bool ResponseTypeIsEnemyNormal(EWeaponCollisionResponseTypes type);
  static bool ResponseTypeIsEnemySpecial(EWeaponCollisionResponseTypes type);
  static bool ResponseTypeIsEnemyShielded(EWeaponCollisionResponseTypes type);

  rstl::optional_object< TLockedToken< CGenDescription > >
  GetParticleDescription(EWeaponCollisionResponseTypes type) const;
  rstl::optional_object< TLockedToken< CAudioSoundEffect > >
  GetSoundEffect(EWeaponCollisionResponseTypes type) const;
  rstl::optional_object< TLockedToken< CDecalDescription > >
  GetDecalDescription(EWeaponCollisionResponseTypes type) const;
  float GetAudibleRange() const;
  float GetAudibleFallOff() const;

private:
  // Whether the id names a resource.
  bool CheckAndAddResourcesToResponse(uint id, CBuildContext& ctx, CInputStream& in);
  bool CheckAndAddParticleSystemToResponse(uint id, CBuildContext& ctx, CInputStream& in);
  bool CheckAndAddSoundFXToResponse(uint id, CBuildContext& ctx, CInputStream& in);
  bool CheckAndAddDecalToResponse(uint id, CBuildContext& ctx, CInputStream& in);
  bool AddParticleSystemToResponse(EWeaponCollisionResponseTypes type, CBuildContext& ctx,
                                   CInputStream& in);
  bool AddSoundEffectToResponse(EWeaponCollisionResponseTypes type, CBuildContext& ctx,
                                CInputStream& in);
  bool AddDecalToResponse(EWeaponCollisionResponseTypes type, CBuildContext& ctx,
                          CInputStream& in);

  static const EWeaponCollisionResponseTypes skWorldMaterialTable[32];

  rstl::vector< rstl::optional_object< TToken< CGenDescription > > > mGeneratorTokens;
  rstl::vector< rstl::optional_object< TToken< CAudioSoundEffect > > > mSoundEffectTokens;
  rstl::vector< rstl::optional_object< TToken< CDecalDescription > > > mDecalTokens;
  float mAudibleRange;
  float mAudibleFallOff;
  uchar mDVVN; // read and never used, as in CDecalDescription
};
CHECK_SIZEOF(CCollisionResponseData, 0x40);
