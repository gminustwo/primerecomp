#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIForceField.hpp"

class CDirectionalForceField;

struct SLdrDirectionalForceField final : SLdrIForceField {
  CVector3f mDirection;
  bool mLocalSpace;

  SLdrDirectionalForceField();
  SLdrDirectionalForceField(SLdrDirectionalForceField&& other) = default;
  ~SLdrDirectionalForceField() override;
  SLdrDirectionalForceField& operator=(SLdrDirectionalForceField&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IForceField > BuildTypedefInterface(const rstl::rc_ptr< SLdrIForceField >& self) const override;
  rstl::auto_ptr< CDirectionalForceField > BuildTypedef(const rstl::rc_ptr< SLdrDirectionalForceField >& self) const;

  static void Load(SLdrDirectionalForceField& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDirectionalForceField& from, SLdrDirectionalForceField& to);
  static SLdrDirectionalForceField MakeCopy(const SLdrDirectionalForceField& from);
};
CHECK_SIZEOF(SLdrDirectionalForceField, 0x18);
