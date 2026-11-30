#pragma once

#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif

#include <windows.h>

namespace Protocol {
    constexpr const wchar_t* Object2ClassName = L"Lab6Object2Window";
    constexpr const wchar_t* Object3ClassName = L"Lab6Object3Window";

    constexpr const wchar_t* Object2Executable = L"Object2.exe";
    constexpr const wchar_t* Object3Executable = L"Object3.exe";

    constexpr UINT MsgSortVector = WM_APP + 2;

    constexpr ULONG_PTR CommandGenerate = 1;

    constexpr LRESULT ResultOk = 1;
    constexpr LRESULT ResultFail = 0;

    struct GenerateParams {
        int count;
        double minValue;
        double maxValue;
    };
}