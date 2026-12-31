// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrUIWidget.hpp"

SLdrUIWidget::SLdrUIWidget()
: x8_(CDataEnumValue::Invalid())
, xc_(CDataEnumValue::Invalid())
, x10_(CDataEnumValue::Invalid())
, x14_(CDataEnumValue::Invalid())
, x18_(CDataEnumValue::Invalid())
, mUIWidgetState(ELdrUIWidgetState(0))
, x20_(ELdrUIWidgetAction(0))
, x24_(ELdrUIWidgetAction(0))
, mUITouchProcess(ELdrUITouchProcess(0))
, x2c_(ELdrUIWidgetAction(0))
, x30_(ELdrUIWidgetAction(0))
, x34_(ELdrUIWidgetAction(0))
, x38_(ELdrUIWidgetAction(0))
, x3c_(ELdrUIWidgetAction(0))
, x40_(ELdrUIWidgetAction(0))
, x44_(ELdrUIWidgetAction(0))
, x48_(ELdrUIWidgetAction(0))
, x4c_(false)
, x4d_(false)
, x4e_(false)
, x4f_(false) {}

SLdrUIWidget::~SLdrUIWidget() {}

void SLdrUIWidget::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrUIWidget::Load(SLdrUIWidget& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1ff90633:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0xe21746fe:
      to.xc_ = CDataEnumValue(in);
      break;
    case 0x412b3b88:
      to.x10_ = CDataEnumValue(in);
      break;
    case 0x77ba9ac7:
      to.x14_ = CDataEnumValue(in);
      break;
    case 0x905d2a81:
      to.x18_ = CDataEnumValue(in);
      break;
    case 0x701f151b:
      to.mUIWidgetState = LdrToEnum_UIWidgetState(in);
      break;
    case 0x2825da87:
      to.x20_ = LdrToEnum_UIWidgetAction(in);
      break;
    case 0xa28f4e13:
      to.x24_ = LdrToEnum_UIWidgetAction(in);
      break;
    case 0xae244403:
      to.mUITouchProcess = LdrToEnum_UITouchProcess(in);
      break;
    case 0xbef288c6:
      to.x2c_ = LdrToEnum_UIWidgetAction(in);
      break;
    case 0x69d17428:
      to.x30_ = LdrToEnum_UIWidgetAction(in);
      break;
    case 0xa66e590d:
      to.x34_ = LdrToEnum_UIWidgetAction(in);
      break;
    case 0x3029a349:
      to.x38_ = LdrToEnum_UIWidgetAction(in);
      break;
    case 0xa77df54f:
      to.x3c_ = LdrToEnum_UIWidgetAction(in);
      break;
    case 0x65c782c3:
      to.x40_ = LdrToEnum_UIWidgetAction(in);
      break;
    case 0x70c3ac33:
      to.x44_ = LdrToEnum_UIWidgetAction(in);
      break;
    case 0x312a028d:
      to.x48_ = LdrToEnum_UIWidgetAction(in);
      break;
    case 0x50b41230:
      to.x4c_ = in.ReadBool();
      break;
    case 0xc92733e3:
      to.x4d_ = in.ReadBool();
      break;
    case 0x5be64756:
      to.x4e_ = in.ReadBool();
      break;
    case 0xfe70c551:
      to.x4f_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrUIWidget::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrUIWidget::DeepCopyTo(const SLdrUIWidget& from, SLdrUIWidget& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
  to.mUIWidgetState = from.mUIWidgetState;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
  to.mUITouchProcess = from.mUITouchProcess;
  to.x2c_ = from.x2c_;
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
  to.x3c_ = from.x3c_;
  to.x40_ = from.x40_;
  to.x44_ = from.x44_;
  to.x48_ = from.x48_;
  to.x4c_ = from.x4c_;
  to.x4d_ = from.x4d_;
  to.x4e_ = from.x4e_;
  to.x4f_ = from.x4f_;
}

SLdrUIWidget SLdrUIWidget::MakeCopy(const SLdrUIWidget& from) {
  SLdrUIWidget copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrUIWidget);
