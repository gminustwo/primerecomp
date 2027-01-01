#include "Kyoto/Text/CMessageTableManager.hpp"

#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Basics/COsContext.hpp"
#include "Kyoto/Basics/CStringExtras.hpp"
#include "Kyoto/CCRC32.hpp"
#include "Kyoto/Text/CMessageTable.hpp"
#include "libm.h"
#include "rstl/algorithm.hpp"
#include "rstl/new.hpp"
#include "rstl/reserve_by_doubling.hpp"

static int sInitializeCount = 0;
static CMessageTableManager* spInstance = nullptr;

static const rstl::u16string skDigits = rstl::u16string_l(u"0123456789");
static const rstl::u16string skError = rstl::u16string_l(u"<ERROR>");
static const rstl::u16string skNoNumbers = rstl::u16string_l(u"<NO LOCALIZED NUMBERS>");
static const rstl::u16string skParamNames[5] = {
    rstl::u16string_l(u"{0}"), rstl::u16string_l(u"{1}"), rstl::u16string_l(u"{2}"),
    rstl::u16string_l(u"{3}"), rstl::u16string_l(u"{4}")};

static const float skEpsilon = 1e-05f;

namespace {

class CMessageTableLock {
public:
  inline explicit CMessageTableLock(CMutex& mutex) : mMutex(mutex) { mMutex.Lock(); }
  inline ~CMessageTableLock() { mMutex.Unlock(); }

private:
  CMutex& mMutex;
};

} // namespace

// The number's own digits, the last one first.
static inline int SplitDigits(int (&places)[32], int number) {
  int count = 0;
  do {
    places[count++] = number % 10;
    number /= 10;
  } while (number > 0);
  return count;
}

// With zeros in front of it for at least so many digits.
static inline rstl::u16string FormatInteger(rstl::u16string digits, int number, int minDigits) {
  rstl::u16string result;
  if (digits.length() < 10) {
    return result;
  }
  if (number < 0) {
    result += u'-';
  }
  int places[32];
  const int count = SplitDigits(places, number < 0 ? -number : number);
  if (minDigits > count) {
    result.append(minDigits - count, digits[0]);
  }
  for (int i = count; i > 0; --i) {
    result += digits[places[i - 1]];
  }
  return result;
}

static inline rstl::u16string FormatReal(rstl::u16string digits, float number, int minDecimals,
                                         int maxDecimals, int minLength, char16_t separator) {
  rstl::u16string result;
  if (digits.length() < 10) {
    return result;
  }
  const float value = __builtin_fabsf(number);
  if (value < skEpsilon) {
    result += digits[0];
    if (minDecimals > 0 || minLength > 0) {
      result += separator;
      const int zeros = rstl::max_val(minLength - 2, minDecimals);
      if (zeros > 0) {
        result.append(zeros, digits[0]);
      } else {
        result += digits[0];
      }
    }
    return result;
  }
  if (number < 0.0f) {
    result += u'-';
  }
  const float whole = __builtin_floorf(value);
  if (whole >= 1.0f || __builtin_fabsf(1.0f - whole) < skEpsilon) {
    int places[32];
    for (int i = SplitDigits(places, int(whole)); i > 0; --i) {
      result += digits[places[i - 1]];
    }
  } else {
    result += digits[0];
  }
  if (__builtin_fabsf(value - whole) < skEpsilon && minDecimals <= 0 &&
      result.length() >= ulong(long(minLength))) {
    return result;
  }
  result += separator;
  int decimals = 0;
  float rest = value - whole;
  while (decimals < maxDecimals && !(rest <= 0.0f) && !(__builtin_fabsf(0.0f - rest) < skEpsilon)) {
    rest *= 10.0f;
    result += digits[int(__builtin_floorf(rest))];
    rest -= __builtin_floorf(rest);
    ++decimals;
  }
  const int zeros = rstl::max_val(minLength - int(result.length()), minDecimals - decimals);
  if (zeros == 0 && decimals == 0) {
    result += digits[0];
  } else if (zeros > 0) {
    result.append(zeros, digits[0]);
  }
  return result;
}

CMessageTableManager::CMessageTableManager() : mMutex(CMutex::kR_No) {}

CMessageTableManager::~CMessageTableManager() {}

CMessageTableManager* CMessageTableManager::Instance() { return spInstance; }

void CMessageTableManager::Initialize() {
  if (sInitializeCount++ == 0) {
    spInstance = NEW CMessageTableManager();
  }
}

bool CMessageTableManager::IsInitialized() { return spInstance != nullptr; }

void CMessageTableManager::Shutdown() {
  if (--sInitializeCount == 0) {
    delete spInstance;
    spInstance = nullptr;
  }
}

