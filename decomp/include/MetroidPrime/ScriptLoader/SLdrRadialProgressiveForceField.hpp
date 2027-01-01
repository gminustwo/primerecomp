#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIForceField.hpp"

class CRadialProgressiveForceField;

struct SLdrRadialProgressiveForceField final : SLdrIForceField {
  CVector3f mCenterOffset;
  CMayaSpline mSpline;
  ELdrRadialForceConstraintPlane mRadialForceConstraintPlane;

  SLdrRadialProgressiveForceField();
  SLdrRadialProgressiveForceField(SLdrRadialProgressiveForceField&& other) = default;
  ~SLdrRadialProgressiveForceField() override;
  SLdrRadialProgressiveForceField& operator=(SLdrRadialProgressiveForceField&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IForceField > BuildTypedefInterface(const rstl::rc_ptr< SLdrIForceField >& self) const override;
  rstl::auto_ptr< CRadialProgressiveForceField > BuildTypedef(const rstl::rc_ptr< SLdrRadialProgressiveForceField >& self) const;

  static void Load(SLdrRadialProgressiveForceField& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRadialProgressiveForceField& from, SLdrRadialProgressiveForceField& to);
  static SLdrRadialProgressiveForceField MakeCopy(const SLdrRadialProgressiveForceField& from);
};
CHECK_SIZEOF(SLdrRadialProgressiveForceField, 0x58);
