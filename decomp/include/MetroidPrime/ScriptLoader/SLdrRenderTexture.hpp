#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDepthBiasOverride.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIRenderMethod.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMaterialDataOverride.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderTextureFlags.hpp"

class CRenderTexture;

struct SLdrRenderTexture final : SLdrIRenderMethod {
  CObjectId x8_;
  TSLdrVector< SLdrMaterialDataOverride > x18_;
  SLdrDepthBiasOverride mDepthBiasOverride;
  SLdrRenderTextureFlags mRenderTextureFlags;
  uint x4c_;
  uint x50_;
  bool x54_;
  bool x55_;

  SLdrRenderTexture();
  SLdrRenderTexture(SLdrRenderTexture&& other) = default;
  ~SLdrRenderTexture() override;
  SLdrRenderTexture& operator=(SLdrRenderTexture&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IRenderMethod > BuildTypedefInterface(const rstl::rc_ptr< SLdrIRenderMethod >& self) const override;
  rstl::auto_ptr< CRenderTexture > BuildTypedef(const rstl::rc_ptr< SLdrRenderTexture >& self) const;

  static void Load(SLdrRenderTexture& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRenderTexture& from, SLdrRenderTexture& to);
  static SLdrRenderTexture MakeCopy(const SLdrRenderTexture& from);
};
CHECK_SIZEOF(SLdrRenderTexture, 0x58);
