#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDeltaTimeModifier.hpp"

class CDeltaTimeModifier_MP1PlayerSpeed;

struct SLdrDeltaTimeModifier_MP1PlayerSpeed final : SLdrIDeltaTimeModifier {
  CMayaSpline mSpline;

  SLdrDeltaTimeModifier_MP1PlayerSpeed();
  SLdrDeltaTimeModifier_MP1PlayerSpeed(SLdrDeltaTimeModifier_MP1PlayerSpeed&& other) = default;
  ~SLdrDeltaTimeModifier_MP1PlayerSpeed() override;
  SLdrDeltaTimeModifier_MP1PlayerSpeed& operator=(SLdrDeltaTimeModifier_MP1PlayerSpeed&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IDeltaTimeModifier > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDeltaTimeModifier >& self) const override;
  rstl::auto_ptr< CDeltaTimeModifier_MP1PlayerSpeed > BuildTypedef(const rstl::rc_ptr< SLdrDeltaTimeModifier_MP1PlayerSpeed >& self) const;

  static void Load(SLdrDeltaTimeModifier_MP1PlayerSpeed& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDeltaTimeModifier_MP1PlayerSpeed& from, SLdrDeltaTimeModifier_MP1PlayerSpeed& to);
  static SLdrDeltaTimeModifier_MP1PlayerSpeed MakeCopy(const SLdrDeltaTimeModifier_MP1PlayerSpeed& from);
};
CHECK_SIZEOF(SLdrDeltaTimeModifier_MP1PlayerSpeed, 0x40);
