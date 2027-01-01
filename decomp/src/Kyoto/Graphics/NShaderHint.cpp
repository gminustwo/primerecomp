#include "Kyoto/Graphics/NShaderHint.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/CFourCC.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Materials/CShaderIdentifier.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"

namespace NChunkFormat {
extern const CFourCC kForm_RFRM;
}

namespace NShaderHint {

typedef rstl::tracked_allocator< IAllocator::ECategory(35), IAllocator::EHint(1), 8 > THintAllocator;

// Where a material's shaders begin in the list of all; they end where the next material's begin.
struct SMaterialShaders {
  inline SMaterialShaders(CInputStream& in) : mMaterial(in), mFirst(in.ReadUint32()) {}

  CGuid mMaterial;
  uint mFirst;
};
CHECK_SIZEOF(SMaterialShaders, 0x14);

struct SCompareMaterial {
  inline bool operator()(const SMaterialShaders& a, const CGuid& b) const { return a.mMaterial < b; }
  inline bool operator()(const CGuid& a, const SMaterialShaders& b) const { return a < b.mMaterial; }
};

class CShaderHint;
static CShaderHint* spShaderHint;

// Both lists are sorted. The names are guesses.
class CShaderHint {
public:
  typedef rstl::vector< SMaterialShaders, THintAllocator > TMaterials;
  typedef rstl::vector< CShaderIdentifier, THintAllocator > TIdentifiers;

  inline CShaderHint(TMaterials&& materials, TIdentifiers&& identifiers)
  : mMaterials(rstl::move(materials)), mIdentifiers(rstl::move(identifiers)) {
    spShaderHint = this;
  }
  inline ~CShaderHint() { spShaderHint = nullptr; }

  inline bool Contains(const CGuid& material, const CShaderIdentifier& identifier) const {
    const TMaterials::const_iterator found =
        rstl::binary_find(mMaterials.begin(), mMaterials.end(), material, SCompareMaterial());
    if (found == mMaterials.end()) {
      return false;
    }
    const TMaterials::const_iterator next = found + 1;
    const uint last = next == mMaterials.end() ? uint(mIdentifiers.size()) : next->mFirst;
    const TIdentifiers::const_iterator end = mIdentifiers.begin() + last;
    return rstl::binary_find(mIdentifiers.begin() + found->mFirst, end, identifier,
                             rstl::less< CShaderIdentifier >()) != end;
  }

private:
  TMaterials mMaterials;
  TIdentifiers mIdentifiers;
};
CHECK_SIZEOF(CShaderHint, 0x20);

const CFactoryFnReturn shader_hint_factory(const CObjectTag&, const rstl::auto_ptr< uchar >& data, int size,
                                           IObjectStore*) {
  const CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CMemoryInStream in(data.get(), size);
  if (CFourCC::PeekFourCC(in) != NChunkFormat::kForm_RFRM) {
    return CFactoryFnReturn();
  }
  const CFormDescriptor form(in);
  const uint materialCount = in.ReadUint32();
  const uint identifierCount = in.ReadUint32();
  in.ReadUint32();
  in.ReadUint32();

  CShaderHint::TMaterials materials;
  materials.reserve(materialCount);
  for (uint i = 0; i < materialCount; ++i) {
    materials.emplace_back(in);
  }
  CShaderHint::TIdentifiers identifiers;
  identifiers.reserve(identifierCount);
  for (uint i = 0; i < identifierCount; ++i) {
    identifiers.emplace_back(in);
  }
  CShaderHint* const shaderHint =
      new ("NA", nullptr, IAllocator::EHint(3)) CShaderHint(rstl::move(materials), rstl::move(identifiers));
  return CFactoryFnReturn(rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CShaderHint >(shaderHint)));
}

bool should_decompress_on_load(const CGuid& material, const CShaderIdentifier& identifier) {
  return spShaderHint != nullptr && spShaderHint->Contains(material, identifier);
}

CFourCC get_shader_hint_4CC() { return CFourCC('S', 'H', 'N', 'T'); }

static inline SFactoryDefinition make_factory_def(SFactoryDefinition::TFactory factory, uint type) {
  SFactoryDefinition definition;
  definition.mFactory = factory;
  definition.x8_ = 0;
  definition.mType = type;
  return definition;
}

const SFactoryDefinition& shader_hint_factory_def() {
  static const SFactoryDefinition definition = make_factory_def(&shader_hint_factory, 'SHNT');
  return definition;
}

} // namespace NShaderHint
