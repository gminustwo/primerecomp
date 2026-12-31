// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrUIListView.hpp"

SLdrUIListView::SLdrUIListView()
: x30_(CDataEnumValue::Invalid())
, x34_(CDataEnumValue::Invalid())
, x38_(false)
, x39_(false) {}

SLdrUIListView::~SLdrUIListView() {}

void SLdrUIListView::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrUIListView::Load(SLdrUIListView& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x077b209e:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    case 0xc8db76ee:
      to.x30_ = CDataEnumValue(in);
      break;
    case 0x34a273c4:
      to.x34_ = CDataEnumValue(in);
      break;
    case 0xa5cb80ef:
      to.x38_ = in.ReadBool();
      break;
    case 0x18ea6854:
      to.x39_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrUIListView::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x077b209e:
      NScriptLoader::AddListSize< SLdrListItem >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrUIListView::DeepCopyTo(const SLdrUIListView& from, SLdrUIListView& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
  to.x39_ = from.x39_;
}

SLdrUIListView SLdrUIListView::MakeCopy(const SLdrUIListView& from) {
  SLdrUIListView copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrUIListView);
