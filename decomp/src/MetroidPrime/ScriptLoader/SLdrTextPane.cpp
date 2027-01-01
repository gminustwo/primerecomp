// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTextPane.hpp"

SLdrTextPane::SLdrTextPane()
: x8_(rstl::string_l(""))
, x20_(CObjectId::Invalid())
, x30_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, x40_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, x50_(CColor4f(0.0f, 0.0f, 0.0f, 1.0f))
, x60_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, x70_(CColor4f(0.0f, 0.0f, 0.0f, 1.0f))
, x80_(CVector3f(0.0f, 0.0f, 0.0f))
, mTextPaneJustHorz(ELdrTextPaneJustHorz(1))
, mTextPaneJustVert(ELdrTextPaneJustVert(0))
, xe8_(0.0f)
, xec_(0.0f)
, xf0_(32)
, xf4_(1.0f)
, xf8_(1.0f)
, xfc_(4.0f)
, mRenderTargetScene(ELdrRenderTargetScene(0))
, x104_(0)
, x108_(0)
, x10c_(false)
, x10d_(false)
, x10e_(false)
, x10f_(false)
, x110_(false)
, x111_(false)
, x112_(false)
, x113_(false)
, x114_(false)
, x115_(false)
, x116_(false)
, x117_(true)
, x118_(false)
, x119_(false)
, x11a_(false) {}

SLdrTextPane::~SLdrTextPane() {}

void SLdrTextPane::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTextPane::Load(SLdrTextPane& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd643e3f9:
      to.x8_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xe99ab46a:
      to.x20_ = CObjectId(in);
      break;
    case 0x9bcefd83:
      to.x30_ = CColor4f(in);
      break;
    case 0xb95b016e:
      to.x40_ = CColor4f(in);
      break;
    case 0x8427539f:
      to.x50_ = CColor4f(in);
      break;
    case 0xb0abffdf:
      to.x60_ = CColor4f(in);
      break;
    case 0x03ab92ff:
      to.x70_ = CColor4f(in);
      break;
    case 0x157ee10b:
      to.x80_ = CVector3f(in);
      break;
    case 0x76a9b018:
      NScriptLoader::LoadEnums(to.x90_, in, context, LdrToEnum_TextPaneSourceTypes);
      break;
    case 0x348dcd58:
      NScriptLoader::LoadValues(to.xb8_, in, context);
      break;
    case 0x569604ad:
      to.mTextPaneJustHorz = LdrToEnum_TextPaneJustHorz(in);
      break;
    case 0x29fc01d6:
      to.mTextPaneJustVert = LdrToEnum_TextPaneJustVert(in);
      break;
    case 0x5464863b:
      to.xe8_ = in.ReadReal32();
      break;
    case 0x5afb3161:
      to.xec_ = in.ReadReal32();
      break;
    case 0x23f4331d:
      to.xf0_ = in.ReadInt32();
      break;
    case 0x5a2130b9:
      to.xf4_ = in.ReadReal32();
      break;
    case 0xcb7a5590:
      to.xf8_ = in.ReadReal32();
      break;
    case 0x63be4bd6:
      to.xfc_ = in.ReadReal32();
      break;
    case 0xb3e70d14:
      to.mRenderTargetScene = LdrToEnum_RenderTargetScene(in);
      break;
    case 0x4d9acf9d:
      to.x104_ = in.ReadUint32();
      break;
    case 0xf5ef62c1:
      to.x108_ = in.ReadUint32();
      break;
    case 0x4c613ed8:
      to.x10c_ = in.ReadBool();
      break;
    case 0x76af8e17:
      to.x10d_ = in.ReadBool();
      break;
    case 0x7a206003:
      to.x10e_ = in.ReadBool();
      break;
    case 0x2f16578c:
      to.x10f_ = in.ReadBool();
      break;
    case 0xa8ec2206:
      to.x110_ = in.ReadBool();
      break;
    case 0x7cc7ae51:
      to.x111_ = in.ReadBool();
      break;
    case 0x59f12b07:
      to.x112_ = in.ReadBool();
      break;
    case 0x5a6dfc28:
      to.x113_ = in.ReadBool();
      break;
    case 0xa5346cf7:
      to.x114_ = in.ReadBool();
      break;
    case 0xc83ca1a8:
      to.x115_ = in.ReadBool();
      break;
    case 0x47a1359d:
      to.x116_ = in.ReadBool();
      break;
    case 0xc7efaad1:
      to.x117_ = in.ReadBool();
      break;
    case 0x32f1e5a1:
      to.x118_ = in.ReadBool();
      break;
    case 0xea16c23b:
      to.x119_ = in.ReadBool();
      break;
    case 0x213ed93c:
      to.x11a_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTextPane::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x76a9b018:
      NScriptLoader::AddValuesSize< NUITextPaneGOC::ETextPaneSourceType >(size, in);
      in.SkipAhead(bytes);
      break;
    case 0x348dcd58:
      NScriptLoader::AddValuesSize< int >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTextPane::DeepCopyTo(const SLdrTextPane& from, SLdrTextPane& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x20_ = from.x20_;
  to.x30_ = from.x30_;
  to.x40_ = from.x40_;
  to.x50_ = from.x50_;
  to.x60_ = from.x60_;
  to.x70_ = from.x70_;
  to.x80_ = from.x80_;
  to.x90_ = from.x90_;
  to.xb8_ = from.xb8_;
  to.mTextPaneJustHorz = from.mTextPaneJustHorz;
  to.mTextPaneJustVert = from.mTextPaneJustVert;
  to.xe8_ = from.xe8_;
  to.xec_ = from.xec_;
  to.xf0_ = from.xf0_;
  to.xf4_ = from.xf4_;
  to.xf8_ = from.xf8_;
  to.xfc_ = from.xfc_;
  to.mRenderTargetScene = from.mRenderTargetScene;
  to.x104_ = from.x104_;
  to.x108_ = from.x108_;
  to.x10c_ = from.x10c_;
  to.x10d_ = from.x10d_;
  to.x10e_ = from.x10e_;
  to.x10f_ = from.x10f_;
  to.x110_ = from.x110_;
  to.x111_ = from.x111_;
  to.x112_ = from.x112_;
  to.x113_ = from.x113_;
  to.x114_ = from.x114_;
  to.x115_ = from.x115_;
  to.x116_ = from.x116_;
  to.x117_ = from.x117_;
  to.x118_ = from.x118_;
  to.x119_ = from.x119_;
  to.x11a_ = from.x11a_;
}

SLdrTextPane SLdrTextPane::MakeCopy(const SLdrTextPane& from) {
  SLdrTextPane copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTextPane);
