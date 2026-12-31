#include "MetroidPrime/CObjectListMP1.hpp"

bool CAreaObjectListMP1::IsQualified(const CEntityMP1& entity) { return mArea.mId == entity.GetAreaId(); }
