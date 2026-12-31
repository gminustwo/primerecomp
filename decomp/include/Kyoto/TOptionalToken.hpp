#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "rstl/optional_object.hpp"

// Tokens of objects that need not be there.
template < typename T >
class TOptionalToken {
public:
  // Loads it at once.
  static rstl::optional_object< TLockedToken< T > >
  GetObjLocked(IObjectStore& store, const CObjectId& id, const CObjectId& requester);
  static rstl::optional_object< TLockedToken< T > > GetObjLocked(IObjectStore& store, const CObjectTag& tag);
  // Loads it when there is time.
  static rstl::optional_object< TCachedToken< T > >
  GetCachedObjLocked(IObjectStore& store, const CObjectId& id, const CObjectId& requester);
};

template < typename T >
rstl::optional_object< TLockedToken< T > >
TOptionalToken< T >::GetObjLocked(IObjectStore& store, const CObjectId& id,
                                  const CObjectId& requester) {
  if (id == gkInvalidAssetId) {
    return rstl::optional_object< TLockedToken< T > >();
  }
  return TLockedToken< T >(store.GetObj(CObjectTag(T::ResType(), id, requester, nullptr)));
}

template < typename T >
rstl::optional_object< TLockedToken< T > > TOptionalToken< T >::GetObjLocked(IObjectStore& store,
                                                                             const CObjectTag& tag) {
  if (tag.GetId() == gkInvalidAssetId) {
    return rstl::optional_object< TLockedToken< T > >();
  }
  return TLockedToken< T >(store.GetObj(tag));
}

template < typename T >
rstl::optional_object< TCachedToken< T > >
TOptionalToken< T >::GetCachedObjLocked(IObjectStore& store, const CObjectId& id, const CObjectId& requester) {
  if (id == gkInvalidAssetId) {
    return rstl::optional_object< TCachedToken< T > >();
  }
  TCachedToken< T > token = store.GetObj(CObjectTag(T::ResType(), id, requester, nullptr));
  token.Lock();
  return rstl::optional_object< TCachedToken< T > >(token);
}
