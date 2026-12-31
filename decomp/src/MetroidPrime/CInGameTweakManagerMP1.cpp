#define MPR_GUID_TEXT
#include "MetroidPrime/CInGameTweakManagerMP1.hpp"

#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Basics/CStringExtras.hpp"
#include "Kyoto/Basics/TTokenSet.hpp"
#include "Kyoto/Streams/CTextStream.hpp"
#include "rstl/string.inl"

extern "C" int sscanf(const char* str, const char* format, ...);

typedef TTokenSet< CTweakValueMP1::EType > CTypeTokens;

static const CTypeTokens::SToken skTypeTokens[] = {
    {"String", CTweakValueMP1::kT_String}, {"Int", CTweakValueMP1::kT_Int},
    {"Real", CTweakValueMP1::kT_Real},     {"Bool", CTweakValueMP1::kT_Bool},
    {"Audio", CTweakValueMP1::kT_Audio},   {nullptr, CTweakValueMP1::kT_Invalid},
};
static constexpr CTypeTokens skTypes(skTypeTokens);

static const CTweakValueMP1 skInvalidValue;

rstl::string TrimLeftRight(const rstl::string& str) {
  const rstl::string space(" \t\n\r\"");
  ulong first = str.find_first_not_of(space);
  ulong last = str.find_last_not_of(space);
  if (first == rstl::string::npos) {
    first = 0;
  }
  if (last == rstl::string::npos) {
    last = str.length();
  }
  return str.substr(first, last - first + 1);
}

// As in the GameCube game, any character of the tag will do as its start.
rstl::string GetTagAfterTag(const rstl::string& str, const rstl::string& tag) {
  const ulong pos = str.find_first_of(tag);
  if (pos == rstl::string::npos) {
    return rstl::string_l("");
  }
  return TrimLeftRight(str.substr(pos + tag.length(), rstl::string::npos));
}

CTweakValueMP1::CTweakValueMP1()
: mName(rstl::string_l("Invalid"))
, mType(kT_Invalid)
, mAudio(Audio::None())
, mString(rstl::string_l(""))
, mInt(0) {}

CTweakValueMP1::CTweakValueMP1(CTextInStream& in) : mType(kT_Invalid), mAudio(Audio::None()) {
  if (in.GetNextLine() == rstl::string_l("Value") && in.GetNextLine() == rstl::string_l("{")) {
    const rstl::string name = GetTagAfterTag(in.GetNextLine(), rstl::string_l("Name:"));
    const rstl::string type = GetTagAfterTag(in.GetNextLine(), rstl::string_l("Type:"));
    const rstl::string value = GetTagAfterTag(in.GetNextLine(), rstl::string_l("Value:"));
    mName = name;
    mType = skTypes.GetTokenByName(type.c_str());
    SetValueFromString(value);
    in.GetNextLine();
  }
}

void CTweakValueMP1::SetValueFromString(const rstl::string& str) {
  switch (mType) {
  case kT_String:
    mString = str;
    break;
  case kT_Int:
    mInt = CStringExtras::ConvertToInteger(str);
    break;
  case kT_Real:
    mReal = CStringExtras::ConvertToReal(str);
    break;
  case kT_Bool:
    mBool = rstl::istring(str.c_str()) == rstl::istring_l("True");
    break;
  case kT_Audio: {
    const rstl::vector< rstl::string > parts = CStringExtras::TokenizeString(str, ";", 16);
    if (parts.size() == 5) {
      mAudio.mFadeIn = CStringExtras::ConvertToReal(parts[0]);
      mAudio.mFadeOut = CStringExtras::ConvertToReal(parts[1]);
      mAudio.mVolume = CStringExtras::ConvertToReal(parts[2]);
      mAudio.mFileName = parts[3];
      mAudio.mResId = CObjectId::FromString(parts[4]);
    }
    break;
  }
  default:
    break;
  }
}

void CTweakValueMP1::PutTo(CTextOutStream& out) const {
  const rstl::string type(skTypes.GetNameByToken(mType));
  out.WriteString("Value\n{\n   Name: %s\n   Type: %s\n   Value: %s\n}\n", mName.c_str(),
                  type.c_str(), GetValueAsString().c_str());
}

rstl::string CTweakValueMP1::GetValueAsString() const {
  switch (mType) {
  case kT_String:
    return mString;
  case kT_Int:
    return rstl::string(CBasics::Stringize("%d", mInt));
  case kT_Real:
    return rstl::string(CBasics::Stringize("%f", mReal));
  case kT_Bool:
    return rstl::string_l(mBool ? "True" : "False");
  case kT_Audio:
    return rstl::string(CBasics::Stringize("%f;%f;%f;%s;%s", mAudio.mFadeIn, mAudio.mFadeOut,
                                           mAudio.mVolume, mAudio.mFileName.c_str(),
                                           mAudio.mResId.AsString().c_str()));
  default:
    return rstl::string_l("");
  }
}

CTweakValueMP1 CTweakValueMP1::CreateString(const rstl::string& name, const rstl::string& value) {
  return CTweakValueMP1(name, kT_String, Audio::None(), value);
}

CTweakValueMP1 CTweakValueMP1::CreateInt(const rstl::string& name, int value) {
  CTweakValueMP1 result(name, kT_Int, Audio::None(), rstl::string());
  result.mInt = value;
  return result;
}

