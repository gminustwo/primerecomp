#pragma once

#include "Kyoto/Math/CColor4f.hpp"
#include "MetroidPrime/NGOCIter.hpp"
#include "MetroidPrime/ScriptTypes.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethodVisitor.hpp"
#include "types.h"

class CGameObjectComponent;
class CStateManager;

// Gives a color to everything a component links to. Only what the components use.
namespace NColorModifierUtils {
// What gets the color. The names of the values are guesses.
enum EMode : int { kM_ColorEffect3, kM_BakedLighting, kM_ColorEffect0, kM_ColorEffect1 };

void ApplyNewColor(CStateManager& mgr, const CColor4f& color, EMode mode, const CGameObjectComponent& component,
                   const NScriptMsg::EScriptLink& link);
void ApplyColorEffect(CStateManager& mgr, NGOCIter::CLinkedObjectRange& objects, IRenderMethod::EColorEffect effect,
                      const CColor4f& color);

// Gives the color to every way of drawing that it visits.
class CSetColorEffectVisitorNc : public IRenderMethodVisitorNc {
public:
  CSetColorEffectVisitorNc(IRenderMethod::EColorEffect effect, const CColor4f& color);
  void Visit(CStateManager& mgr, IRenderMethod& method) override;

private:
  IRenderMethod::EColorEffect mEffect;
  CColor4f mColor;
};
CHECK_SIZEOF(CSetColorEffectVisitorNc, 0x20);
} // namespace NColorModifierUtils
