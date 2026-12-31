// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrThardusMP1.hpp"

SLdrThardusMP1::SLdrThardusMP1()
: x300_(CObjectId::Invalid())
, x310_(CObjectId::Invalid())
, x320_(CObjectId::Invalid())
, x330_(CObjectId::Invalid())
, x340_(CObjectId::Invalid())
, x350_(CObjectId::Invalid())
, x360_(CObjectId::Invalid())
, x370_(CObjectId::Invalid())
, x380_(CObjectId::Invalid())
, x390_(CObjectId::Invalid())
, x3a0_(CObjectId::Invalid())
, x3b0_(CObjectId::Invalid())
, x3c0_(CObjectId::Invalid())
, x3d0_(CObjectId::Invalid())
, x3e0_(CObjectId::Invalid())
, x3f0_(CObjectId::Invalid())
, x400_(CObjectId::Invalid())
, x410_(CObjectId::Invalid())
, x420_(CObjectId::Invalid())
, x430_(CObjectId::Invalid())
, x440_(CObjectId::Invalid())
, x450_(CObjectId::Invalid())
, x460_(CObjectId::Invalid())
, x470_(CObjectId::Invalid())
, x480_(CObjectId::Invalid())
, x490_(CObjectId::Invalid())
, x4a0_(CObjectId::Invalid())
, x4b0_(CObjectId::Invalid())
, x4c0_(CObjectId::Invalid())
, x4d0_(CObjectId::Invalid())
, x4e0_(CObjectId::Invalid())
, x4f0_(CObjectId::Invalid())
, x500_(CObjectId::Invalid())
, x510_(CObjectId::Invalid())
, x520_(CObjectId::Invalid())
, x530_(1.0f)
, x534_(15.0f)
, x538_(1e+01f)
, x53c_(6e+01f)
, x540_(2e+01f)
, x544_(6e+01f)
, x548_(true)
, x549_(false)
, x54a_(true) {}

SLdrThardusMP1::~SLdrThardusMP1() {}

void SLdrThardusMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrThardusMP1::Load(SLdrThardusMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1d7db2fe:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0x97eef785:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0x7e958ccb:
      to.x300_ = CObjectId(in);
      break;
    case 0xa4623166:
      to.x310_ = CObjectId(in);
      break;
    case 0xe4600da5:
      to.x320_ = CObjectId(in);
      break;
    case 0x048c095f:
      to.x330_ = CObjectId(in);
      break;
    case 0xa08f2fa7:
      to.x340_ = CObjectId(in);
      break;
    case 0x930cf081:
      to.x350_ = CObjectId(in);
      break;
    case 0x9a733bba:
      to.x360_ = CObjectId(in);
      break;
    case 0x51aa1170:
      to.x370_ = CObjectId(in);
      break;
    case 0x4704f68e:
      to.x380_ = CObjectId(in);
      break;
    case 0x07a5baee:
      to.x390_ = CObjectId(in);
      break;
    case 0x46b4ecca:
      to.x3a0_ = CObjectId(in);
      break;
    case 0x04970f4e:
      to.x3b0_ = CObjectId(in);
      break;
    case 0x56ce87cf:
      to.x3c0_ = CObjectId(in);
      break;
    case 0xf9daf77f:
      to.x3d0_ = CObjectId(in);
      break;
    case 0xdc429537:
      to.x3e0_ = CObjectId(in);
      break;
    case 0x969239d5:
      to.x3f0_ = CObjectId(in);
      break;
    case 0x31a0bd54:
      to.x400_ = CObjectId(in);
      break;
    case 0x18ffacbf:
      to.x410_ = CObjectId(in);
      break;
    case 0x34af0446:
      to.x420_ = CObjectId(in);
      break;
    case 0xb1355018:
      to.x430_ = CObjectId(in);
      break;
    case 0x872f865c:
      to.x440_ = CObjectId(in);
      break;
    case 0x04788e48:
      to.x450_ = CObjectId(in);
      break;
    case 0xd345bb17:
      to.x460_ = CObjectId(in);
      break;
    case 0x5d957574:
      to.x470_ = CObjectId(in);
      break;
    case 0x87122d1f:
      to.x480_ = CObjectId(in);
      break;
    case 0x4cd8330b:
      to.x490_ = CObjectId(in);
      break;
    case 0x1f2418d1:
      to.x4a0_ = CObjectId(in);
      break;
    case 0x2b56c21e:
      to.x4b0_ = CObjectId(in);
      break;
    case 0xd8e7497a:
      to.x4c0_ = CObjectId(in);
      break;
    case 0x178404cd:
      to.x4d0_ = CObjectId(in);
      break;
    case 0x4a52d221:
      to.x4e0_ = CObjectId(in);
      break;
    case 0xb52a6c5b:
      to.x4f0_ = CObjectId(in);
      break;
    case 0xbc0639ac:
      to.x500_ = CObjectId(in);
      break;
    case 0x9c35b2ef:
      to.x510_ = CObjectId(in);
      break;
    case 0x516760a6:
      to.x520_ = CObjectId(in);
      break;
    case 0xec69bca1:
      to.x530_ = in.ReadReal32();
      break;
    case 0x4bfa3a0b:
      to.x534_ = in.ReadReal32();
      break;
    case 0xaa18515c:
      to.x538_ = in.ReadReal32();
      break;
    case 0xe22f37b2:
      to.x53c_ = in.ReadReal32();
      break;
    case 0x157b3ba4:
      to.x540_ = in.ReadReal32();
      break;
    case 0x24507489:
      to.x544_ = in.ReadReal32();
      break;
    case 0x7d1537e6:
      to.x548_ = in.ReadBool();
      break;
    case 0xa2ba8f0d:
      to.x549_ = in.ReadBool();
      break;
    case 0x54fcc04d:
      to.x54a_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrThardusMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1d7db2fe:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x97eef785:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrThardusMP1::DeepCopyTo(const SLdrThardusMP1& from, SLdrThardusMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  to.x300_ = from.x300_;
  to.x310_ = from.x310_;
  to.x320_ = from.x320_;
  to.x330_ = from.x330_;
  to.x340_ = from.x340_;
  to.x350_ = from.x350_;
  to.x360_ = from.x360_;
  to.x370_ = from.x370_;
  to.x380_ = from.x380_;
  to.x390_ = from.x390_;
  to.x3a0_ = from.x3a0_;
  to.x3b0_ = from.x3b0_;
  to.x3c0_ = from.x3c0_;
  to.x3d0_ = from.x3d0_;
  to.x3e0_ = from.x3e0_;
  to.x3f0_ = from.x3f0_;
  to.x400_ = from.x400_;
  to.x410_ = from.x410_;
  to.x420_ = from.x420_;
  to.x430_ = from.x430_;
  to.x440_ = from.x440_;
  to.x450_ = from.x450_;
  to.x460_ = from.x460_;
  to.x470_ = from.x470_;
  to.x480_ = from.x480_;
  to.x490_ = from.x490_;
  to.x4a0_ = from.x4a0_;
  to.x4b0_ = from.x4b0_;
  to.x4c0_ = from.x4c0_;
  to.x4d0_ = from.x4d0_;
  to.x4e0_ = from.x4e0_;
  to.x4f0_ = from.x4f0_;
  to.x500_ = from.x500_;
  to.x510_ = from.x510_;
  to.x520_ = from.x520_;
  to.x530_ = from.x530_;
  to.x534_ = from.x534_;
  to.x538_ = from.x538_;
  to.x53c_ = from.x53c_;
  to.x540_ = from.x540_;
  to.x544_ = from.x544_;
  to.x548_ = from.x548_;
  to.x549_ = from.x549_;
  to.x54a_ = from.x54a_;
}

SLdrThardusMP1 SLdrThardusMP1::MakeCopy(const SLdrThardusMP1& from) {
  SLdrThardusMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrThardusMP1);