CTweakValueMP1 CTweakValueMP1::CreateReal(const rstl::string& name, float value) {
  CTweakValueMP1 result(name, kT_Real, Audio::None(), rstl::string());
  result.mReal = value;
  return result;
}

CTweakValueMP1 CTweakValueMP1::CreateBool(const rstl::string& name, bool value) {
  CTweakValueMP1 result(name, kT_Bool, Audio::None(), rstl::string());
  result.mBool = value;
  return result;
}

CTweakValueMP1 CTweakValueMP1::CreateAudio(const rstl::string& name, const Audio& value) {
  return CTweakValueMP1(name, kT_Audio, value, rstl::string());
}

static inline bool SameName(const rstl::string& a, const rstl::string& b) {
  return rstl::istring(a.c_str()) == rstl::istring(b.c_str());
}

CInGameTweakManagerMP1::CInGameTweakManagerMP1() {}

void CInGameTweakManagerMP1::AddTweakValue(const CTweakValueMP1& value) {
  for (auto it = mValues.begin(); it != mValues.end(); ++it) {
    if (SameName(it->GetName(), value.GetName())) {
      *it = value;
      return;
    }
  }
  mValues.reserve(mValues.size() + 1);
  mValues.push_back(value);
}

bool CInGameTweakManagerMP1::HasTweakValue(const rstl::string& name) const {
  for (auto it = mValues.begin(); it != mValues.end(); ++it) {
    if (SameName(it->GetName(), name)) {
      return true;
    }
  }
  return false;
}

const CTweakValueMP1& CInGameTweakManagerMP1::GetTweakValue(const rstl::string& name) const {
  for (auto it = mValues.begin(); it != mValues.end(); ++it) {
    if (SameName(it->GetName(), name)) {
      return *it;
    }
  }
  return skInvalidValue;
}

void CInGameTweakManagerMP1::Read(CTextInStream& in) {
  mValues.clear();
  if (in.GetNextLine() == rstl::string_l("TweakFile")) {
    int version = 0;
    const rstl::string versionLine = in.GetNextLine();
    if (sscanf(versionLine.c_str(), "Version %d", &version) == 1 && version == 1) {
      int count = 0;
      const rstl::string countLine = in.GetNextLine();
      if (sscanf(countLine.c_str(), "Value Count: %d", &count) == 1) {
        mValues.reserve(count);
        for (int i = 0; i < count && !in.IsEOF(); ++i) {
          ReadTweakValue(in);
        }
      }
    }
  }
}

void CInGameTweakManagerMP1::ReadTweakValue(CTextInStream& in) {
  const CTweakValueMP1 value(in);
  if (value.GetType() != CTweakValueMP1::kT_Invalid) {
    AddTweakValue(value);
  }
}

void CInGameTweakManagerMP1::PutTo(CTextOutStream& out) const {
  out.WriteString("TweakFile\n");
  out.WriteString("Version %d\n", 1);
  out.WriteString("Value Count: %d\n", mValues.size());
  for (int i = 0; i < mValues.size(); ++i) {
    mValues[i].PutTo(out);
  }
}

bool CInGameTweakManagerMP1::ReadFromPCHost(const rstl::string&) { return false; }

bool CInGameTweakManagerMP1::WriteToPCHost(const rstl::string&) const { return false; }

// Ids are 128 bits now: with these formats only their first 32 end up in the names, and the next.
rstl::string CInGameTweakManagerMP1::GetIdentifierForWorldDefaultMusic(CObjectId world) {
  return rstl::string(CBasics::Stringize("WorldDefault: %8.8x", world));
}

// The world and the area are swapped, as in the GameCube game.
rstl::string CInGameTweakManagerMP1::GetIdentifierForMidiEvent(CObjectId world, CObjectId area,
                                                               const rstl::string& name) {
  return rstl::string(
      CBasics::Stringize("World %8.8x Area %8.8x MidiObject: %s", area, world, name.c_str()));
}

rstl::string CInGameTweakManagerMP1::GetIdentifierForMusicEvent(CObjectId area,
                                                                const rstl::string& name) {
  return rstl::string(CBasics::Stringize("Area %8.8x MusicObject: %s", area, name.c_str()));
}

rstl::vector< CTweakValueMP1 > CInGameTweakManagerMP1::GetTweaksInWorld(CObjectId world) const {
  rstl::vector< CTweakValueMP1 > values;
  values.reserve(8);
  const rstl::istring prefix(CBasics::Stringize("World %8.8x", world));
  for (int i = 0; i < mValues.size(); ++i) {
    const CTweakValueMP1& value = mValues[i];
    if (rstl::istring(value.GetName().c_str()).find_first_of(prefix) != rstl::istring::npos) {
      values.reserve(values.size() + 1);
      values.push_back(value);
    }
  }
  return values;
}

rstl::vector< CObjectId > CInGameTweakManagerMP1::GetSongAssetsInWorld(CObjectId world) const {
  const rstl::vector< CTweakValueMP1 > values = GetTweaksInWorld(world);
  rstl::vector< CObjectId > songs;
  songs.reserve(values.size());
  for (int i = 0; i < values.size(); ++i) {
    const CTweakValueMP1& value = values[i];
    if (value.GetName().find_first_of(rstl::string_l("MidiObject")) != rstl::string::npos &&
        value.GetAudio().GetResId() != gkInvalidAssetId) {
      songs.push_back(value.GetAudio().GetResId());
    }
  }
  return songs;
}
