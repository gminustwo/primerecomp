#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIOrientationSplineControl.hpp"

class CAdoptSplineOrientationSplineControl;

struct SLdrAdoptSplineOrientationSplineControl final : SLdrIOrientationSplineControl {
  CMayaSpline x8_;
  CMayaSpline x40_;
  CVector3f x78_;
  bool mUsePathTime;
  bool x85_;
  bool x86_;

  SLdrAdoptSplineOrientationSplineControl();
  SLdrAdoptSplineOrientationSplineControl(SLdrAdoptSplineOrientationSplineControl&& other) = default;
  ~SLdrAdoptSplineOrientationSplineControl() override;
  SLdrAdoptSplineOrientationSplineControl& operator=(SLdrAdoptSplineOrientationSplineControl&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IOrientationSplineControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIOrientationSplineControl >& self) const override;
  rstl::auto_ptr< CAdoptSplineOrientationSplineControl > BuildTypedef(const rstl::rc_ptr< SLdrAdoptSplineOrientationSplineControl >& self) const;

  static void Load(SLdrAdoptSplineOrientationSplineControl& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAdoptSplineOrientationSplineControl& from, SLdrAdoptSplineOrientationSplineControl& to);
  static SLdrAdoptSplineOrientationSplineControl MakeCopy(const SLdrAdoptSplineOrientationSplineControl& from);
};
CHECK_SIZEOF(SLdrAdoptSplineOrientationSplineControl, 0x88);
