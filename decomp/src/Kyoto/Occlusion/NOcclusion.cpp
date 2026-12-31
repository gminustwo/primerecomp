#include "Kyoto/Occlusion/NOcclusion.hpp"

namespace NOcclusion {

static const SNodeDesc skNodeDescs[kNT_Count] = {
    {kNT_Unknown0, 0, 0, SNodeDesc::kC_PerItem, 1, kSQU_Scene},
    {kNT_Unknown1, 1, 1, SNodeDesc::kC_PerItem, 1, kSQU_Scene},
    {kNT_Unknown2, 2, 2, SNodeDesc::kC_PerItem, 1, kSQU_Scene},
    {kNT_Volume, 3, 3, SNodeDesc::kC_PerItem, 1, kSQU_Scene},
    {kNT_Marker, 4, 4, SNodeDesc::kC_PerItem, 1, kSQU_Scene},
    {kNT_Effect, 5, 5, SNodeDesc::kC_PerItem, 1, kSQU_Game},
    {kNT_Model, 6, 6, SNodeDesc::kC_PerItem, kPB_Count, kSQU_Game},
    {kNT_Shared, 7, 0xfe, SNodeDesc::kC_Shared, -1, kSQU_Scene},
};

SSceneObjectMesh::SSceneObjectMesh() : x20_(0) {}

SSceneModelObject::SSceneModelObject() : x0_(-1), x8_(), x30_(false), x38_(2) {}

SOcclusionIds::SOcclusionIds() : mAreaId(0xff), mNodeId(0xff), mItemId(0xffff), mValid(false) {}

SOcclusionIds::SOcclusionIds(uint id)
: mAreaId(uchar(id >> 24)), mNodeId(uchar(id >> 16)), mItemId(ushort(id)), mValid(mAreaId != 0xff && mNodeId != 0xff && mItemId != 0xffff) {}

SOcclusionIds::SOcclusionIds(uchar area, uchar node, ushort item)
: mAreaId(area), mNodeId(node), mItemId(item), mValid(area != 0xff && node != 0xff && item != 0xffff) {}

void SOcclusionIds::Set(uchar area, uchar node, ushort item) {
  mAreaId = area;
  mNodeId = node;
  mItemId = item;
  mValid = area != 0xff && node != 0xff && item != 0xffff;
}

bool SOcclusionIds::AreValid() const { return mValid; }

bool SOcclusionIds::IsOccludeOnly() const { return is_occlude_only(mAreaId); }

uint SOcclusionIds::SourceAreaId() const { return mAreaId & 0x7f; }

uint SOcclusionIds::AreaIdAsIndex() const { return mAreaId; }

uint SOcclusionIds::NodeIdAsIndex() const { return mNodeId; }

uint SOcclusionIds::ItemIdAsCount() const { return mItemId; }

uchar area_id(uint id) { return uchar(id >> 24); }

uchar node_id(uint id) { return uchar(id >> 16); }

ushort item_id(uint id) { return ushort(id); }

bool is_valid(uint id) { return area_valid(id) && node_valid(id) && item_valid(id); }

bool area_valid(uchar area) { return area != 0xff; }

bool node_valid(uchar node) { return node != 0xff; }

bool item_valid(ushort item) { return item != 0xffff; }

// The highest bit of a room's number: something that hides others but is never asked for.
bool is_occlude_only(uchar area) { return (area & 0x80) != 0; }

uint make_query_id(uchar node, ushort item) { return uint(node) << 16 | item; }

uint set_area_id(uint id, uchar area) { return (id & 0xffffff) | uint(area) << 24; }

uint make_volume_id(uchar area, ushort item) { return uint(area) << 24 | kNT_Volume << 16 | item; }

uint make_marker_id(uchar area, ushort item) { return uint(area) << 24 | kNT_Marker << 16 | item; }

bool area_valid(uint id) { return area_valid(area_id(id)); }

bool node_valid(uint id) { return node_valid(node_id(id)); }

bool item_valid(uint id) { return item_valid(item_id(id)); }

bool is_game_node(uint id) {
  const uchar node = node_id(id);
  return node == kNT_Effect || node == kNT_Model;
}

bool is_invalid_usage(ESceneQueryUsage usage) { return usage == kSQU_Invalid; }

bool shared_node(uchar node) { return node >= kNT_Shared; }

ENodeType shared_node_type(uchar node) { return shared_node(node) ? node_type(node) : kNT_Invalid; }

const SNodeDesc& get_node_desc(uchar node) { return skNodeDescs[node_type(node)]; }

ENodeType node_type(uchar node) {
  if (!node_valid(node)) {
    return kNT_Invalid;
  }
  return node < kNT_Shared ? ENodeType(node) : kNT_Shared;
}

bool node_managed_by(uchar node, EQueryDataUsage data, ESceneQueryUsage usage) {
  return is_shared_scene(data) || get_node_desc(node).mUsage == usage;
}

bool is_shared_scene(EQueryDataUsage data) { return data != kQDU_Separate; }

int shared_node_index(ENodeType type, uchar node) { return type == kNT_Shared ? node - kNT_Shared : 0; }

uint make_key(uchar area, uchar node) { return uint(area) << 24 | uint(node) << 16; }

uint get_key(uint id) { return id & 0xffff0000; }

uint cascade_mask(uint id) { return id >> 24; }

uint make_mask_id(int id, int mask) { return (uint(id) & 0xffffff) | uint(mask) << 24; }

} // namespace NOcclusion
