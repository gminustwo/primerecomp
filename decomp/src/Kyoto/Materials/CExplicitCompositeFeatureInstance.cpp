#include "Kyoto/Materials/CCompositeFeatureInstance.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

namespace NMaterialUtil {

CExplicitCompositeFeatureInstance::CExplicitCompositeFeatureInstance(
    const rstl::string& name, EFeatureDataOrigin origin,
    rstl::vector< rstl::rc_ptr< IFeatureInstance > >&& instances,
    rstl::vector< SCompositeFeatureInstanceArgument >&& bindArguments,
    rstl::vector< SCompositeFeatureInstanceInternalOption >&& options,
    const rstl::rc_ptr< IFeatureInstance >& selector)
: CCompositeFeatureInstance(name, origin, rstl::move(instances),
                            rstl::vector< SCompositeFeatureInstanceArgument >(),
                            rstl::move(bindArguments), rstl::move(options),
                            rstl::vector< SCompositeFeatureInstanceInternalOptionRequirement >())
, mSelector(selector) {}

CExplicitCompositeFeatureInstance::CExplicitCompositeFeatureInstance(CInputStream& in)
: CCompositeFeatureInstance(in), mSelector(in.Get< rstl::rc_ptr< IFeatureInstance > >()) {}

CExplicitCompositeFeatureInstance::~CExplicitCompositeFeatureInstance() {}

void CExplicitCompositeFeatureInstance::PutTo(COutputStream& out) const {
  CCompositeFeatureInstance::PutTo(out);
  coutput_stream_helper(mSelector, out);
}

EFeatureInstanceType CExplicitCompositeFeatureInstance::GetType() const {
  return kFIT_ExplicitComposite;
}

uint CExplicitCompositeFeatureInstance::SelectOption(const CMaterialInstance& material,
                                                     const TFeatureOptionValues& values) const {
  return mSelector->SelectOption(material, values);
}

uint CExplicitCompositeFeatureInstance::SelectOptionIgnoreRequirements(
    const CMaterialInstance& material) const {
  return mSelector->SelectOptionIgnoreRequirements(material);
}

void CExplicitCompositeFeatureInstance::AccumulateSelectDynamicRuntimeIdFeatureInstancePtrs(
    rstl::vector< const CSimpleFeatureInstance* >& instances) const {
  mSelector->AccumulateSelectDynamicRuntimeIdFeatureInstancePtrs(instances);
}

rstl::optional_object< bool > CExplicitCompositeFeatureInstance::GetOptionAvailability(
    uint option, const TFeatureOptionAvailability& values) const {
  return mSelector->GetOptionAvailability(option, values);
}

} // namespace NMaterialUtil
