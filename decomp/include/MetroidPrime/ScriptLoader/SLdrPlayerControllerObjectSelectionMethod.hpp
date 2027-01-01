#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIObjectSelectionMethod.hpp"
#include "MetroidPrime/ScriptLoader/SLdrObjectSelectionMethodFlags.hpp"

class CPlayerControllerObjectSelectionMethod;

struct SLdrPlayerControllerObjectSelectionMethod final : SLdrIObjectSelectionMethod {
  SLdrObjectSelectionMethodFlags mObjectSelectionMethodFlags;
  CDataEnumValue xc_;
  CDataEnumValue x10_;
  float mDefaultYaw;
  float mMinAngleCosine;
  float mMaxDistanceSquared;
  float mDefaultDistance;
  float mAngleWeight;
  float mDistanceWeight;
  bool x2c_;

  SLdrPlayerControllerObjectSelectionMethod();
  SLdrPlayerControllerObjectSelectionMethod(SLdrPlayerControllerObjectSelectionMethod&& other) = default;
  ~SLdrPlayerControllerObjectSelectionMethod() override;
  SLdrPlayerControllerObjectSelectionMethod& operator=(SLdrPlayerControllerObjectSelectionMethod&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IObjectSelectionMethod > BuildTypedefInterface(const rstl::rc_ptr< SLdrIObjectSelectionMethod >& self) const override;
  rstl::auto_ptr< CPlayerControllerObjectSelectionMethod > BuildTypedef(const rstl::rc_ptr< SLdrPlayerControllerObjectSelectionMethod >& self) const;

  static void Load(SLdrPlayerControllerObjectSelectionMethod& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPlayerControllerObjectSelectionMethod& from, SLdrPlayerControllerObjectSelectionMethod& to);
  static SLdrPlayerControllerObjectSelectionMethod MakeCopy(const SLdrPlayerControllerObjectSelectionMethod& from);
};
CHECK_SIZEOF(SLdrPlayerControllerObjectSelectionMethod, 0x30);
