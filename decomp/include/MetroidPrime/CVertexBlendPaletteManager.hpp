#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CVertexBlendContextSceneNodeProxy.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CStateManager;
class IAllocator;
class IObjectStore;

// The three textures that the paint on the vertices of an area's models is made of. The names of the fields are guesses.
class CVertexBlendPaletteManager {
public:
  explicit CVertexBlendPaletteManager(CStateManager& mgr);
  ~CVertexBlendPaletteManager();

  void InitializeForArea(IObjectStore* store, IAllocator* allocator, const CObjectId& area, const CObjectId& a,
                         const CObjectId& b, const CObjectId& c);
  bool HasValidPaletteObjects() const;
  bool WaitForLoad(CStateManager& mgr); // whether there is more to wait for
  bool HasValidPaletteTokens() const;
  void AddPalette(CStateManager& mgr, const CObjectId& area);
  void RemovePalette(const CObjectId& area);

private:
  rstl::reserved_vector< CObjectId, 3 > mPaletteIds;
  rstl::reserved_vector< rstl::optional_object< CToken >, 3 > mTokens;
  rstl::single_ptr< CVertexBlendContextSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mContext;
  CObjectId mAreaId;
  int mObjectStoreId;
  bool mActive;
};
CHECK_SIZEOF(CVertexBlendPaletteManager, 0x98);
