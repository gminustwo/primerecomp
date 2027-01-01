#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDepthBiasOverride.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIRenderMethod.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMaterialDataOverride.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderStaticModelFlags.hpp"

class CRenderStaticModelArray;

struct SLdrRenderStaticModelArray final : SLdrIRenderMethod {
  TSLdrVector< CObjectId > x8_;
  TSLdrVector< SLdrMaterialDataOverride > x30_;
  SLdrDepthBiasOverride mDepthBiasOverride;
  SLdrRenderStaticModelFlags mRenderStaticModelFlags;
  uint x6c_;

  SLdrRenderStaticModelArray();
  SLdrRenderStaticModelArray(SLdrRenderStaticModelArray&& other) = default;
  ~SLdrRenderStaticModelArray() override;
  SLdrRenderStaticModelArray& operator=(SLdrRenderStaticModelArray&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IRenderMethod > BuildTypedefInterface(const rstl::rc_ptr< SLdrIRenderMethod >& self) const override;
  rstl::auto_ptr< CRenderStaticModelArray > BuildTypedef(const rstl::rc_ptr< SLdrRenderStaticModelArray >& self) const;

  static void Load(SLdrRenderStaticModelArray& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRenderStaticModelArray& from, SLdrRenderStaticModelArray& to);
  static SLdrRenderStaticModelArray MakeCopy(const SLdrRenderStaticModelArray& from);
};
CHECK_SIZEOF(SLdrRenderStaticModelArray, 0x70);
