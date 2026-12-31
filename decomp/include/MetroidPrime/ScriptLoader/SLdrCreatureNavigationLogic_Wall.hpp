#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonNavigationData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureNavigationLogic.hpp"

class CCreatureNavigationLogic_Wall;

struct SLdrCreatureNavigationLogic_Wall final : SLdrICreatureNavigationLogic {
  SLdrCommonNavigationData mCommonNavigationData;
  float x3c_;
  float x40_;
  float x44_;
  float x48_;
  float x4c_;
  float x50_;
  bool x54_;

  SLdrCreatureNavigationLogic_Wall();
  SLdrCreatureNavigationLogic_Wall(SLdrCreatureNavigationLogic_Wall&& other) = default;
  ~SLdrCreatureNavigationLogic_Wall() override;
  SLdrCreatureNavigationLogic_Wall& operator=(SLdrCreatureNavigationLogic_Wall&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureNavigationLogic > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureNavigationLogic >& self) const override;
  rstl::auto_ptr< CCreatureNavigationLogic_Wall > BuildTypedef(const rstl::rc_ptr< SLdrCreatureNavigationLogic_Wall >& self) const;

  static void Load(SLdrCreatureNavigationLogic_Wall& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureNavigationLogic_Wall& from, SLdrCreatureNavigationLogic_Wall& to);
  static SLdrCreatureNavigationLogic_Wall MakeCopy(const SLdrCreatureNavigationLogic_Wall& from);
};
CHECK_SIZEOF(SLdrCreatureNavigationLogic_Wall, 0x58);
