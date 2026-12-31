#pragma once

#include "Kyoto/Basics/COsContext.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/string.hpp"
#include "types.h"

struct LMS_Message;

// The texts of one file: a message binary of Nintendo's library for each region and language.
class CMessageTable {
public:
  CMessageTable();
  // The data starts with a header; size is what comes after it.
  CMessageTable(const rstl::auto_ptr< uchar >& data, ulong headerSize, ulong size, CObjectId id);
  ~CMessageTable();

  static uint CurrentVersion();
  static const char* GetRegionCode(COsContext::ERegion region);
  static const char* GetLanguageCode(COsContext::ELanguage language);
  static COsContext::ELanguage GetLanguageFromName(const rstl::string& name);
  static bool LanguageUsesWordSeparation(COsContext::ELanguage language);

  // Places in the table of messages: the region's default where there is none for the language.
  int GetVerifiedLanguageIndex(COsContext::ERegion region, COsContext::ELanguage language) const;
  int DefaultRegionLanguage(COsContext::ERegion region) const;

  // Null when the file has nothing for the language.
  const char16_t* GetStringByIndex(COsContext::ERegion region, COsContext::ELanguage language,
                                   int index) const;
  const char16_t* GetStringByName(COsContext::ERegion region, COsContext::ELanguage language,
                                  const char* name) const;
  int GetStringIndex(COsContext::ERegion region, COsContext::ELanguage language,
                     const char* name) const;
  bool HasStringName(COsContext::ERegion region, COsContext::ELanguage language,
                     const char* name) const;
  int GetNumStrings(COsContext::ERegion region, COsContext::ELanguage language) const;
  rstl::string GetStringNameByIndex(COsContext::ERegion region, COsContext::ELanguage language,
                                    int index) const;
  int GetStringLengthByIndex(COsContext::ERegion region, COsContext::ELanguage language,
                             int index) const;
  void UnitTest(COsContext::ERegion region, COsContext::ELanguage language) const;

  inline const CObjectId& GetId() const { return mId; }

private:
  static const uint skNumRegions = 7;
  static const uint skNumLanguages = 13;

  static inline int LanguageIndex(COsContext::ERegion region, COsContext::ELanguage language) {
    return region * skNumLanguages + language;
  }
  inline LMS_Message* GetMessage(COsContext::ERegion region, COsContext::ELanguage language) const {
    return mMessages[GetVerifiedLanguageIndex(region, language)];
  }

  CObjectId mId;
  LMS_Message* mMessages[skNumRegions * skNumLanguages];
  rstl::auto_ptr< uchar > mData;
};
CHECK_SIZEOF(CMessageTable, 0x2f8);

const CFactoryFnReturn FMessageTableFactory(const CObjectTag& tag,
                                            const rstl::auto_ptr< uchar >& data, int size,
                                            IObjectStore* store);

extern const SFactoryDefinition FMessageTableFactoryDef;
