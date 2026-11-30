#include "object2.h"

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int showCommand) {
    Object2Window window;

    if (!window.create(instance, showCommand)) {
        return 1;
    }

    return window.run();
}