void CMessageTableManager::AddMessageTable(const CMessageTable& table) {
  const CMessageTableLock lock(mMutex);
  const CObjectId id = table.GetId();
  if (rstl::find(mTables.begin(), mTables.end(), id) != mTables.end()) {
    return;
  }
  rstl::reserve_by_doubling(mTables, ulong(long(mTables.size())) + 1, 1);
  mTables.push_back(id);
  const COsContext::ERegion region = COsContext::GetRegion();
  const COsContext::ELanguage language = COsContext::GetLanguage();
  const int count = table.GetNumStrings(region, language);
  for (int i = 0; i < count; ++i) {
    const rstl::string name = table.GetStringNameByIndex(region, language, i);
    const uint sum = CCRC32::CalculateOnString(name.c_str(), uint(-1));
    if (mStrings.find_sorted(sum) == nullptr) {
      const char16_t* text = table.GetStringByIndex(region, language, i);
      const int length = table.GetStringLengthByIndex(region, language, i);
      rstl::reserve_by_doubling(mStrings, ulong(long(mStrings.size())) + 1, 1);
      rstl::u16string copy(ulong(long(length)), u'X');
      CBasics::FastMemCopy(copy.nc_data(), text, ulong(long(length)) * 2);
      mStrings.insert_sorted(uint(sum), SStringEntry(copy, id));
    }
  }
}

void CMessageTableManager::RemoveMessageTable(const CObjectId& id) {
  const CMessageTableLock lock(mMutex);
  const rstl::vector< CObjectId >::iterator table = rstl::find(mTables.begin(), mTables.end(), id);
  if (table == mTables.end()) {
    return;
  }
  mTables.erase(table);
  rstl::vector< SStringEntry >& entries = mStrings.values();
  for (rstl::vector< SStringEntry >::iterator it = entries.begin(); it != entries.end();) {
    if (it->mTable == id) {
      mStrings.keys().erase(mStrings.keys().begin() + (it - entries.begin()));
      it = entries.erase(it);
    } else {
      ++it;
    }
  }
}

bool CMessageTableManager::StringExists(const char* id) const {
  const CMessageTableLock lock(mMutex);
  return mStrings.find_sorted(CCRC32::CalculateOnString(id, uint(-1))) != nullptr;
}

const rstl::u16string& CMessageTableManager::GetString(const char* id) const {
  const CMessageTableLock lock(mMutex);
  const SStringEntry* entry = mStrings.find_sorted(CCRC32::CalculateOnString(id, uint(-1)));
  return entry != nullptr ? entry->mText : skError;
}

bool CMessageTableManager::GetString(const char* id,
                                     const rstl::reserved_vector< STextParam, 5 >& params,
                                     EAllowDebugString allowDebug, rstl::u16string& out) const {
  const CMessageTableLock lock(mMutex);
  bool found = GetStringInternal(id, allowDebug, out);
  if (params.empty()) {
    return found;
  }
  rstl::u16string digits = skDigits;
  if (found && !GetStringInternal("GEN_Inventory_Numbers", allowDebug, digits)) {
    out = skNoNumbers;
    return false;
  }
  for (int i = 0; i < params.size() && i < 5; ++i) {
    const STextParam& param = params[i];
    if (param.mNumber.valid() && !param.mText.valid() && !param.mReal.valid()) {
      const rstl::u16string number =
          FormatInteger(digits, (*param.mNumber).mValue, (*param.mNumber).mMinDigits);
      const rstl::u16string text = CStringExtras::ReplaceAll(out, skParamNames[i], number);
      out = text;
    } else if (!param.mNumber.valid() && param.mReal.valid() && !param.mText.valid()) {
      const SReal& real = *param.mReal;
      const rstl::u16string number = FormatReal(digits, real.mValue, real.mMinDecimals,
                                                real.mMaxDecimals, real.mMinLength,
                                                GetDecimalSeparator());
      const rstl::u16string text = CStringExtras::ReplaceAll(out, skParamNames[i], number);
      out = text;
    } else if (!param.mNumber.valid() && !param.mReal.valid() && param.mText.valid()) {
      const rstl::u16string text = CStringExtras::ReplaceAll(out, skParamNames[i], *param.mText);
      out = text;
    } else {
      found = false;
    }
  }
  return found;
}

bool CMessageTableManager::GetStringInternal(const char* id, EAllowDebugString allowDebug,
                                             rstl::u16string& out) const {
  if (const SStringEntry* entry =
          mStrings.find_sorted(CCRC32::CalculateOnString(id, uint(-1)))) {
    out = entry->mText;
    return true;
  }
  out = skError;
  return false;
}

char16_t CMessageTableManager::GetDecimalSeparator() const {
  const COsContext::ELanguage language = COsContext::GetLanguage();
  const COsContext::ERegion region = COsContext::GetRegion();
  if (language == COsContext::kLA_French ||
      (language == COsContext::kLA_Spanish && region == COsContext::kRE_Europe)) {
    return u',';
  }
  return u'.';
}

// Spelled out so that the checker knows their parameters.
typedef rstl::vector< uint > TSums;
typedef rstl::vector< CMessageTableManager::SStringEntry > TEntries;
template TSums::iterator TSums::emplace(TSums::iterator, uint&&);
template TEntries::iterator TEntries::emplace(TEntries::iterator,
                                              CMessageTableManager::SStringEntry&&);
