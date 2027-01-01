#pragma once

class CMaterialFilterMP1;
class CVector3f;

// What CStateManagerGameLogicMP1::ApplyDamage() gets when there is nothing special.
namespace NStateManagerLogicDefaults {
const CMaterialFilterMP1& default_damage_filter();
const CMaterialFilterMP1& knockback_only_damage_filter();
const CVector3f& default_knockback_dir();
} // namespace NStateManagerLogicDefaults
