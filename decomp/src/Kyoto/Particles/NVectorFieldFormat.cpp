#include "Kyoto/Particles/NVectorFieldFormat.hpp"

#include "Kyoto/NAssetTypesList.hpp"

namespace NVectorFieldFormat {

uint QueryVectorFieldReaderVersion() {
  return NAssetTypesList::query_asset_type_info_by_type('VECF')->mVersion;
}

uint QueryVectorFieldWriterVersion() {
  return NAssetTypesList::query_asset_type_info_by_type('VECF')->mWriterVersion;
}

CObjectTag build_tag(const CObjectId& id, const CObjectId& requester) {
  return CObjectTag('VECF', id, requester, nullptr);
}

} // namespace NVectorFieldFormat
