#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Graphics/CGraphicsOcclusionQueryToken.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CSceneRenderContext;
class CVector2f;

// Asks the graphics card whether something can be seen..
namespace NHardwareOcclusion {
// Counts only what nothing hides; the box is a flat rectangle that faces the camera. The names are guesses.
enum EQueryFlag { kQF_DepthTest, kQF_FacesCamera, kQF_Count = 8 };
typedef rstl::enum_bit_field< EQueryFlag, uchar, kQF_Count > TQueryFlags; // the name is a guess

// Tells the answers apart.
struct TContextId {
  ulong mId; // the name is a guess
};
inline bool operator<(TContextId a, TContextId b) { return a.mId < b.mId; }

struct SQueryInfo {
  SQueryInfo(const CAABox& bounds, TContextId id, TQueryFlags flags);
  SQueryInfo(const CVector3f& center, const CVector2f& size, TContextId id, TQueryFlags flags);

  // The names are guesses.
  CAABox mBounds;
  TContextId mId;
  TQueryFlags mFlags;
};
CHECK_SIZEOF(SQueryInfo, 0x28);

// A question that isn't answered yet. The names of the fields are guesses.
struct SQueryPending {
  SQueryPending(rstl::ncrc_ptr< CGraphicsOcclusionQueryToken >&& query, TContextId id);

  rstl::ncrc_ptr< CGraphicsOcclusionQueryToken > mQuery;
  TContextId mId;
};
CHECK_SIZEOF(SQueryPending, 0x18);

// The questions on their way and the last answers. The names of the fields are guesses.
class CQueryStore {
public:
  rstl::optional_object< ulong, true > GetLatestResult(TContextId id) const; // how many samples
  void AllocateQueries(rstl::memory_array< rstl::ncrc_ptr< CGraphicsOcclusionQueryToken > >& queries);
  void AddPendingQueries(const rstl::memory_array< const SQueryPending >& queries);
  void Update(CGraphicsDeviceContext& context);

private:
  rstl::vector< rstl::ncrc_ptr< CGraphicsOcclusionQueryToken > > mFree;
  rstl::vector< SQueryPending > mPending;
  rstl::key_value_vector< TContextId, ulong > mResults; // how many samples
};
CHECK_SIZEOF(CQueryStore, 0x48);

void update_and_bind_to_ctx(CGraphicsDeviceContext& context, CQueryStore& store, CSceneRenderContext& renderContext);
void render_queries(CGraphicsDeviceContext& context, CQueryStore& store,
                    rstl::memory_array< const SQueryInfo > queries);
} // namespace NHardwareOcclusion
