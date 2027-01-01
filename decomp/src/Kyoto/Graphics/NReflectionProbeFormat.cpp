#include "Kyoto/Graphics/NReflectionProbeFormat.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/CFourCC.hpp"
#include "Kyoto/Graphics/CReflectionProbeData.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"

namespace NChunkFormat {
extern const CFourCC kForm_RFRM;
}

namespace NReflectionProbeFormat {

static const CFactoryFnReturn FReflectionProbeFactory(const CObjectTag&, const rstl::auto_ptr< uchar >& data,
                                                      int size, IObjectStore*) {
  const CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CMemoryInStream in(data.get(), size);
  if (CFourCC::PeekFourCC(in) != NChunkFormat::kForm_RFRM) {
    return CFactoryFnReturn();
  }
  const CFormDescriptor form(in);
  const CChunkDescriptor chunk(in);
  in.ReadUint32();
  const CObjectId texture(in);
  const float intensity = in.ReadReal32();
  NBakedLighting::CReflectionProbeData* const probe = NEW NBakedLighting::CReflectionProbeData(texture, intensity);
  return CFactoryFnReturn(
      rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< NBakedLighting::CReflectionProbeData >(probe)));
}

static inline SFactoryDefinition make_factory_def(SFactoryDefinition::TFactory factory, uint type) {
  SFactoryDefinition definition;
  definition.mFactory = factory;
  definition.x8_ = 0;
  definition.mType = type;
  return definition;
}

const SFactoryDefinition& reflection_probe_factory_def() {
  static const SFactoryDefinition definition = make_factory_def(&FReflectionProbeFactory, 'REFL');
  return definition;
}

} // namespace NReflectionProbeFormat
