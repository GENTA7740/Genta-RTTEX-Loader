#pragma once
#include <imgui.h>

#define GROW_SCALE 0.937f
namespace GentaGUI {
    bool ButtonWithStripe(const char* label, bool selected, float bWidth, ImTextureID icon = NULL, ImVec2 iconSize = ImVec2(0, 0), float growScale = GROW_SCALE);
}