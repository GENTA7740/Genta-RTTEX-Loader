#pragma once
#include <imgui.h>
#include <CMath/Vector2.h>
#include <sdk/RTFileFormat.h>
struct Texture {
    std::string m_label{};
    ImTextureID m_texture = NULL;
    rttex_header m_rttexHeader{};
    rttex_mip_header m_rttexMipHeader{};


    [[nodiscard]] inline Vector2<float> GetTextureSizeGUISpace() const {
        return { ImGui::GetContentRegionAvail().x, ImGui::GetContentRegionAvail().x / (this->m_rttexHeader.width / this->m_rttexHeader.height)};
    }
    
};