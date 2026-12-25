#include "scale.h"

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

#include <cmath>

#define  IMGUI_DEFINE_MATH_OPERATORS
#include "third_party/imgui/imgui.h"

static float scaleFactor = 0.f;

static void CalcScaleFactor() {
    RECT desktop;
    const HWND hDesktop = GetDesktopWindow();
    GetWindowRect(hDesktop, &desktop);
    scaleFactor = std::round((float)desktop.bottom / 1080.f);
}

float Scale(float v) {
    if (scaleFactor == 0)
        CalcScaleFactor();
    return v * scaleFactor;
}

ImVec2 Scale(ImVec2 v) {
    if (scaleFactor == 0)
        CalcScaleFactor();
    return v * scaleFactor;
}