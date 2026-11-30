#pragma once

#include "proces_launcher.h"
#include "protocol.h"
#include "window_arranger.h"

class Coordinator {
    public:
        enum class Status {
            Success,
            Object2Unavailable,
            GenerationFailed,
            Object3Unavailable,
            SortingFailed
        };

        Status execute(HWND owner, const Protocol::GenerateParams& params);
        void shutdown() const;

        static const wchar_t* describe(Status status);

    private:
        bool sendGenerate(HWND target, HWND sender, const Protocol::GenerateParams& params) const;
        bool sendSort(HWND target) const;
        bool sendWithTimeout(HWND target, UINT message, WPARAM wParam, LPARAM lParam) const;

        ProcessLauncher launcher_;
        WindowArranger arranger_;
};