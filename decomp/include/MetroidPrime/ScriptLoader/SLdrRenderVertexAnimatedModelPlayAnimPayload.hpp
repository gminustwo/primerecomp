#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRenderVertexAnimatedModelPlayAnimPayload final : STypedefInterfaceProperties {
  rstl::string x8_;
  ELdrVertexAnimationPlayDirection mVertexAnimationPlayDirection;
  ELdrVertexAnimationPlayWrapMode mVertexAnimationPlayWrapMode;
  float x28_;
  uint x2c_;
  bool x30_;

  SLdrRenderVertexAnimatedModelPlayAnimPayload();
  SLdrRenderVertexAnimatedModelPlayAnimPayload(SLdrRenderVertexAnimatedModelPlayAnimPayload&& other) = default;
  ~SLdrRenderVertexAnimatedModelPlayAnimPayload() override;
  SLdrRenderVertexAnimatedModelPlayAnimPayload& operator=(SLdrRenderVertexAnimatedModelPlayAnimPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrRenderVertexAnimatedModelPlayAnimPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRenderVertexAnimatedModelPlayAnimPayload& from, SLdrRenderVertexAnimatedModelPlayAnimPayload& to);
  static SLdrRenderVertexAnimatedModelPlayAnimPayload MakeCopy(const SLdrRenderVertexAnimatedModelPlayAnimPayload& from);
};
CHECK_SIZEOF(SLdrRenderVertexAnimatedModelPlayAnimPayload, 0x38);
