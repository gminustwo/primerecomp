#include "Kyoto/Text/CMessageTable.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/NAssetTypesList.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "Kyoto/Text/CMessageTableManager.hpp"
#include "libms/libms.h"

static const COsContext::ERegion kRE_Australia = COsContext::ERegion(3); // by its code

static const char* const skRegionCodes[] = {"JP", "US", "EU", "AU", "CH", "KO", "TW"};
static const char* const skLanguageCodes[] = {"JP", "EN", "FR", "GE", "IT", "SP", "DU",
                                              "PO", "RU", "TW", "SC", "TC", "KO"};

static const rstl::string skJapanese = rstl::string_l("Japanese");
static const rstl::string skEnglish = rstl::string_l("English");
static const rstl::string skFrench = rstl::string_l("French");
static const rstl::string skGerman = rstl::string_l("German");
static const rstl::string skItalian = rstl::string_l("Italian");
static const rstl::string skSpanish = rstl::string_l("Spanish");
static const rstl::string skDutch = rstl::string_l("Dutch");
static const rstl::string skPortuguese = rstl::string_l("Portuguese");
static const rstl::string skRussian = rstl::string_l("Russian");
static const rstl::string skTaiwanese = rstl::string_l("Taiwanese");
static const rstl::string skSimplifiedChinese = rstl::string_l("SimplifiedChinese");
static const rstl::string skTraditionalChinese = rstl::string_l("TraditionalChinese");
static const rstl::string skKorean = rstl::string_l("Korean");

static void* AllocateForMessages(size_t size) {
  return CMemory::Alloc(size, IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "uint8");
}

static void FreeForMessages(void* memory) { CMemory::Free(memory); }

// By the first two letters of a chunk's type.
static inline COsContext::ERegion RegionFromType(const rstl::string& type) {
  if (type[0] == 'J' && type[1] == 'P') {
    return COsContext::kRE_Japan;
  }
  if (type[0] == 'U' && type[1] == 'S') {
    return COsContext::kRE_America;
  }
  if (type[0] == 'E' && type[1] == 'U') {
    return COsContext::kRE_Europe;
  }
  if (type[0] == 'A' && type[1] == 'U') {
    return kRE_Australia;
  }
  if (type[0] == 'C' && type[1] == 'H') {
    return COsContext::kRE_China;
  }
  if (type[0] == 'K' && type[1] == 'O') {
    return COsContext::kRE_Korea;
  }
  if (type[0] == 'T' && type[1] == 'W') {
    return COsContext::kRE_Taiwan;
  }
  return COsContext::kRE_America;
}

// -1 for another type.
static inline int IndexFromType(uint type) {
  const rstl::string name(reinterpret_cast< const char* >(&type), sizeof(type));
  const COsContext::ERegion region = RegionFromType(name);
  for (uint i = 0; i < 13; ++i) {
    const char* regionCode = skRegionCodes[region];
    const char* languageCode = skLanguageCodes[i];
    if ((uchar(regionCode[0]) | uchar(regionCode[1]) << 8 | uchar(languageCode[0]) << 16 |
         uchar(languageCode[1]) << 24) == type) {
      return region * 13 + i;
    }
  }
  return -1;
}

CMessageTable::CMessageTable() : mId(CObjectId::Invalid()), mMessages(), mData() {}

CMessageTable::CMessageTable(const rstl::auto_ptr< uchar >& data, ulong headerSize, ulong size,
                             CObjectId id)
