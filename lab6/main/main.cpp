#include "mainwnd.h"

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int showCommand) {
    MainWindow window;

    if (!window.create(instance, showCommand)) {
        return 1;
    }

    return window.run();
}