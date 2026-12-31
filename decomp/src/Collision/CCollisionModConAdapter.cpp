#include "Collision/CCollisionModConAdapter.hpp"

CCollisionModConAdapter::CCollisionModConAdapter(CInputStream& in, uint size)
: mTree(rstl::make_ncrc_ptr< CAABoxCollisionTree >(in, size)) {}

NModConFormat::IModConCollisionTreeData* CCollisionModConAdapter::BuildCollisionTreeData(CInputStream& in, uint size) {
  return NEW CCollisionModConAdapter(in, size);
}

rstl::ncrc_ptr< CAABoxCollisionTree >
CCollisionModConAdapter::GetTreeFromData(const NModConFormat::IModConCollisionTreeData& data) {
  return static_cast< const CCollisionModConAdapter& >(data).mTree;
}

CCollisionModConAdapter::~CCollisionModConAdapter() {}
