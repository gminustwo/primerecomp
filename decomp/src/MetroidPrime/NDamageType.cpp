#include "MetroidPrime/NDamageType.hpp"

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDamageTypeAmount.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDamageTypeVulnerabilities.hpp"

static const CDataEnumValue skGeneric(0xe31ae0ec);
static const CDataEnumValue skGenericNoDamageReaction(0x9d899e7a);
static const CDataEnumValue skCreatureRanged(0x5afe07dd);
static const CDataEnumValue skCreatureChainLightning(0xba387781);
static const CDataEnumValue skCreatureShockLoop(0x85874bc3);
static const NDamageType::TDamageAmount skZeroDamage = {};

namespace NDamageType {
ulong create_damage_source_bit_field(const SLdrDamageSourceFlags& flags) {
  return ulong(flags.x3_) | ulong(flags.x4_) << 1 | ulong(flags.x2_) << 2 | ulong(flags.x0_) << 3 |
         ulong(flags.x6_) << 4 | ulong(flags.x1_) << 5 | ulong(flags.x5_) << 6;
}


const CDataEnumValue& AttackType_Generic() { return skGeneric; }

const CDataEnumValue& AttackType_Generic_NoDamageReaction() { return skGenericNoDamageReaction; }

const CDataEnumValue& AttackType_Creature_Ranged() { return skCreatureRanged; }

const CDataEnumValue& AttackType_Creature_ChainLightning() { return skCreatureChainLightning; }

const CDataEnumValue& AttackType_Creature_ShockLoop() { return skCreatureShockLoop; }

const TDamageAmount& get_zero_damage() { return skZeroDamage; }

// The loader's numbers are floats.
TDamageAmount create_damage_type_amount_from_ldr(const SLdrDamageTypeAmount& ldr) {
  TDamageAmount amount;
  amount[kDT_Unknown0] = __builtin_bit_cast(float, ldr.x0_);
  amount[kDT_Unknown1] = __builtin_bit_cast(float, ldr.x4_);
  amount[kDT_Unknown2] = __builtin_bit_cast(float, ldr.x8_);
  amount[kDT_Unknown3] = __builtin_bit_cast(float, ldr.xc_);
  amount[kDT_Unknown4] = __builtin_bit_cast(float, ldr.x10_);
  return amount;
}

void ScaleDamageTypeAmount(TDamageAmount& amount, float scale) {
  for (float& item : amount) {
    item *= scale;
  }
}

void AddDamageTypeAmount(TDamageAmount& amount, const TDamageAmount& other) {
  for (int i = 0; i < kDT_Count; ++i) {
    amount[i] += other[i];
  }
}

TDamageAmount create_damage_type_amount_from_one_type(EDamageType type, float amount) {
  TDamageAmount out = {};
  out[type] = amount;
  return out;
}

TDamageTypes create_damage_type_bit_field_from_typevulnerabilities(const SLdrDamageTypeVulnerabilities& ldr) {
  TDamageTypes types;
  types.Set(kDT_Unknown0, ldr.x14_);
  types.Set(kDT_Unknown1, ldr.x15_);
  types.Set(kDT_Unknown2, ldr.x16_);
  types.Set(kDT_Unknown3, ldr.x17_);
  types.Set(kDT_Unknown4, ldr.x18_);
  return types;
}

TDamageTypes create_damage_type_bit_field_from_SldrDamageTypeAmounts(const SLdrDamageTypeAmount& ldr) {
  return create_damage_type_bit_field_from_typeamounts(create_damage_type_amount_from_ldr(ldr));
}

TDamageTypes create_damage_type_bit_field_from_typeamounts(const TDamageAmount& amount) {
  TDamageTypes types;
  for (int i = 0; i < kDT_Count; ++i) {
    types.Set(EDamageType(i), amount[i] > 0.f);
  }
  return types;
}

} // namespace NDamageType
