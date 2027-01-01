#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"

IRenderMethod::IRenderMethod(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IRenderMethod::~IRenderMethod() {}

TYPEDEF_INTERFACE_SOURCE(RenderMethod)

bool IRenderMethod::ResetForGeneration(CStateManager& mgr) { return true; }

CChar* IRenderMethod::Character() { return nullptr; }

const CChar* IRenderMethod::GetCharacter() const { return nullptr; }

void IRenderMethod::SetDepthBias(float bias) {}

float IRenderMethod::GetScriptDataDepthBias() const { return 0.f; }

void IRenderMethod::SetDistanceCulled(bool culled) {}

CRenderMethodAnim* IRenderMethod::AsRenderAnimated() { return nullptr; }

const CRenderMethodAnim* IRenderMethod::GetAsRenderAnimated() const { return nullptr; }
