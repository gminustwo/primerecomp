#include "MetroidPrime/NPostFX.hpp"

#include "Kyoto/Graphics/CBloomContextSceneNode.hpp"
#include "Kyoto/Graphics/CChromaticAberrationContextSceneNode.hpp"
#include "Kyoto/Graphics/CColorGradeContextSceneNode.hpp"
#include "Kyoto/Graphics/CColorGradeData.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CTonemapContextSceneNode.hpp"
#include "MetroidPrime/CHeatDistortionContextSceneNode.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserved_vector.hpp"

namespace {
// The first node of a list that counts.
template < typename T, typename Pred >
inline const T* find_node(const CScene& scene, ushort list, const Pred& pred) {
  const auto* const nodes = scene.GetContextNodes(list);
  if (nodes == nullptr) {
    return nullptr;
  }
  const T* found = nullptr;
  for (const CContextSceneNode* node = nodes->first(); node != nullptr; node = nodes->next(*node)) {
    if (found == nullptr && pred(*node)) {
      found = static_cast< const T* >(node);
    }
  }
  return found;
}

template < typename T >
inline const T* find_active_node(const CScene& scene, ushort list) {
  return find_node< T >(scene, list, [](const CContextSceneNode& node) { return node.IsActive(); });
}

struct SMoreInfluence {
  inline bool operator()(const CColorGradeContextSceneNode* a, const CColorGradeContextSceneNode* b) const {
    return a->GetInfluenceWeight() > b->GetInfluenceWeight();
  }
};
} // namespace

namespace NPostFX {
const SBloomData* get_bloom_data(const CScene& scene, ushort list) {
  const CBloomContextSceneNode* const node = find_active_node< CBloomContextSceneNode >(scene, list);
  return node != nullptr ? &node->GetBloomData() : nullptr;
}

const SHeatDistortionData* get_heat_distortion_data(const CScene& scene, ushort list,
                                                    rstl::optional_object< uchar, true > group) {
  const CHeatDistortionContextSceneNode* const node = find_node< CHeatDistortionContextSceneNode >(
      scene, list, [&group](const CContextSceneNode& node) { return !group.valid() || node.GetGroup() == *group; });
  if (node == nullptr || !(node->GetHeatDistortionData().mScale.GetY() > 0.0f)) {
    return nullptr;
  }
  return &node->GetHeatDistortionData();
}

CTonemapContextSceneNode* tonemap_node(CScene& scene, ushort list) {
  return const_cast< CTonemapContextSceneNode* >(find_active_node< CTonemapContextSceneNode >(scene, list));
}

const CTonemapContextSceneNode* get_tonemap_node(const CScene& scene, ushort list) {
  return find_active_node< CTonemapContextSceneNode >(scene, list);
}

const STonemapParams* get_tonemap_data(const CTonemapContextSceneNode* node) {
  return node != nullptr ? &node->GetTonemapParams() : nullptr;
}

const STonemapParams* get_tonemap_data(const CScene& scene, ushort list) {
  return get_tonemap_data(get_tonemap_node(scene, list));
}

// The nodes with the most influence; those with the same texture count together.
CColorGradeData get_color_grade_data(const CScene& scene, ushort list) {
  rstl::reserved_vector< const CColorGradeContextSceneNode*, 4 > nodes;
  if (const auto* const contextNodes = scene.GetContextNodes(list)) {
    for (const CContextSceneNode* it = contextNodes->first(); it != nullptr; it = contextNodes->next(*it)) {
      const CColorGradeContextSceneNode* const node = static_cast< const CColorGradeContextSceneNode* >(it);
      if (node->IsActive() && node->GetInfluenceWeight() > 0.0f && node->GetTextureLutToken().HasLoaded() &&
          nodes.size() != nodes.capacity()) {
        nodes.push_back(node);
      }
    }
  }
  if (nodes.empty()) {
    return CColorGradeData();
  }
  rstl::sort(nodes.begin(), nodes.end(), SMoreInfluence());
  rstl::reserved_vector< SColorGradeLutEntry, 4 > luts;
  for (const CColorGradeContextSceneNode* node : nodes) {
    const CObjectTag& tag = node->GetTextureLutToken().GetObjectTag();
    SColorGradeLutEntry* same = nullptr;
    for (SColorGradeLutEntry& entry : luts) {
      if (tag.GetId() == entry.mLut->GetObjectTag().GetId()) {
        same = &entry;
        break;
      }
    }
    if (same != nullptr) {
      same->mWeight += node->GetInfluenceWeight();
    } else {
      const CToken& lut = node->GetTextureLutToken();
      luts.emplace_back(&lut, node->GetInfluenceWeight());
    }
  }
  return CColorGradeData(luts);
}

const SChromaticAberrationParams* get_chromatic_aberration_data(const CScene& scene, ushort list) {
  const CContextSceneNode* const node = scene.GetFirstActiveContextNodeByListId(list);
  return node != nullptr ? &static_cast< const CChromaticAberrationContextSceneNode* >(node)->GetParams() : nullptr;
}
} // namespace NPostFX
