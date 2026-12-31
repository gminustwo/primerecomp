#pragma once

#include "Kyoto/Text/CMessageTableManager.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// A string table by its id in the GameCube game. Its strings are in the message tables now, named after that id and
// their index.
class CStringTableMPT {
public:
  explicit CStringTableMPT(uint legacyId);
  ~CStringTableMPT();

  void SetLegacyStringTableId(uint legacyId);
  const rstl::u16string& GetString(int index) const;
  const rstl::u16string& GetErrorString() const;

  static const rstl::u16string& GetString(const char* id);
  static bool GetString(const char* id,
                        const rstl::reserved_vector< CMessageTableManager::STextParam, 5 >& params,
                        rstl::u16string& out);
  static rstl::string BuildStringIdFromLegacyId(uint legacyId);

  inline int GetNumStrings() const { return mStrings.size(); }
  inline uint GetLegacyId() const { return mLegacyId; }

private:
  void BuildTextCache(uint legacyId);

  rstl::vector< rstl::u16string > mStrings;
  uint mLegacyId;
};
CHECK_SIZEOF(CStringTableMPT, 0x18);
