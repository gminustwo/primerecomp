// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLabelActionPayload.hpp"

SLdrLabelActionPayload::SLdrLabelActionPayload()
: x8_(rstl::string_l(""))
, x20_(CDataEnumValue::Invalid())
, mLabelPositionId(ELdrLabelPositionId(0))
, x28_(0.0f)
, x2c_(false)
, x2d_(false) {}

SLdrLabelActionPayload::~SLdrLabelActionPayload() {}

ETypedefInterfaceType SLdrLabelActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xd9026e05); }

void SLdrLabelActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrLabelActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrLabelActionPayload > copy = rstl::make_ncrc_ptr< SLdrLabelActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrLabelActionPayload::Load(SLdrLabelActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x18c3310f:
      to.x8_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xcad03228:
      to.x20_ = CDataEnumValue(in);
      break;
    case 0x3c959f8b:
      to.mLabelPositionId = LdrToEnum_LabelPositionId(in);
      break;
    case 0x73ebcc48:
      to.x28_ = in.ReadReal32();
      break;
    case 0x0820f6c6:
      to.x2c_ = in.ReadBool();
      break;
    case 0xd1ac4e94:
      to.x2d_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLabelActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrLabelActionPayload::DeepCopyTo(const SLdrLabelActionPayload& from, SLdrLabelActionPayload& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x20_ = from.x20_;
  to.mLabelPositionId = from.mLabelPositionId;
  to.x28_ = from.x28_;
  to.x2c_ = from.x2c_;
  to.x2d_ = from.x2d_;
}

SLdrLabelActionPayload SLdrLabelActionPayload::MakeCopy(const SLdrLabelActionPayload& from) {
  SLdrLabelActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrLabelActionPayload);
