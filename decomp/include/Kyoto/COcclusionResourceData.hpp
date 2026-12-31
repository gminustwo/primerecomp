#pragma once

#include "Kyoto/Occlusion/COcclusionData.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "types.h"

class CInputStream;

// What can be seen from where, computed in advance.
class COcclusionResourceData {
public:
  explicit COcclusionResourceData(CInputStream& in);
  ~COcclusionResourceData();

  static uint ResType();
  const NOcclusion::COcclusionData& GetOcclusionData() const;

private:
  NOcclusion::COcclusionData mData;
};
CHECK_SIZEOF(COcclusionResourceData, 0xb8);

const CFactoryFnReturn FOcclusionFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                         IObjectStore* store);
