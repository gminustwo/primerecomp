#include "MetroidPrime/NGraphicalTransition.hpp"

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/NCompileTimeCRC32.hpp"

namespace NGraphicalTransition {
const CDataEnumValue& get_fadetoblack_id() {
  static const CDataEnumValue id(NCOMPILE_TIME_CRC32::crc32guid("70e455fb-095c-464a-aff4-31a153651df0"));
  return id;
}

const CDataEnumValue& get_deathrespawn_id() {
  static const CDataEnumValue id(NCOMPILE_TIME_CRC32::crc32guid("803de6fa-d917-4496-bbc5-a8da2705b5b6"));
  return id;
}

const CDataEnumValue& get_deathfall_id() {
  static const CDataEnumValue id(NCOMPILE_TIME_CRC32::crc32guid("da49ea94-8790-43d7-948b-d1c398bab277"));
  return id;
}
} // namespace NGraphicalTransition
