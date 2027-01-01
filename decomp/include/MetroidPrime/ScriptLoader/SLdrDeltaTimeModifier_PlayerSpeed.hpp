#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDeltaTimeModifier.hpp"

class CDeltaTimeModifier_PlayerSpeed;

struct SLdrDeltaTimeModifier_PlayerSpeed final : SLdrIDeltaTimeModifier {
  CMayaSpline mSpline;

  SLdrDeltaTimeModifier_PlayerSpeed();
  SLdrDeltaTimeModifier_PlayerSpeed(SLdrDeltaTimeModifier_PlayerSpeed&& other) = default;
  ~SLdrDeltaTimeModifier_PlayerSpeed() override;
  SLdrDeltaTimeModifier_PlayerSpeed& operator=(SLdrDeltaTimeModifier_PlayerSpeed&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IDeltaTimeModifier > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDeltaTimeModifier >& self) const override;
  rstl::auto_ptr< CDeltaTimeModifier_PlayerSpeed > BuildTypedef(const rstl::rc_ptr< SLdrDeltaTimeModifier_PlayerSpeed >& self) const;

  static void Load(SLdrDeltaTimeModifier_PlayerSpeed& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDeltaTimeModifier_PlayerSpeed& from, SLdrDeltaTimeModifier_PlayerSpeed& to);
  static SLdrDeltaTimeModifier_PlayerSpeed MakeCopy(const SLdrDeltaTimeModifier_PlayerSpeed& from);
};
CHECK_SIZEOF(SLdrDeltaTimeModifier_PlayerSpeed, 0x40);