: mId(id), mMessages(), mData(data) {
  LMS_SetMemFuncs(AllocateForMessages, FreeForMessages);
  CMemoryInStream in(mData.get(), headerSize + size);
  in.SkipAhead(headerSize);
  while (in.GetReadPosition() < size) {
    const CChunkDescriptor chunk(in);
    const uint type = chunk.GetType().GetValue();
    if (type == 'AXOV') {
      const int count = in.ReadInt32();
      for (int i = 0; i < count; ++i) {
        const CGuid sample(in);
        const rstl::string text(in);
        CAudioManager::AddToSubtitleMap(sample, text, id);
      }
      continue;
    }
    const int index = IndexFromType(type);
    if (index != -1) {
      mMessages[index] = LMS_InitMessage(mData.get() + in.GetReadPosition());
    }
    in.SkipAhead(chunk.GetSize());
  }
  CMessageTableManager::Instance()->AddMessageTable(*this);
}

CMessageTable::~CMessageTable() {
  CAudioManager::RemoveSubtitlesFromMap(mId);
  CMessageTableManager::Instance()->RemoveMessageTable(mId);
  for (uint i = 0; i < skNumRegions * skNumLanguages; ++i) {
    if (mMessages[i] != nullptr) {
      LMS_CloseMessage(mMessages[i]);
      mMessages[i] = nullptr;
    }
  }
}

uint CMessageTable::CurrentVersion() {
  return NAssetTypesList::query_asset_type_info_by_type('MSBT')->mVersion;
}

const char* CMessageTable::GetRegionCode(COsContext::ERegion region) {
  return skRegionCodes[int(region) == -1 ? COsContext::kRE_America : region];
}

const char* CMessageTable::GetLanguageCode(COsContext::ELanguage language) {
  return skLanguageCodes[int(language) == -1 ? COsContext::kLA_English : language];
}

COsContext::ELanguage CMessageTable::GetLanguageFromName(const rstl::string& name) {
  if (name.find(skJapanese) == 0) {
    return COsContext::kLA_Japanese;
  }
  if (name.find(skEnglish) == 0) {
    return COsContext::kLA_English;
  }
  if (name.find(skFrench) == 0) {
    return COsContext::kLA_French;
  }
  if (name.find(skGerman) == 0) {
    return COsContext::kLA_German;
  }
  if (name.find(skItalian) == 0) {
    return COsContext::kLA_Italian;
  }
  if (name.find(skSpanish) == 0) {
    return COsContext::kLA_Spanish;
  }
  if (name.find(skDutch) == 0) {
    return COsContext::kLA_Dutch;
  }
  if (name.find(skPortuguese) == 0) {
    return COsContext::kLA_Portuguese;
  }
  if (name.find(skRussian) == 0) {
    return COsContext::kLA_Russian;
  }
  if (name.find(skTaiwanese) == 0) {
    return COsContext::kLA_Taiwanese;
  }
  if (name.find(skSimplifiedChinese) == 0) {
    return COsContext::kLA_SimplifiedChinese;
  }
  if (name.find(skTraditionalChinese) == 0) {
    return COsContext::kLA_TraditionalChinese;
  }
  if (name.find(skKorean) == 0) {
    return COsContext::kLA_Korean;
  }
  return COsContext::ELanguage(-1);
}

bool CMessageTable::LanguageUsesWordSeparation(COsContext::ELanguage language) {
  switch (language) {
  case COsContext::kLA_Japanese:
  case COsContext::kLA_Taiwanese:
  case COsContext::kLA_SimplifiedChinese:
  case COsContext::kLA_TraditionalChinese:
    return false;
  default:
    return true;
  }
}

int CMessageTable::GetVerifiedLanguageIndex(COsContext::ERegion region,
                                            COsContext::ELanguage language) const {
  const int index = LanguageIndex(region, language);
  return mMessages[index] != nullptr ? index : DefaultRegionLanguage(region);
}

