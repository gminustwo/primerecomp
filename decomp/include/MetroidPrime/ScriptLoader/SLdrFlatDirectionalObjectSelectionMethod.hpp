#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIObjectSelectionMethod.hpp"
#include "MetroidPrime/ScriptLoader/SLdrObjectSelectionMethodFlags.hpp"

class CFlatDirectionalObjectSelectionMethod;

struct SLdrFlatDirectionalObjectSelectionMethod final : SLdrIObjectSelectionMethod {
  SLdrObjectSelectionMethodFlags mObjectSelectionMethodFlags;
  CDataEnumValue xc_;
  CDataEnumValue x10_;

  SLdrFlatDirectionalObjectSelectionMethod();
  SLdrFlatDirectionalObjectSelectionMethod(SLdrFlatDirectionalObjectSelectionMethod&& other) = default;
  ~SLdrFlatDirectionalObjectSelectionMethod() override;
  SLdrFlatDirectionalObjectSelectionMethod& operator=(SLdrFlatDirectionalObjectSelectionMethod&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IObjectSelectionMethod > BuildTypedefInterface(const rstl::rc_ptr< SLdrIObjectSelectionMethod >& self) const override;
  rstl::auto_ptr< CFlatDirectionalObjectSelectionMethod > BuildTypedef(const rstl::rc_ptr< SLdrFlatDirectionalObjectSelectionMethod >& self) const;

  static void Load(SLdrFlatDirectionalObjectSelectionMethod& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFlatDirectionalObjectSelectionMethod& from, SLdrFlatDirectionalObjectSelectionMethod& to);
  static SLdrFlatDirectionalObjectSelectionMethod MakeCopy(const SLdrFlatDirectionalObjectSelectionMethod& from);
};
CHECK_SIZEOF(SLdrFlatDirectionalObjectSelectionMethod, 0x18);
