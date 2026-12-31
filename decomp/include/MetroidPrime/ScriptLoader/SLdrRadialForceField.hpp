#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIForceField.hpp"

class CRadialForceField;

struct SLdrRadialForceField final : SLdrIForceField {
  CVector3f mCenterOffset;
  ELdrRadialForceConstraintPlane mRadialForceConstraintPlane;
  bool mPushOutward;

  SLdrRadialForceField();
  SLdrRadialForceField(SLdrRadialForceField&& other) = default;
  ~SLdrRadialForceField() override;
  SLdrRadialForceField& operator=(SLdrRadialForceField&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IForceField > BuildTypedefInterface(const rstl::rc_ptr< SLdrIForceField >& self) const override;
  rstl::auto_ptr< CRadialForceField > BuildTypedef(const rstl::rc_ptr< SLdrRadialForceField >& self) const;

  static void Load(SLdrRadialForceField& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRadialForceField& from, SLdrRadialForceField& to);
  static SLdrRadialForceField MakeCopy(const SLdrRadialForceField& from);
};
CHECK_SIZEOF(SLdrRadialForceField, 0x20);
