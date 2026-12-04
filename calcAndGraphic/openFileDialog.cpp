#include "OpenFileDialog.h"
#include <vector>

namespace App {
    bool OpenFileDialog::Show() {
        static const wchar_t filter[] =
            L"Файли проєкту (*.cpp;*.h;*.rc)\0*.cpp;*.h;*.rc\0"
            L"Усі файли (*.*)\0*.*\0";

        std::vector<wchar_t> buffer(32768, L'\0');

        OPENFILENAMEW dialog = {};
        dialog.lStructSize = sizeof(dialog);
        dialog.hwndOwner = m_owner;
        dialog.lpstrFilter = filter;
        dialog.nFilterIndex = 1;
        dialog.lpstrFile = buffer.data();
        dialog.nMaxFile = static_cast<DWORD>(buffer.size());
        dialog.lpstrTitle = L"Виберіть папку проєкту та вкажіть головний файл";
        dialog.Flags = OFN_EXPLORER | OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST |
                       OFN_HIDEREADONLY | OFN_NOCHANGEDIR;

        if (!GetOpenFileNameW(&dialog))
            return false;

        m_selected = std::filesystem::path(buffer.data());
        return true;
    }
}