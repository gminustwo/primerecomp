#pragma once

#include "rstl/array.hpp"
#include "rstl/enum_bit_field.hpp"
#include "types.h"

class CDataEnumValue;
struct SLdrDamageTypeAmount;
struct SLdrDamageTypeVulnerabilities;

// The five kinds of damage. The names of the values and of the typedefs aren't known.
// Which kinds of damage something takes notice of. Only what is known; the names are guesses.
struct SLdrDamageSourceFlags {
  bool x0_;
  bool x1_;
  bool x2_;
  bool x3_;
  bool x4_;
  bool x5_;
  bool x6_;
};

namespace NDamageType {
ulong create_damage_source_bit_field(const SLdrDamageSourceFlags& flags);
enum EDamageType { kDT_Unknown0, kDT_Unknown1, kDT_Unknown2, kDT_Unknown3, kDT_Unknown4, kDT_Count };
typedef rstl::enum_bit_field< EDamageType, ushort, EDamageType(4) > TDamageTypes;
typedef rstl::array< float, 5 > TDamageAmount;

const CDataEnumValue& AttackType_Generic();
const CDataEnumValue& AttackType_Generic_NoDamageReaction();
const CDataEnumValue& AttackType_Creature_Ranged();
const CDataEnumValue& AttackType_Creature_ChainLightning();
const CDataEnumValue& AttackType_Creature_ShockLoop();
const TDamageAmount& get_zero_damage();
TDamageAmount create_damage_type_amount_from_ldr(const SLdrDamageTypeAmount& ldr);
void ScaleDamageTypeAmount(TDamageAmount& amount, float scale);
void AddDamageTypeAmount(TDamageAmount& amount, const TDamageAmount& other);
TDamageAmount create_damage_type_amount_from_one_type(EDamageType type, float amount);
TDamageTypes create_damage_type_bit_field_from_typevulnerabilities(const SLdrDamageTypeVulnerabilities& ldr);
TDamageTypes create_damage_type_bit_field_from_SldrDamageTypeAmounts(const SLdrDamageTypeAmount& ldr);
TDamageTypes create_damage_type_bit_field_from_typeamounts(const TDamageAmount& amount);

// The game inlines it, and the name is a guess.
inline bool AreEqual(const TDamageAmount& a, const TDamageAmount& b) {
  for (int i = 0; i < kDT_Count; ++i) {
    if (!(a[i] == b[i])) {
      return false;
    }
  }
  return true;
}
} // namespace NDamageType