int CMessageTable::DefaultRegionLanguage(COsContext::ERegion region) const {
  switch (region) {
  case COsContext::kRE_Japan:
    return LanguageIndex(region, COsContext::kLA_Japanese);
  case COsContext::kRE_America:
  case COsContext::kRE_Europe:
  case kRE_Australia:
    return LanguageIndex(region, COsContext::kLA_English);
  case COsContext::kRE_China:
    return LanguageIndex(region, COsContext::kLA_SimplifiedChinese);
  case COsContext::kRE_Korea:
    return LanguageIndex(region, COsContext::kLA_Korean);
  case COsContext::kRE_Taiwan:
    return LanguageIndex(region, COsContext::kLA_Taiwanese);
  default:
    return LanguageIndex(COsContext::kRE_America, COsContext::kLA_English);
  }
}

const char16_t* CMessageTable::GetStringByIndex(COsContext::ERegion region,
                                                COsContext::ELanguage language, int index) const {
  const LMS_Message* message = GetMessage(region, language);
  if (message == nullptr) {
    return nullptr;
  }
  const char16_t* text = static_cast< const char16_t* >(LMS_GetText(message, index));
  return text != nullptr ? text : u"<Invalid Index>";
}

const char16_t* CMessageTable::GetStringByName(COsContext::ERegion region,
                                               COsContext::ELanguage language,
                                               const char* name) const {
  const LMS_Message* message = GetMessage(region, language);
  if (message == nullptr) {
    return nullptr;
  }
  const char16_t* text = static_cast< const char16_t* >(LMS_GetTextByLabel(message, name));
  return text != nullptr ? text : u"<Invalid Name>";
}

int CMessageTable::GetStringIndex(COsContext::ERegion region, COsContext::ELanguage language,
                                  const char* name) const {
  const LMS_Message* message = GetMessage(region, language);
  return message != nullptr ? LMS_GetTextIndexByLabel(message, name) : -1;
}

bool CMessageTable::HasStringName(COsContext::ERegion region, COsContext::ELanguage language,
                                  const char* name) const {
  const LMS_Message* message = GetMessage(region, language);
  return message != nullptr && LMS_GetTextIndexByLabel(message, name) != LMS_NotFound;
}

int CMessageTable::GetNumStrings(COsContext::ERegion region, COsContext::ELanguage language) const {
  const LMS_Message* message = GetMessage(region, language);
  return message != nullptr ? LMS_GetTextNum(message) : 0;
}

rstl::string CMessageTable::GetStringNameByIndex(COsContext::ERegion region,
                                                 COsContext::ELanguage language, int index) const {
  rstl::string name;
  if (const LMS_Message* message = GetMessage(region, language)) {
    char label[256];
    LMS_GetLabelByTextIndex(message, index, label);
    name = label;
  }
  return name;
}

int CMessageTable::GetStringLengthByIndex(COsContext::ERegion region,
                                          COsContext::ELanguage language, int index) const {
  const LMS_Message* message = GetMessage(region, language);
  return message != nullptr ? LMS_GetTextSize(message, index) >> 1 : 0;
}

// Asks for every text both ways and does nothing with the answers.
void CMessageTable::UnitTest(COsContext::ERegion region, COsContext::ELanguage language) const {
  const LMS_Message* message = GetMessage(region, language);
  if (message == nullptr) {
    return;
  }
  const int count = LMS_GetTextNum(message);
  for (int i = 0; i < count; ++i) {
    char label[256];
    LMS_GetLabelByTextIndex(message, i, label);
    GetStringIndex(region, language, label);
    const rstl::u16string byIndex = rstl::u16string_l(GetStringByIndex(region, language, i));
    const rstl::u16string byName = rstl::u16string_l(GetStringByName(region, language, label));
    (void)(byIndex == byName);
  }
}

const CFactoryFnReturn FMessageTableFactory(const CObjectTag& tag,
                                            const rstl::auto_ptr< uchar >& data, int size,
                                            IObjectStore* store) {
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  CMessageTable* table =
      NEW CMessageTable(data, in.GetReadPosition(), form.GetSize(), tag.GetId());
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CMessageTable >(table));
}

const SFactoryDefinition FMessageTableFactoryDef = {&FMessageTableFactory, 0, 'MSBT'};
