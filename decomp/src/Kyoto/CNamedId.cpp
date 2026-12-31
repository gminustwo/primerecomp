#define MPR_GUID_TEXT
#include "Kyoto/CNamedId.hpp"

CNamedId::CNamedId(const CGuid& id, const CStringHashedCase& name) : mId(id), mName(name) {}

CNamedId::~CNamedId() {}

CNamedId CNamedId::LoadFromString(const rstl::string& text) {
  const ulong separator = text.find('|');
  return CNamedId(CGuid::FromString(rstl::string(text.data(), separator)),
                  CStringHashedCase(rstl::string(rstl::string::literal_t(), text.data() + separator + 1).substr(0ul, rstl::string::npos)));
}

rstl::string CNamedId::ToString() const {
  rstl::string text = mId.AsString();
  text += '|';
  text += mName.GetString();
  return text;
}
