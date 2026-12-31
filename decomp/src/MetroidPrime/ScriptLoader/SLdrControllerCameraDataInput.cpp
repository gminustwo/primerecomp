// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControllerCameraDataInput.hpp"

SLdrControllerCameraDataInput::SLdrControllerCameraDataInput()
: mIncreaseSound(CObjectId::Invalid())
, mDecreaseSound(CObjectId::Invalid())
, mCommand(CDataEnumValue::Invalid())
, mInitialValue(0.0f)
, mSpeed(1.0f)
, mWrap(false) {}

SLdrControllerCameraDataInput::~SLdrControllerCameraDataInput() {}

ETypedefInterfaceType SLdrControllerCameraDataInput::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xc79ba739); }

void SLdrControllerCameraDataInput::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrControllerCameraDataInput::Clone() const {
  rstl::ncrc_ptr< SLdrControllerCameraDataInput > copy = rstl::make_ncrc_ptr< SLdrControllerCameraDataInput >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrControllerCameraDataInput::Load(SLdrControllerCameraDataInput& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x08a7ba95:
      to.mIncreaseSound = CObjectId(in);
      break;
    case 0x06462085:
      to.mDecreaseSound = CObjectId(in);
      break;
    case 0xce60c5f0:
      to.mCommand = CDataEnumValue(in);
      break;
    case 0xe95d6abd:
      to.mInitialValue = in.ReadReal32();
      break;
    case 0x069cca3d:
      to.mSpeed = in.ReadReal32();
      break;
    case 0xc3f607b7:
      to.mWrap = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrControllerCameraDataInput::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrControllerCameraDataInput::DeepCopyTo(const SLdrControllerCameraDataInput& from, SLdrControllerCameraDataInput& to) {
  to.mIncreaseSound = from.mIncreaseSound;
  to.mDecreaseSound = from.mDecreaseSound;
  to.mCommand = from.mCommand;
  to.mInitialValue = from.mInitialValue;
  to.mSpeed = from.mSpeed;
  to.mWrap = from.mWrap;
}

SLdrControllerCameraDataInput SLdrControllerCameraDataInput::MakeCopy(const SLdrControllerCameraDataInput& from) {
  SLdrControllerCameraDataInput copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrControllerCameraDataInput);
