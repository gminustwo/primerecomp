#pragma once

#include "Kyoto/Graphics/CDrawState.hpp"

// What CGraphicsDeviceContext::BindState takes.
class CGraphicsState : public CDrawState {
public:
  CGraphicsState();
  CGraphicsState(const CDrawState& state);
  CGraphicsState(CInputStream& in);

  static CGraphicsState BuildAllSetDefault();

  void PutTo(COutputStream& out) const;
  void Merge(const CGraphicsState& other);
};
CHECK_SIZEOF(CGraphicsState, 0x114);
