#include <engine/engine.h>
#include <Screens/Screens.h>
#include <sdk/hash.hpp>
#include <stuff/FontAwesome5.h>
#include <windows.h>
#include <commdlg.h>
#include <iostream>
#include <stuff/Console.h>
void Screens::OnTextureInspector(GentaEngine* pEngine)
{
    static int s_iSelectedTextureInspectorIndex{ 0 };
    auto* texMap = pEngine->GetTextureMap();

	ImGui::BeginChild(hs::hash32("MainChild_0"), ImVec2(ImGui::GetContentRegionAvail().x, ImGui::GetFrameHeightWithSpacing() * -1), ImGuiChildFlags_::ImGuiChildFlags_Borders, ImGuiWindowFlags_::ImGuiWindowFlags_None);
	{
        if (!texMap->empty() && s_iSelectedTextureInspectorIndex >= 0) {
            auto it = texMap->begin();
            std::advance(it, s_iSelectedTextureInspectorIndex);

            Texture& tex = it->second;

            if (tex.m_texture) {
                auto size = tex.GetTextureSizeGUISpace();

                ImGui::Image(
                    tex.m_texture,
                    ImVec2(size.x, size.y)
                );
                ImVec2 imgMin = ImGui::GetItemRectMin();
                ImVec2 imgMax = ImGui::GetItemRectMax();

                if (ImGui::IsItemHovered()) {
                    ImVec2 mouse = ImGui::GetIO().MousePos;

                    float tileSize = 32.f;

                    float scaleX = (imgMax.x - imgMin.x) / tex.m_rttexHeader.width;
                    float scaleY = (imgMax.y - imgMin.y) / tex.m_rttexHeader.height;

                    float tileW = tileSize * scaleX;
                    float tileH = tileSize * scaleY;

                    int tileX = (int)((mouse.x - imgMin.x) / tileW);
                    int tileY = (int)((mouse.y - imgMin.y) / tileH);

                    int maxTileX = static_cast<int>(tex.m_rttexHeader.width / tileSize);
                    int maxTileY = static_cast<int>(tex.m_rttexHeader.height / tileSize);

                    if (tileX >= 0 && tileY >= 0 && tileX < maxTileX && tileY < maxTileY) {
                        ImDrawList* draw = ImGui::GetWindowDrawList();

                        ImVec2 tileMin = ImVec2(
                            imgMin.x + tileX * tileW,
                            imgMin.y + tileY * tileH
                        );

                        ImVec2 tileMax = ImVec2(
                            tileMin.x + tileW,
                            tileMin.y + tileH
                        );

                        draw->AddRect(tileMin, tileMax, IM_COL32(255, 255, 0, 255), 0.f, 0, 2.f);

                        ImGui::BeginTooltip();
                        ImGui::Text("Tile: (%d, %d)", tileX, tileY);
                        ImGui::Text("Pixel: (%d, %d)", (int)(tileX * tileSize), (int)(tileY * tileSize));
                        ImGui::EndTooltip();
                    }
                }
            }
        }
	}
	ImGui::EndChild();
    if (ImGui::Button(ICON_FA_SEARCH " Open", ImVec2(ImGui::GetContentRegionAvail().x * 0.15f, 0))) {
        char filePath[MAX_PATH] = { 0 };

        OPENFILENAMEA ofn;
        ZeroMemory(&ofn, sizeof(ofn));

        ofn.lStructSize = sizeof(ofn);
        ofn.lpstrFilter = "RTTEX Files (*.rttex)\0*.rttex\0All Files (*.*)\0*.*\0";
        ofn.lpstrFile = filePath;
        ofn.nMaxFile = MAX_PATH;
        ofn.Flags = OFN_EXPLORER | OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;
        ofn.lpstrDefExt = "rttex";

        if (GetOpenFileNameA(&ofn)) {
            std::string selectedPath = filePath;
            std::cout << "Selected file: " << selectedPath << std::endl;
            if (auto pTexture = pEngine -> LoadTextureFromFile(selectedPath); pTexture) {
                LOG_DEBUG_F("{} Loaded, with size: {} x {}.\n", pTexture->m_label, pTexture->m_rttexHeader.width, pTexture->m_rttexHeader.height);
            }
        }
    }
    std::vector<const char*> labels;
    ImGui::SameLine();
    if (!texMap->empty()) {
        labels.reserve(texMap->size());
        for (auto& [id, tex] : *texMap) {
            labels.push_back(tex.m_label.data());
        }
        if (s_iSelectedTextureInspectorIndex >= (int)labels.size())
            s_iSelectedTextureInspectorIndex = 0;
    }
    ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x * 0.848f);
    ImGui::Combo("##TEXTURES", &s_iSelectedTextureInspectorIndex, labels.data(), (int)labels.size());
    ImGui::SameLine();
    if (ImGui::Button(ICON_FA_TRASH " Unload", ImVec2(ImGui::GetContentRegionAvail().x, 0))) {
        if (!texMap->empty()) {
            auto it = texMap->begin();
            std::advance(it, s_iSelectedTextureInspectorIndex);

            uint32_t id = it->first;

            pEngine->UnloadTexture(id);
            if (s_iSelectedTextureInspectorIndex > 0)
                s_iSelectedTextureInspectorIndex--;
        }
    }
}
 