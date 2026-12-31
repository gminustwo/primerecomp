#pragma once

#include "Collision/CAABoxCollisionTree.hpp"
#include "Kyoto/Graphics/NModConFormat.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// Lets a ModCon's file have a collision tree without knowing its class.
class CCollisionModConAdapter final : public NModConFormat::IModConCollisionTreeData {
public:
  CCollisionModConAdapter(CInputStream& in, uint size);
  ~CCollisionModConAdapter() override;

  static NModConFormat::IModConCollisionTreeData* BuildCollisionTreeData(CInputStream& in, uint size);
  static rstl::ncrc_ptr< CAABoxCollisionTree > GetTreeFromData(const NModConFormat::IModConCollisionTreeData& data);

private:
  rstl::ncrc_ptr< CAABoxCollisionTree > mTree;
};
CHECK_SIZEOF(CCollisionModConAdapter, 0x18);
