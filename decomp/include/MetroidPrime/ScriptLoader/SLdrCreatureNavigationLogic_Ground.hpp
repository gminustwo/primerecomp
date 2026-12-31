#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonNavigationData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureNavigationLogic.hpp"

class CCreatureNavigationLogic_Ground;

struct SLdrCreatureNavigationLogic_Ground final : SLdrICreatureNavigationLogic {
  SLdrCommonNavigationData mCommonNavigationData;
  float x3c_;
  float x40_;
  float x44_;
  float x48_;
  bool x4c_;
  bool x4d_;
  bool x4e_;
  bool x4f_;
  bool x50_;

  SLdrCreatureNavigationLogic_Ground();
  SLdrCreatureNavigationLogic_Ground(SLdrCreatureNavigationLogic_Ground&& other) = default;
  ~SLdrCreatureNavigationLogic_Ground() override;
  SLdrCreatureNavigationLogic_Ground& operator=(SLdrCreatureNavigationLogic_Ground&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureNavigationLogic > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureNavigationLogic >& self) const override;
  rstl::auto_ptr< CCreatureNavigationLogic_Ground > BuildTypedef(const rstl::rc_ptr< SLdrCreatureNavigationLogic_Ground >& self) const;

  static void Load(SLdrCreatureNavigationLogic_Ground& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureNavigationLogic_Ground& from, SLdrCreatureNavigationLogic_Ground& to);
  static SLdrCreatureNavigationLogic_Ground MakeCopy(const SLdrCreatureNavigationLogic_Ground& from);
};
CHECK_SIZEOF(SLdrCreatureNavigationLogic_Ground, 0x58);
