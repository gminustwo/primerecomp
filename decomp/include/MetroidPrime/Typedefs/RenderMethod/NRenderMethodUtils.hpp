#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "rstl/shared_ptr.hpp"

// Shared by the render methods, always inlined. The names are guesses.
namespace NRenderMethodUtils {
static inline CTransform4f get_scaled_transform(const CEntityGOC& entity) {
  const CTransform4f& xf = entity.Placement().mTransform;
  const CVector3f& scale = entity.Placement().mScale;
  return CTransform4f(scale.GetX() * xf.Get(0, 0), scale.GetY() * xf.Get(0, 1), scale.GetZ() * xf.Get(0, 2),
                      xf.Get(0, 3), scale.GetX() * xf.Get(1, 0), scale.GetY() * xf.Get(1, 1),
                      scale.GetZ() * xf.Get(1, 2), xf.Get(1, 3), scale.GetX() * xf.Get(2, 0),
                      scale.GetY() * xf.Get(2, 1), scale.GetZ() * xf.Get(2, 2), xf.Get(2, 3));
}

// Changes a value of the node's model, if there still is one: whether it did.
template < typename Node, typename T >
static inline bool set_data_source_value(Node* node, const rstl::weak_ptr< T >& command,
                                         const typename Node::TDataSourceDirtyFlags& flags, float value) {
  if (node == nullptr) {
    return false;
  }
  const rstl::strong_ptr< T > locked = command.lock();
  if (locked.get() == nullptr) {
    return false;
  }
  locked->mValue = value;
  node->SignalDataSourceUpdate(flags);
  return true;
}

template < typename T >
static inline float get_data_source_value(const rstl::weak_ptr< T >& command, float absent) {
  const rstl::strong_ptr< T > locked = command.lock();
  return locked.get() != nullptr ? locked->mValue : absent;
}
} // namespace NRenderMethodUtils
