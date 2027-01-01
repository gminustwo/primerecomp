#pragma once

#include "Kyoto/IResourceCollection.hpp"

// Lists of names, sorted so that they can be searched.
namespace NNameTagEntry {

struct SNameTagCompare {
  inline bool operator()(const IResourceCollection::CNameTagEntry& a,
                         const IResourceCollection::CNameTagEntry& b) const {
    return a.GetName() < b.GetName();
  }
  inline bool operator()(const IResourceCollection::CNameTagEntry& entry, const char* name) const {
    return entry.GetName().compare(name) < 0;
  }
  inline bool operator()(const char* name, const IResourceCollection::CNameTagEntry& entry) const {
    return entry.GetName().compare(name) > 0;
  }
};

void load_and_sort_nametags(rstl::vector< IResourceCollection::CNameTagEntry >& entries, CInputStream& in);
// Null when it isn't there.
const CObjectTag* get_res_id_by_name(const rstl::vector< IResourceCollection::CNameTagEntry >& entries,
                                     const char* name);
const char* get_res_name_by_id(const rstl::vector< IResourceCollection::CNameTagEntry >& entries,
                               const CObjectId& id);

} // namespace NNameTagEntry
