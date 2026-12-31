#include "Kyoto/Graphics/NModelCustomData.hpp"

#include "Kyoto/Graphics/CRenderModel.hpp"

namespace NModelCustomData {
SLoader sLoader;

void set_loader(const SLoader& loader) { sLoader = loader; }

rstl::single_ptr< IModelCustomData > load_custom_data(CInputStream& in) {
  if (sLoader.mLoad != nullptr) {
    return sLoader.mLoad(in, sLoader.mContext);
  }
  return rstl::single_ptr< IModelCustomData >();
}
} // namespace NModelCustomData

IModelCustomData::~IModelCustomData() {}
