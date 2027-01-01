#include "MetroidPrime/Enemies/CFlaahgraRendererMP1.hpp"

#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "rstl/optional_object.hpp"

CFlaahgraRendererMP1::CFlaahgraRendererMP1(const CEntityInfoMP1& info, TUniqueId owner,
                                           const CTransform4f& xf)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(kMT_Character), CActorParametersMP1(),
            kInvalidUniqueId)
, mFlaahgraId(owner) {}

void CFlaahgraRendererMP1::AddToRenderer(const CFrustumPlanes& planes,
                                         const CStateManager& mgr) const {}

rstl::optional_object< CAABox > CFlaahgraRendererMP1::GetTouchBounds() const {
  return rstl::optional_object< CAABox >();
}
