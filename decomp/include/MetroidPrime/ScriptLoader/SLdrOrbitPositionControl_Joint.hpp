#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIOrbitPositionControl.hpp"

class COrbitPositionControl_Joint;

struct SLdrOrbitPositionControl_Joint final : SLdrIOrbitPositionControl {
  rstl::string mJointName;

  SLdrOrbitPositionControl_Joint();
  SLdrOrbitPositionControl_Joint(SLdrOrbitPositionControl_Joint&& other) = default;
  ~SLdrOrbitPositionControl_Joint() override;
  SLdrOrbitPositionControl_Joint& operator=(SLdrOrbitPositionControl_Joint&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IOrbitPositionControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIOrbitPositionControl >& self) const override;
  rstl::auto_ptr< COrbitPositionControl_Joint > BuildTypedef(const rstl::rc_ptr< SLdrOrbitPositionControl_Joint >& self) const;

  static void Load(SLdrOrbitPositionControl_Joint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrOrbitPositionControl_Joint& from, SLdrOrbitPositionControl_Joint& to);
  static SLdrOrbitPositionControl_Joint MakeCopy(const SLdrOrbitPositionControl_Joint& from);
};
CHECK_SIZEOF(SLdrOrbitPositionControl_Joint, 0x20);
