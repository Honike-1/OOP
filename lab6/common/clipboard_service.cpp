#include "clipboard_service.h"
#include <cstring>

namespace {
    constexpr int OpenAttempts = 10;
    constexpr DWORD OpenRetryDelayMs = 20;

    class ClipboardGuard {
        public:
            explicit ClipboardGuard(HWND owner) : opened_(false) {
                for (int attempt = 0; attempt < OpenAttempts && !opened_; ++attempt) {
                    opened_ = OpenClipboard(owner) != FALSE;
                    if (!opened_) {
                        Sleep(OpenRetryDelayMs);
                    }
                }
            }

            ~ClipboardGuard() {
                if (opened_) {
                    CloseClipboard();
                }
            }

            ClipboardGuard(const ClipboardGuard&) = delete;
            ClipboardGuard& operator=(const ClipboardGuard&) = delete;

            bool isOpened() const {
                return opened_;
            }

        private:
            bool opened_;
    };
}

ClipboardService::ClipboardService(HWND owner) : owner_(owner) {}

bool ClipboardService::writeText(const std::wstring& text) const {
    ClipboardGuard guard(owner_);
    if (!guard.isOpened()) {
        return false;
    }

    const SIZE_T bytes = (text.size() + 1) * sizeof(wchar_t);
    HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (memory == nullptr) {
        return false;
    }

    void* locked = GlobalLock(memory);
    if (locked == nullptr) {
        GlobalFree(memory);
        return false;
    }

    std::memcpy(locked, text.c_str(), bytes);
    GlobalUnlock(memory);

    if (!EmptyClipboard()) {
        GlobalFree(memory);
        return false;
    }

    if (SetClipboardData(CF_UNICODETEXT, memory) == nullptr) {
        GlobalFree(memory);
        return false;
    }

    return true;
}

bool ClipboardService::readText(std::wstring& text) const {
    ClipboardGuard guard(owner_);
    if (!guard.isOpened()) {
        return false;
    }

    if (!IsClipboardFormatAvailable(CF_UNICODETEXT)) {
        return false;
    }

    HANDLE handle = GetClipboardData(CF_UNICODETEXT);
    if (handle == nullptr) {
        return false;
    }

    const wchar_t* locked = static_cast<const wchar_t*>(GlobalLock(handle));
    if (locked == nullptr) {
        return false;
    }

    text.assign(locked);
    GlobalUnlock(handle);

    return true;
}