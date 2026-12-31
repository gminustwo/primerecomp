#include "Kyoto/NNameTagEntry.hpp"

#include "rstl/algorithm.hpp"

namespace NNameTagEntry {

void load_and_sort_nametags(rstl::vector< IResourceCollection::CNameTagEntry >& entries, CInputStream& in) {
  entries = rstl::vector< IResourceCollection::CNameTagEntry >(in);
  rstl::sort(entries.begin(), entries.end(), SNameTagCompare());
}

const CObjectTag* get_res_id_by_name(const rstl::vector< IResourceCollection::CNameTagEntry >& entries,
                                     const char* name) {
  const rstl::vector< IResourceCollection::CNameTagEntry >::const_iterator it =
      rstl::binary_find(entries.begin(), entries.end(), name, SNameTagCompare());
  return it != entries.end() ? &(*it).GetTag() : nullptr;
}

const char* get_res_name_by_id(const rstl::vector< IResourceCollection::CNameTagEntry >& entries,
                               const CObjectId& id) {
  for (rstl::vector< IResourceCollection::CNameTagEntry >::const_iterator it = entries.begin(); it != entries.end();
       ++it) {
    if ((*it).GetTag().GetId() == id) {
      return (*it).GetName().data();
    }
  }
  return nullptr;
}

} // namespace NNameTagEntry
