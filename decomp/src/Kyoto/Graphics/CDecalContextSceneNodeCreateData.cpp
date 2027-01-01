#include "Kyoto/Graphics/CDecalContextSceneNodeCreateData.hpp"

CDecalContextSceneNodeCreateData::CDecalContextSceneNodeCreateData(const char* name, bool retriesGeometry)
: CContextSceneNodeCreateData(name), mRetriesGeometry(retriesGeometry) {}
