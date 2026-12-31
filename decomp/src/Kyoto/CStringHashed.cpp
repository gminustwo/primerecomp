#include "Kyoto/CStringHashed.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CStrToLower.hpp"
#include "Kyoto/Basics/CStringExtras.hpp"
#include "rstl/single_ptr.hpp"

// Longer texts are converted on the heap.
static const uint kMaxLengthOnStack = 0x3ff;

static inline char* AllocBuffer(uint size) {
  return static_cast< char* >(
      CMemory::Alloc(size, IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "char"));
}

static inline uint Hash(const char* text, int length) {
  return CFnvHash::GetStringHash32(text, length, CFnvHash::skStart32);
}

template < typename T >
static inline bool IsSame(const T& a, const T& b) {
  return a.GetHash() == b.GetHash() && a.GetString().size() == b.GetString().size() &&
         CStringExtras::EquateSameSize(a.GetString(), b.GetString());
}

CStringHashedCase::~CStringHashedCase() {}

rstl::optional_object< int > CStringHashedCase::FindInVector(const CStringHashedCase& text,
                                                             const CStringHashedCase* items,
                                                             int count) {
  for (int i = 0; i < count; ++i) {
    if (IsSame(items[i], text)) {
      return i;
    }
  }
  return rstl::optional_object< int >();
}

rstl::optional_object< int > CStringHashedCase::FindInVectorByHash(uint hash,
                                                                   const CStringHashedCase* items,
                                                                   int count) {
  for (int i = 0; i < count; ++i) {
    if (items[i].mHash == hash) {
      return i;
    }
  }
  return rstl::optional_object< int >();
}

rstl::optional_object< int > CStringHashedCase::FindInVectorByHash(
    const CStringHashedCase& text, const rstl::vector< CStringHashedCase >& items) {
  return FindInVectorByHash(text.mHash, items.data(), items.size());
}

void CStringHashedCase::DestructInPlace(int count, CStringHashedCase* items) {
  for (int i = 0; i < count; ++i) {
    items[i].~CStringHashedCase();
  }
}

uint CStringHashed::BuildLowerCaseHash(const rstl::string& text) {
  CStrToLower lower(text.data());
  rstl::single_ptr< char > heap;
  char* buffer;
  if (lower.GetLength() > kMaxLengthOnStack) {
    buffer = AllocBuffer(lower.GetLength() + 1);
    heap.reset(buffer);
  } else {
    buffer = static_cast< char* >(__builtin_alloca(lower.GetLength() + 1));
  }
  return Hash(lower.Convert(buffer), text.size());
}

void CStringHashed::BuildHashes(const rstl::string& text) {
  CStrToLower lower(text.data());
  rstl::single_ptr< char > heap;
  char* buffer;
  if (lower.GetLength() > kMaxLengthOnStack) {
    buffer = AllocBuffer(lower.GetLength() + 1);
    heap.reset(buffer);
  } else {
    buffer = static_cast< char* >(__builtin_alloca(lower.GetLength() + 1));
  }
  const char* converted = lower.Convert(buffer);
  mHash = mLowerCaseHash = Hash(text.data(), text.size());
  if (lower.HasCapitals()) {
    mLowerCaseHash = Hash(converted, text.size());
  }
}

rstl::optional_object< int > CStringHashed::FindInVector(
    const CStringHashed& text, const rstl::vector< CStringHashed >& items) {
  const int count = items.size();
  for (int i = 0; i < count; ++i) {
    if (IsSame(items[i], text)) {
      return i;
    }
  }
  return rstl::optional_object< int >();
}

rstl::optional_object< int > CStringHashed::FindInVectorCaseInsensitive(
    const CStringHashed& text, const rstl::vector< CStringHashed >& items) {
  const int count = items.size();
  for (int i = 0; i < count; ++i) {
    const CStringHashed& item = items[i];
    if (text.mLowerCaseHash == item.mLowerCaseHash && text.mString.size() == item.mString.size() &&
        (IsSame(text, item) || CStringExtras::EquateCaseInsensitive(text.mString, item.mString))) {
      return i;
    }
  }
  return rstl::optional_object< int >();
}

CStringHashed string_hashed_l(const char* text) { return CStringHashed(rstl::string_l(text)); }

CStringHashed string_hash_convert_todo(const CStringHashedCase& text) {
  return CStringHashed(text.GetString());
}

CStringHashedCase string_hash_convert_todo(const CStringHashed& text) {
  return CStringHashedCase(text.GetString());
}

CStringHashedCase string_hashed_case_l(const char* text) {
  return CStringHashedCase(rstl::string_l(text));
}

bool CTextHashedCase::EquateSameSizeText(const char* text) const {
  for (int i = 0; i < mSize; ++i) {
    if (text[i] != mText[i]) {
      return false;
    }
  }
  return true;
}
