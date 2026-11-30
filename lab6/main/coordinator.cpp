#include "coordinator.h"

namespace {
    constexpr UINT ReplyTimeoutMs = 5000;
}

Coordinator::Status Coordinator::execute(HWND owner, const Protocol::GenerateParams& params) {
    HWND object2 = launcher_.ensureWindow(Protocol::Object2ClassName, Protocol::Object2Executable);
    if (object2 == nullptr) {
        return Status::Object2Unavailable;
    }

    if (!sendGenerate(object2, owner, params)) {
        return Status::GenerationFailed;
    }

    HWND object3 = launcher_.ensureWindow(Protocol::Object3ClassName, Protocol::Object3Executable);
    if (object3 == nullptr) {
        return Status::Object3Unavailable;
    }

    if (!sendSort(object3)) {
        return Status::SortingFailed;
    }

    arranger_.arrange(owner, object2, object3);
    SetForegroundWindow(owner);

    return Status::Success;
}

void Coordinator::shutdown() const {
    launcher_.closeWindow(Protocol::Object2ClassName);
    launcher_.closeWindow(Protocol::Object3ClassName);
}

const wchar_t* Coordinator::describe(Status status) {
    switch (status) {
        case Status::Object2Unavailable:
            return L"Не вдалося запустити програму Object2.";
        case Status::GenerationFailed:
            return L"Object2 не зміг створити вектор або записати його в буфер обміну.";
        case Status::Object3Unavailable:
            return L"Не вдалося запустити програму Object3.";
        case Status::SortingFailed:
            return L"Object3 не зміг прочитати вектор з буфера обміну або відсортувати його.";
        default:
            return L"";
    }
}

bool Coordinator::sendGenerate(HWND target, HWND sender, const Protocol::GenerateParams& params) const {
    COPYDATASTRUCT data = {};
    data.dwData = Protocol::CommandGenerate;
    data.cbData = sizeof(params);
    data.lpData = const_cast<Protocol::GenerateParams*>(&params);

    return sendWithTimeout(target, WM_COPYDATA,
                           reinterpret_cast<WPARAM>(sender),
                           reinterpret_cast<LPARAM>(&data));
}

bool Coordinator::sendSort(HWND target) const {
    return sendWithTimeout(target, Protocol::MsgSortVector, 0, 0);
}

bool Coordinator::sendWithTimeout(HWND target, UINT message, WPARAM wParam, LPARAM lParam) const {
    DWORD_PTR result = 0;

    const LRESULT sent = SendMessageTimeoutW(target, message, wParam, lParam,
                                             SMTO_ABORTIFHUNG | SMTO_NORMAL,
                                             ReplyTimeoutMs, &result);

    return sent != 0 && static_cast<LRESULT>(result) == Protocol::ResultOk;
}