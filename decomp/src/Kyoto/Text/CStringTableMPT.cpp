#include "Kyoto/Text/CStringTableMPT.hpp"

#include "Kyoto/Basics/CStringExtras.hpp"
#include "rstl/reserve_by_doubling.hpp"

static const rstl::u16string skError = rstl::u16string_l(u"<ERROR>");
static const rstl::string skIdStart = rstl::string_l("[");
static const rstl::string skIdEnd = rstl::string_l("]_000");

// The last three characters of a string's name. Right up to 9 only: the game divides by ten twice for each digit.
static inline void SetIndex(rstl::string& name, uint index) {
  const ulong length = name.length();
  name.replace(length - 1, 1, 1, char('0' + index % 10));
  name.replace(length - 2, 1, 1, char('0' + index / 100 % 10));
  name.replace(length - 3, 1, 1, char('0' + index / 10000 % 10));
}

CStringTableMPT::CStringTableMPT(uint legacyId) : mLegacyId(0) {
  if (legacyId != 0) {
    BuildTextCache(legacyId);
  }
}

void CStringTableMPT::SetLegacyStringTableId(uint legacyId) {
  if (mLegacyId != legacyId) {
    BuildTextCache(legacyId);
  }
}

CStringTableMPT::~CStringTableMPT() {}

const rstl::u16string& CStringTableMPT::GetString(int index) const {
  return index < mStrings.size() ? mStrings[index] : GetErrorString();
}

const rstl::u16string& CStringTableMPT::GetErrorString() const { return skError; }

void CStringTableMPT::BuildTextCache(uint legacyId) {
  rstl::string name = BuildStringIdFromLegacyId(legacyId);
  SetIndex(name, 0);
  uint count = 0;
  while (CMessageTableManager::Instance()->StringExists(name.c_str())) {
    SetIndex(name, ++count);
  }
  rstl::reserve_by_doubling(mStrings, ulong(long(mStrings.size())) + count, count);
  rstl::u16string text;
  for (uint i = 0; i < count; ++i) {
    SetIndex(name, i);
    CMessageTableManager::Instance()->GetString(
        name.c_str(), rstl::reserved_vector< CMessageTableManager::STextParam, 5 >(),
        CMessageTableManager::kADS_No, text);
    mStrings.push_back(text);
  }
  mLegacyId = legacyId;
}

const rstl::u16string& CStringTableMPT::GetString(const char* id) {
  return CMessageTableManager::Instance()->GetString(id);
}

bool CStringTableMPT::GetString(
    const char* id, const rstl::reserved_vector< CMessageTableManager::STextParam, 5 >& params,
    rstl::u16string& out) {
  return CMessageTableManager::Instance()->GetString(id, params, CMessageTableManager::kADS_No, out);
}

rstl::string CStringTableMPT::BuildStringIdFromLegacyId(uint legacyId) {
  return skIdStart +
         CStringExtras::PadLeft(CStringExtras::CreateHexFromUInt64(legacyId, false), 8, '0') +
         skIdEnd;
}
