#pragma once

#include "rstl/enum_bit_field.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// What can be seen from where, worked out when the game was built. Everything in a room that can be hidden has an id:
// the room, the kind of thing it is (its node) and its number. The game has functions for the questions themselves,
// but nothing behind them: they all answer that everything can be seen.
namespace NOcclusion {

typedef rstl::tracked_allocator< IAllocator::ECategory(34), IAllocator::EHint(0), 8 > TAllocator; // the name is a guess
typedef rstl::tracked_aligned_allocator< IAllocator::ECategory(34), IAllocator::EHint(0), 32 > TDataAllocator; // too

typedef rstl::vector< uchar, TDataAllocator > TDataStream; // the names of these are guesses as well
typedef rstl::vector< uint, TAllocator > TIdVector;

// What a room can have: the names are guesses.
enum ENodeType {
  kNT_Invalid = -1,
  kNT_Unknown0,
  kNT_Unknown1,
  kNT_Unknown2,
  kNT_Volume,
  kNT_Marker,
  kNT_Effect,
  kNT_Model,
  kNT_Shared, // all nodes from 7 on
  kNT_Count,
};

// Which of the two sets of questions: the names are guesses.
enum ESceneQueryUsage { kSQU_Invalid = -1, kSQU_Scene, kSQU_Game, kSQU_Count };
// How they get their data: the names are guesses.
enum EQueryDataUsage { kQDU_Invalid = -1, kQDU_Shared0, kQDU_Shared1, kQDU_Separate };
enum EVisibilityQueryType { kVQT_Invalid = -1 };

enum EPrevisBounds { kPB_Visible, kPB_NearVisible, kPB_StillNearVisible, kPB_Count }; // guesses
typedef rstl::enum_bit_field< EPrevisBounds, uint, kPB_Count > TPrevisBoundsMask;     // the name too

// What there is to know about a kind of node. The names are guesses.
struct SNodeDesc {
  enum ECount { kC_PerItem, kC_Shared };

  ENodeType mType;
  uchar mFirst;
  uchar mLast;
  ECount mCount;
  int mResults; // for each thing
  ESceneQueryUsage mUsage;
};
CHECK_SIZEOF(SNodeDesc, 0x14);

struct SOcclusionIds {
  SOcclusionIds();
  explicit SOcclusionIds(uint id);
  SOcclusionIds(uchar area, uchar node, ushort item);

  void Set(uchar area, uchar node, ushort item);
  bool AreValid() const;
  bool IsOccludeOnly() const;
  uint SourceAreaId() const;
  uint AreaIdAsIndex() const;
  uint NodeIdAsIndex() const;
  uint ItemIdAsCount() const;

  uchar mAreaId;
  uchar mNodeId;
  ushort mItemId;
  bool mValid;
};
CHECK_SIZEOF(SOcclusionIds, 6);

// Only made and thrown away in the game's code.
struct SSceneObjectMesh {
  SSceneObjectMesh();

  rstl::vector< uint, TAllocator > x0_; // a guess
  rstl::vector< uint, TAllocator > x10_;
  ulong x20_;
};
CHECK_SIZEOF(SSceneObjectMesh, 0x28);

struct SSceneModelObject {
  SSceneModelObject();

  int x0_;
  ulong x8_[5];
  bool x30_;
  rstl::reserved_vector< SSceneObjectMesh, 2 > x38_;
};
CHECK_SIZEOF(SSceneModelObject, 0x90);

uchar area_id(uint id);
uchar node_id(uint id);
ushort item_id(uint id);
bool is_valid(uint id);
bool area_valid(uchar area);
bool node_valid(uchar node);
bool item_valid(ushort item);
bool is_occlude_only(uchar area);
uint make_query_id(uchar node, ushort item);
uint set_area_id(uint id, uchar area);
uint make_volume_id(uchar area, ushort item);
uint make_marker_id(uchar area, ushort item);
bool area_valid(uint id);
bool node_valid(uint id);
bool item_valid(uint id);
bool is_game_node(uint id);
bool is_invalid_usage(ESceneQueryUsage usage);
bool shared_node(uchar node);
ENodeType shared_node_type(uchar node);
const SNodeDesc& get_node_desc(uchar node);
ENodeType node_type(uchar node);
bool node_managed_by(uchar node, EQueryDataUsage data, ESceneQueryUsage usage);
bool is_shared_scene(EQueryDataUsage data);
int shared_node_index(ENodeType type, uchar node);
uint make_key(uchar area, uchar node);
uint get_key(uint id);
uint cascade_mask(uint id);
uint make_mask_id(int id, int mask);

} // namespace NOcclusion
