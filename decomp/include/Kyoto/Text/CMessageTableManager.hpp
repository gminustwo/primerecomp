#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Threads/CMutex.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CMessageTable;

// The game's texts by the checksums of their names, from all tables that are loaded.
class CMessageTableManager {
public:
  enum EAllowDebugString { kADS_No, kADS_Yes }; // the names are guesses

  // The names of these and their fields are guesses.
  struct SInteger {
    int mValue;
    int mMinDigits;
  };
  struct SReal {
    float mValue;
    int mMinDecimals;
    int mMaxDecimals;
    int mMinLength;
  };
  // Something to put into a text in place of "{0}" to "{4}": one of the three.
  struct STextParam {
    rstl::optional_object< SInteger > mNumber;
    rstl::optional_object< SReal > mReal;
    rstl::optional_object< rstl::u16string > mText;
  };

  struct SStringEntry {
    inline SStringEntry(const rstl::u16string& text, const CObjectId& table)
    : mText(text), mTable(table) {}

    rstl::u16string mText;
    CObjectId mTable;
  };

  CMessageTableManager();
  ~CMessageTableManager();

  static CMessageTableManager* Instance();
  // Counted: the last Shutdown deletes the manager.
  static void Initialize();
  static bool IsInitialized();
  static void Shutdown();

  void AddMessageTable(const CMessageTable& table);
  void RemoveMessageTable(const CObjectId& id);

  bool StringExists(const char* id) const;
  // An empty one when there is none.
  const rstl::u16string& GetString(const char* id) const;
  bool GetString(const char* id, const rstl::reserved_vector< STextParam, 5 >& params,
                 EAllowDebugString allowDebug, rstl::u16string& out) const;
  char16_t GetDecimalSeparator() const;

private:
  bool GetStringInternal(const char* id, EAllowDebugString allowDebug, rstl::u16string& out) const;

  rstl::key_value_vector< uint, SStringEntry > mStrings;
  rstl::vector< CObjectId > mTables;
  mutable CMutex mMutex;
};
CHECK_SIZEOF(CMessageTableManager, 0x58);
CHECK_SIZEOF(CMessageTableManager::SStringEntry, 0x28);
CHECK_SIZEOF(CMessageTableManager::STextParam, 0x3c);
