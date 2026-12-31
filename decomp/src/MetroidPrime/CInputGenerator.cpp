#include "MetroidPrime/CInputGenerator.hpp"

#include "Kyoto/Input/CFinalInput.hpp"
#include "MetroidPrime/CArchitectureMessage.hpp"
#include "MetroidPrime/NArchMsg.hpp"

static inline bool HasNothing(const CControllerGamepadData& data) {
  return !data.GetIsConnected() && !data.GetWasDisconnected();
}

IController* CInputGenerator::spController;

IController* CInputGenerator::GetControllerPtr() { return spController; }

CInputGenerator::CInputGenerator(COsContext& context) : mController(spController = IController::Create(context)) {
  mUserInput.reserve(16);
  for (int i = 0; i < 16; ++i) {
    mUserInput.push_back(rstl::make_ncrc_ptr< CArchMsgParmUserInput >(CFinalInput::NoInput(0, 1.f, nullptr),
                                                                      CArchMsgParmUserInput::EInputType(0)));
  }
}

CInputGenerator::~CInputGenerator() { spController = nullptr; }

void CInputGenerator::Update(float dt, CArchitectureQueue& queue) {
  if (mController.get() == nullptr) {
    queue.Push(NArchMsg::CreateMsg_UserInput(CFinalInput::NoInput(0, dt, nullptr),
                                             CArchMsgParmUserInput::EInputType(0)));
    return;
  }
  const int count = mController->GetMaximumDeviceCount();
  mController->Poll(dt);
  for (int i = 0; i < count; ++i) {
    if (mController->GetDeviceType(i) == 5 || HasNothing(mController->GetGamepadData(i))) {
      *mUserInput[i] = CArchMsgParmUserInput(CFinalInput::NoInput(i, dt, mController.get()),
                                             CArchMsgParmUserInput::EInputType(0));
    } else {
      *mUserInput[i] =
          CArchMsgParmUserInput(CFinalInput(i, dt, mController.get()), CArchMsgParmUserInput::EInputType(0));
    }
    queue.Push(NArchMsg::CreateMsg_UserInput(mUserInput[i]));
  }
}

void CInputGenerator::UpdateVibration() {
  if (mController.get() != nullptr) {
    mController->UpdateVibration();
  }
}
