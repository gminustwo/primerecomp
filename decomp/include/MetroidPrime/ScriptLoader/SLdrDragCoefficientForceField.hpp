#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIForceField.hpp"

class CDragCoefficientForceField;

struct SLdrDragCoefficientForceField final : SLdrIForceField {
  float mDragCoefficient;

  SLdrDragCoefficientForceField();
  SLdrDragCoefficientForceField(SLdrDragCoefficientForceField&& other) = default;
  ~SLdrDragCoefficientForceField() override;
  SLdrDragCoefficientForceField& operator=(SLdrDragCoefficientForceField&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IForceField > BuildTypedefInterface(const rstl::rc_ptr< SLdrIForceField >& self) const override;
  rstl::auto_ptr< CDragCoefficientForceField > BuildTypedef(const rstl::rc_ptr< SLdrDragCoefficientForceField >& self) const;

  static void Load(SLdrDragCoefficientForceField& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDragCoefficientForceField& from, SLdrDragCoefficientForceField& to);
  static SLdrDragCoefficientForceField MakeCopy(const SLdrDragCoefficientForceField& from);
};
CHECK_SIZEOF(SLdrDragCoefficientForceField, 0x10);
