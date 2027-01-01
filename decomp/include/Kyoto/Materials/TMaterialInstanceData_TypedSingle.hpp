#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "rstl/construct.hpp"
#include "types.h"

// Has a single piece of data.
template < typename T >
class TMaterialInstanceData_TypedSingle : public CMaterialInstanceData_MaterialDataInterface {
public:
  inline TMaterialInstanceData_TypedSingle(const CGuid& type, TMaterialFlags flags, T&& data)
  : CMaterialInstanceData_MaterialDataInterface(type, flags), mData(rstl::move(data)) {
    TMaterialDataMask mask;
    mask.Set(mData.GetId());
    mDataMask.Add(mask);
  }
  // Builds the data in its place.
  template < typename... TArgs >
  inline TMaterialInstanceData_TypedSingle(const CGuid& type, TMaterialFlags flags, EMaterialDataId id,
                                           const TArgs&... args)
  : CMaterialInstanceData_MaterialDataInterface(type, flags), mData(id, args...) {
    TMaterialDataMask mask;
    mask.Set(mData.GetId());
    mDataMask.Add(mask);
  }
  // The same for data that knows its number itself. The name is a guess.
  struct SInPlace {};
  template < typename... TArgs >
  inline TMaterialInstanceData_TypedSingle(SInPlace, const CGuid& type, TMaterialFlags flags, const TArgs&... args)
  : CMaterialInstanceData_MaterialDataInterface(type, flags), mData(args...) {
    TMaterialDataMask mask;
    mask.Set(T::GetDataId());
    mDataMask.Add(mask);
  }
  ~TMaterialInstanceData_TypedSingle() override {}
  bool IsReady() const override { return mData.IsReady(); }
  const CMaterialData* GetMaterialData(EMaterialDataId id, EMaterialDataType type) const override {
    return IdOf(mData, 0) == id && mData.GetType() == type ? &mData : nullptr;
  }

  // The names are guesses.
  inline T& Data() { return mData; }
  inline const T& GetData() const { return mData; }

private:
  // Some data always has the same number.
  template < typename U >
  static inline auto IdOf(const U&, int) -> decltype(U::GetDataId()) {
    return U::GetDataId();
  }
  template < typename U >
  static inline EMaterialDataId IdOf(const U& data, long) {
    return data.GetId();
  }

  T mData;
};
