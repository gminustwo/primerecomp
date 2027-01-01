#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIForceField.hpp"

class CProgressiveForceField;

struct SLdrProgressiveForceField final : SLdrIForceField {
  CVector3f mDirection;
  CMayaSpline mSpline;
  bool mLocalSpace;

  SLdrProgressiveForceField();
  SLdrProgressiveForceField(SLdrProgressiveForceField&& other) = default;
  ~SLdrProgressiveForceField() override;
  SLdrProgressiveForceField& operator=(SLdrProgressiveForceField&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IForceField > BuildTypedefInterface(const rstl::rc_ptr< SLdrIForceField >& self) const override;
  rstl::auto_ptr< CProgressiveForceField > BuildTypedef(const rstl::rc_ptr< SLdrProgressiveForceField >& self) const;

  static void Load(SLdrProgressiveForceField& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProgressiveForceField& from, SLdrProgressiveForceField& to);
  static SLdrProgressiveForceField MakeCopy(const SLdrProgressiveForceField& from);
};
CHECK_SIZEOF(SLdrProgressiveForceField, 0x58);
