#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSubWeaponSelectCriteria final : STypedefInterfaceProperties {
  ELdrPlayerSubWeapon x8_;
  ELdrPlayerSubWeapon xc_;

  SLdrSubWeaponSelectCriteria();
  SLdrSubWeaponSelectCriteria(SLdrSubWeaponSelectCriteria&& other) = default;
  ~SLdrSubWeaponSelectCriteria() override;
  SLdrSubWeaponSelectCriteria& operator=(SLdrSubWeaponSelectCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrSubWeaponSelectCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSubWeaponSelectCriteria& from, SLdrSubWeaponSelectCriteria& to);
  static SLdrSubWeaponSelectCriteria MakeCopy(const SLdrSubWeaponSelectCriteria& from);
};
CHECK_SIZEOF(SLdrSubWeaponSelectCriteria, 0x10);
