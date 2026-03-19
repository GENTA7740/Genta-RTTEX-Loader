#include "GentaGUI.h"
#include <unordered_map>
#include <imgui_internal.h>

bool GentaGUI::ButtonWithStripe(const char* label, bool selected, float bWidth, ImTextureID icon, ImVec2 iconSize, float growScale)
{
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    if (window->SkipItems)
        return false;

    ImGuiContext& g = *GImGui;
    const ImGuiStyle& style = g.Style;
    const ImGuiID id = window->GetID(label);
    const ImVec2 label_size = ImGui::CalcTextSize(label, NULL, true);
    ImDrawList* draw = ImGui::GetWindowDrawList();

    const float stripeWidth = ImGui::GetFontSize() * 0.5f;
    const float buttonHeight = label_size.y + style.FramePadding.y * 2.0f + 8.0f;

    ImVec2 pos = window->DC.CursorPos;
    ImVec2 size = ImGui::CalcItemSize(ImVec2(bWidth, buttonHeight),
        label_size.x + style.FramePadding.x * 2.0f,
        label_size.y + style.FramePadding.y * 2.0f);
    ImRect bb(pos, pos + size);
    ImGui::ItemSize(size, style.FramePadding.y);

    if (!ImGui::ItemAdd(bb, id))
        return false;

    bool hovered, held;
    bool pressed = ImGui::ButtonBehavior(bb, id, &hovered, &held);
    if (hovered || held)
        ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);

    static std::unordered_map<ImGuiID, float> scaleMap;
    float& scale = scaleMap[id];
    if (scale == 0.0f) scale = 1.0f;

    float target = hovered ? growScale : 1.0f;
    scale = ImLerp(scale, target, 0.18f);

    ImVec2 center = bb.GetCenter();
    ImVec2 halfSize = (bb.GetSize() * scale) * 0.5f;
    ImRect grow_bb(center - halfSize, center + halfSize);

    if (selected)
    {
        draw->AddRectFilled(
            ImVec2(grow_bb.Min.x - 3, grow_bb.Min.y - 1),
            ImVec2(grow_bb.Max.x + 3, grow_bb.Max.y + 0),
            ImColor(43, 43, 40, 255)
        );
        draw->AddRectFilled(
            ImVec2(grow_bb.Min.x, grow_bb.Min.y - 1),
            ImVec2(grow_bb.Min.x + stripeWidth, grow_bb.Max.y + 0),
            ImGui::GetColorU32(ImGuiCol_Button)
        );
    }
    else
    {
        ImColor bgColor = hovered ? ImColor(32, 31, 32, 255) : ImColor(32, 31, 32, 0);
        draw->AddRectFilled(grow_bb.Min, grow_bb.Max, bgColor);

        if (hovered)
        {
            draw->AddRectFilled(
                ImVec2(grow_bb.Min.x, grow_bb.Min.y - 1),
                ImVec2(grow_bb.Min.x + stripeWidth, grow_bb.Max.y + 0),
                ImColor(100, 100, 100, 180)
            );
        }
    }

    ImVec4 textColor = selected
        ? ImVec4(200 / 255.f, 45 / 255.f, 35 / 255.f, 1.0f)
        : ImVec4(1.0f, 1.0f, 1.0f, 1.0f);

    float startX = grow_bb.Min.x + stripeWidth;

    if (icon != NULL && iconSize.x > 0 && iconSize.y > 0)
    {
        ImVec2 scaledIcon = iconSize * scale;
        ImVec2 iconPos(
            startX + style.FramePadding.x,
            grow_bb.Min.y + (grow_bb.GetHeight() - scaledIcon.y) * 0.5f
        );

        draw->AddImage(icon,
            iconPos,
            ImVec2(iconPos.x + scaledIcon.x, iconPos.y + scaledIcon.y)
        );
        startX += scaledIcon.x + style.ItemInnerSpacing.x;
    }

    ImVec2 scaledLabel = label_size * scale;
    float text_pos_x = startX + ((bWidth - (startX - grow_bb.Min.x)) - scaledLabel.x) * 0.5f;
    ImVec2 text_pos(text_pos_x, center.y - scaledLabel.y * 0.5f);

    draw->AddText(
        NULL,
        g.FontSize * scale,
        text_pos,
        ImGui::ColorConvertFloat4ToU32(textColor),
        label
    );

    return pressed;
}
