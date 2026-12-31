// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrReverbI3DL2Settings.hpp"

SLdrReverbI3DL2Settings::SLdrReverbI3DL2Settings()
: x268_(-1e+01f)
, x26c_(0.0f)
, x270_(1.49f)
, x274_(0.83f)
, x278_(-26.02f)
, x27c_(0.007f)
, x280_(2.0f)
, x284_(0.011f)
, x288_(1e+02f)
, x28c_(1e+02f)
, x290_(5e+03f) {}

SLdrReverbI3DL2Settings::~SLdrReverbI3DL2Settings() {}

void SLdrReverbI3DL2Settings::Load(SLdrReverbI3DL2Settings& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x68ab90d4:
      to.x0_.AssignFromStream(in, context.GetArena());
      break;
    case 0xdf048783:
      to.x38_.AssignFromStream(in, context.GetArena());
      break;
    case 0x2f21bf81:
      to.x70_.AssignFromStream(in, context.GetArena());
      break;
    case 0xb7e6eb73:
      to.xa8_.AssignFromStream(in, context.GetArena());
      break;
    case 0x19d97251:
      to.xe0_.AssignFromStream(in, context.GetArena());
      break;
    case 0x76d726aa:
      to.x118_.AssignFromStream(in, context.GetArena());
      break;
    case 0xe6376806:
      to.x150_.AssignFromStream(in, context.GetArena());
      break;
    case 0xc45d1305:
      to.x188_.AssignFromStream(in, context.GetArena());
      break;
    case 0x94ea34b6:
      to.x1c0_.AssignFromStream(in, context.GetArena());
      break;
    case 0x321acdaf:
      to.x1f8_.AssignFromStream(in, context.GetArena());
      break;
    case 0x4bd21e85:
      to.x230_.AssignFromStream(in, context.GetArena());
      break;
    case 0x530f6397:
      to.x268_ = in.ReadReal32();
      break;
    case 0x72bb824b:
      to.x26c_ = in.ReadReal32();
      break;
    case 0xeb42bbfc:
      to.x270_ = in.ReadReal32();
      break;
    case 0xd9cead4c:
      to.x274_ = in.ReadReal32();
      break;
    case 0x77e06337:
      to.x278_ = in.ReadReal32();
      break;
    case 0x45b9c413:
      to.x27c_ = in.ReadReal32();
      break;
    case 0x9fc4f772:
      to.x280_ = in.ReadReal32();
      break;
    case 0xb9f453f3:
      to.x284_ = in.ReadReal32();
      break;
    case 0xc7df88c9:
      to.x288_ = in.ReadReal32();
      break;
    case 0xa4a7d164:
      to.x28c_ = in.ReadReal32();
      break;
    case 0x283fb906:
      to.x290_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrReverbI3DL2Settings::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x68ab90d4:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xdf048783:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x2f21bf81:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xb7e6eb73:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x19d97251:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x76d726aa:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xe6376806:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xc45d1305:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x94ea34b6:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x321acdaf:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x4bd21e85:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrReverbI3DL2Settings::DeepCopyTo(const SLdrReverbI3DL2Settings& from, SLdrReverbI3DL2Settings& to) {
  to.x0_ = from.x0_;
  to.x38_ = from.x38_;
  to.x70_ = from.x70_;
  to.xa8_ = from.xa8_;
  to.xe0_ = from.xe0_;
  to.x118_ = from.x118_;
  to.x150_ = from.x150_;
  to.x188_ = from.x188_;
  to.x1c0_ = from.x1c0_;
  to.x1f8_ = from.x1f8_;
  to.x230_ = from.x230_;
  to.x268_ = from.x268_;
  to.x26c_ = from.x26c_;
  to.x270_ = from.x270_;
  to.x274_ = from.x274_;
  to.x278_ = from.x278_;
  to.x27c_ = from.x27c_;
  to.x280_ = from.x280_;
  to.x284_ = from.x284_;
  to.x288_ = from.x288_;
  to.x28c_ = from.x28c_;
  to.x290_ = from.x290_;
}

SLdrReverbI3DL2Settings SLdrReverbI3DL2Settings::MakeCopy(const SLdrReverbI3DL2Settings& from) {
  SLdrReverbI3DL2Settings copy;
  DeepCopyTo(from, copy);
  return copy;
}
