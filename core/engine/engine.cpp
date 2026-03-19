#include "engine.h"
#include <stuff/Gothic.h>
#include <stuff/FontAwesome5.h>
#include <GLES3/gl3.h>
#include <thread>
#include <mutex>
#include <sdk/hash.hpp>
#include <binary/Reader.h>
#include <fstream>
#include <utils/utils.h>
#include <filesystem>
#include <Screens/Screens.h>
#include <GentaGUI/GentaGUI.h>
#include <stuff/Console.h>
std::mutex g_lockTextureThread;
constexpr size_t rttexHeaderSize = sizeof(rttex_header) + sizeof(rttex_mip_header);


void GentaEngine::InitOnce()
{
    m_pScreen = std::make_unique<Screens>();
    m_pScreen -> InitOnce(this);
}

bool GentaEngine::UnloadTexture(uint32_t hashID)
{
    auto it = m_textureMap.find(hashID);
    if (it == m_textureMap.end())
        return false;

    Texture& tex = it->second;

    if (tex.m_texture) {
        GLuint texID = (GLuint)(intptr_t)tex.m_texture;
        glDeleteTextures(1, &texID);
        tex.m_texture = NULL;
    }

    m_textureMap.erase(it);
    return true;
}

Texture * GentaEngine::LoadImageToGPU(std::string label, std::vector<uint8_t>& bytes, rttex_header rtHeader, rttex_mip_header mipMapHeader)
{
    uint32_t hashID = hs::hash32(label.data());
    if (m_textureMap.contains(hashID))
        return nullptr;
    GLuint textureID = NULL;

    std::vector<uint8_t> rttex_pixels;
    GLenum format = (rtHeader.bUsesAlpha) ? GL_RGBA : GL_RGB;

    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        format,
        rtHeader.originalWidth,
        rtHeader.originalHeight,
        0,
        format,
        GL_UNSIGNED_BYTE,
        bytes.data()
    );
#ifdef _USE_CLAMP_TO_EDGE_FILTER_
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
#else
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); // Usually this is better for 2D games. (Atleast for myself prefer using nearest filter)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
#endif
    
    m_textureMap.insert({
        hashID,
        Texture(label, (ImTextureID)(intptr_t)textureID, rtHeader, mipMapHeader)
        });
    return & m_textureMap[hashID];
}

Texture * GentaEngine::LoadTextureFromFile(const std::string& file)
{
    uint32_t id = hs::hash32(file.c_str());
    if (this -> m_textureMap.contains(id))
        return nullptr;
    
    std::vector<uint8_t> pixels;
    rttex_header header{};
    rttex_mip_header mipHeader{};

    std::thread ([&] {
        std::lock_guard<std::mutex> lock(g_lockTextureThread); // For safety purpose. (IDK why i do this when i'm literally use .join on main thread, LOL!)
        this -> UnpackTextureFromFile(file, pixels, header, mipHeader);
        }) . join();

    return this -> LoadImageToGPU(std::filesystem::path(file).stem().string() + ".rttex", pixels, header, mipHeader);
}

bool GentaEngine::UnpackTextureFromFile(const std::string& file, std::vector<uint8_t>& outPixels, rttex_header& rtHeader, rttex_mip_header& rtMipMapHeader)
{
    std::ifstream f(file, std::ios::binary | std::ios::ate);
    if (!f)
        return false;

    size_t size = (size_t)f.tellg();
    f.seekg(0);

    std::vector<uint8_t> data(size);
    f.read((char*)data.data(), size);

    if (size >= 6 && memcmp(data.data(), "RTPACK", 6) == 0)
    {
        std::vector<uint8_t> compressed(
            data.begin() + 32,
            data.end()
        );

        data = Utils::InflateBuffer(compressed);
        if (data.empty())
            return false;
    }

    if (data.size() < rttexHeaderSize)
        return false;

    if (memcmp(data.data(), "RTTXTR", 6) != 0)
        return false;
    rttex_header rttexHeader{};
    rttex_mip_header mipHead{};
    BinaryReader pRead(data);
    {
        rttexHeader.rtFileHeader = pRead.read_struct<RTFileHeader>();
        rttexHeader.height = pRead.read<int>();
        rttexHeader.width = pRead.read<int>();
        rttexHeader.format = pRead.read<int>();
        rttexHeader.originalHeight = pRead.read<int>();
        rttexHeader.originalWidth = pRead.read<int>();
        rttexHeader.bUsesAlpha = pRead.read<bool>();
        rttexHeader.bAlreadyCompressed = pRead.read<bool>();
        for (int i = 0; i < 2; i++) {
            rttexHeader.reservedFlags[i] = pRead.read<unsigned char>();
        }
        rttexHeader.mipmapCount = pRead.read<int>();
        for (int i = 0; i < 16; i++) {
            rttexHeader.reserved[i] = pRead.read<int>();
        }
        rtHeader = rttexHeader;
    }
    {
        for (int nMipLevel = 0; nMipLevel < rtHeader.mipmapCount; nMipLevel++) {
            mipHead = pRead.read_struct<rttex_mip_header>();
            int mipH = mipHead.height;
            int mipW = mipHead.width;
            break;
        }
        rtMipMapHeader = mipHead;
    }
    uint8_t colorChannels = (!rttexHeader.bUsesAlpha) ? 3 : 4;


    const uint8_t* src = data.data() + rttexHeaderSize;

    if (rttexHeader.width < rttexHeader.originalWidth || rttexHeader.height < rttexHeader.originalHeight)
        return false;

    size_t computeSize = static_cast<size_t>(rttexHeader.originalWidth * rttexHeader.originalHeight * colorChannels);
    outPixels.resize(computeSize);

    int srcStride = rttexHeader.width * colorChannels;
    int dstStride = rttexHeader.originalWidth * colorChannels;

    for (int y = 0; y < rttexHeader.originalHeight; y++)
    {
        int srcY = rttexHeader.originalHeight - 1 - y;

        const uint8_t* srcRow = src + srcY * srcStride;
        uint8_t* dstRow = &outPixels[y * dstStride];

        memcpy(dstRow, srcRow, dstStride);
    }
    
    return true;
}

void GentaEngine::GentaLegacyColoring(ImGuiStyle* pStyle) {
    ImVec4* colors = pStyle->Colors;
    colors[ImGuiCol_Text] = ImVec4(0.95f, 0.96f, 0.98f, 1.00f);
    colors[ImGuiCol_TextDisabled] = ImVec4(0.36f, 0.42f, 0.47f, 1.00f);
    colors[ImGuiCol_WindowBg] = ImVec4(0.0f, 0.0f, 0.0f, 1.00f);
    colors[ImGuiCol_ChildBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.235f);
    colors[ImGuiCol_PopupBg] = ImVec4(0.0f, 0.0f, 0.0f, 1.0f);
    colors[ImGuiCol_Border] = ImVec4(1.0f, 0.0f, 0.0f, 1.00f);
    colors[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    colors[ImGuiCol_FrameBg] = ImVec4(0.20f, 0.25f, 0.29f, 0.392f);
    colors[ImGuiCol_FrameBgHovered] = ImVec4(0.12f, 0.20f, 0.28f, 1.00f);
    colors[ImGuiCol_FrameBgActive] = ImVec4(0.09f, 0.12f, 0.14f, 1.00f);
    colors[ImGuiCol_TitleBg] = ImVec4(0.0f, 0.0f, 0.0f, 1.0f);
    colors[ImGuiCol_TitleBgActive] = ImVec4(0.0f, 0.0f, 0.0f, 1.00f);
    colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.00f, 0.00f, 0.00f, 1.0f);
    colors[ImGuiCol_MenuBarBg] = ImVec4(0.15f, 0.18f, 0.22f, 1.00f);
    colors[ImGuiCol_ScrollbarBg] = ImVec4(0.02f, 0.02f, 0.02f, 0.39f);
    colors[ImGuiCol_ScrollbarGrab] = ImVec4(1.0f, 0.0f, 0.0f, 0.392f);
    colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.0f, 1.0f, 1.0f, 0.392f);
    colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.0f, 1.0f, 1.0f, 0.392f);
    colors[ImGuiCol_CheckMark] = ImVec4(1.0f, 0.0f, 0.0f, 0.392f);
    colors[ImGuiCol_SliderGrab] = ImVec4(1.0f, 0.0f, 0.0f, 0.39f);
    colors[ImGuiCol_SliderGrabActive] = ImVec4(0.0f, 1.0f, 1.0f, 1.00f);
    colors[ImGuiCol_Button] = ImVec4(0.20f, 0.25f, 0.29f, 0.396f);
    colors[ImGuiCol_ButtonHovered] = ImVec4(1.0f, 0.0f, 0.0f, 0.235f);
    colors[ImGuiCol_ButtonActive] = ImVec4(0.0f, 1.0f, 1.0f, 0.235f);
    colors[ImGuiCol_Header] = ImVec4(1.0f, 0.0f, 0.0f, 0.235f);
    colors[ImGuiCol_HeaderHovered] = ImVec4(0.26f, 0.59f, 0.98f, 0.235f);
    colors[ImGuiCol_HeaderActive] = ImVec4(0.90f, 0.1f, 0.1f, 0.235f);
    colors[ImGuiCol_Separator] = ImVec4(1.0f, 0.0f, 0.0f, 1.00f);
    colors[ImGuiCol_SeparatorHovered] = ImVec4(0.10f, 0.40f, 0.75f, 0.78f);
    colors[ImGuiCol_SeparatorActive] = ImVec4(0.10f, 0.40f, 0.75f, 1.00f);
    colors[ImGuiCol_ResizeGrip] = ImVec4(1.0f, 0.0f, 0.0f, 0.25f);
    colors[ImGuiCol_ResizeGripHovered] = ImVec4(1.0f, 0.0f, 0.0f, 0.67f);
    colors[ImGuiCol_ResizeGripActive] = ImVec4(0.0f, 1.0f, 1.0f, 0.95f);
    colors[ImGuiCol_Tab] = ImVec4(0.0f, 0.0f, 0.0f, 0.196f);
    colors[ImGuiCol_TabHovered] = ImVec4(1.0f, 0.0f, 0.0f, 0.235f);
    colors[ImGuiCol_TabActive] = ImVec4(1.0f, 0.0f, 0.0f, 0.235f);
    colors[ImGuiCol_TabUnfocused] = ImVec4(0.0f, 0.0f, 0.0f, 1.00f);
    colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.11f, 0.15f, 0.17f, 1.00f);
    colors[ImGuiCol_PlotLines] = ImVec4(0.61f, 0.61f, 0.61f, 1.00f);
    colors[ImGuiCol_PlotLinesHovered] = ImVec4(1.00f, 0.43f, 0.35f, 1.00f);
    colors[ImGuiCol_PlotHistogram] = ImVec4(0.90f, 0.70f, 0.00f, 1.00f);
    colors[ImGuiCol_PlotHistogramHovered] = ImVec4(1.00f, 0.60f, 0.00f, 1.00f);
    colors[ImGuiCol_TextSelectedBg] = ImVec4(0.26f, 0.59f, 0.98f, 0.35f);
    colors[ImGuiCol_DragDropTarget] = ImVec4(1.00f, 1.00f, 0.00f, 0.90f);
    colors[ImGuiCol_NavHighlight] = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    colors[ImGuiCol_NavWindowingHighlight] = ImVec4(1.00f, 1.00f, 1.00f, 0.70f);
    colors[ImGuiCol_NavWindowingDimBg] = ImVec4(0.80f, 0.80f, 0.80f, 0.20f);
    colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.80f, 0.80f, 0.80f, 0.35f);

    pStyle -> WindowBorderSize = 0.0f;
    pStyle -> FrameBorderSize = 0.0f;
    pStyle -> TabBorderSize = 1.0f;
    pStyle -> WindowRounding = 10.0f;
    pStyle -> GrabMinSize = 25.0f;
    pStyle -> ScrollbarSize = 20.0f;
    pStyle -> GrabRounding = 0.0f;
    pStyle -> FramePadding = ImVec2(15.f, 10.f);
    pStyle -> WindowTitleAlign = ImVec2(0.5f, 0.5f);
    pStyle -> FrameRounding = 2.0f;
    pStyle -> ColorButtonPosition = ImGuiDir_Left;
}

void GentaEngine::OnRender()
{
    ImGui::PushFont(this -> m_pCustomFont);
    {
        {
            ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.0f, 0.0f, 0.0f, 0.0f)); 
            ImGui::BeginChild("_MAIN_CHILD_01", ImVec2(ImGui::GetContentRegionAvail().x * 0.122f, 0.f), false, ImGuiWindowFlags_::ImGuiWindowFlags_NoScrollbar);
            {
                float bWidth = ImGui::GetContentRegionAvail().x;
                for (int _index = 0; _index < (*this->m_pScreen->Get()).size(); ++_index) {
                    ImGui::PushStyleColor(ImGuiCol_::ImGuiCol_Button, (this->m_iCurrentMainTab == _index) ?
                        this -> m_vecRainbow :
                        ImGui::GetStyleColorVec4(ImGuiCol_::ImGuiCol_Button));
                    if (GentaGUI::ButtonWithStripe((*this->m_pScreen->Get())[_index].m_label.data() /* Confused? Haha! */, (this->m_iCurrentMainTab == _index), bWidth)) {
                        this->m_iCurrentMainTab = _index;
                    }
                    ImGui::PopStyleColor(1);
                }
            }
            ImGui::EndChild();
            ImGui::SameLine();
            ImGui::BeginChild("_MAIN_CHILD_02", ImVec2(ImGui::GetContentRegionAvail().x, 0));

            {
                ImGui::PopStyleColor(1);
                if (!(*this->m_pScreen->Get()).empty()) {
                    (*this->m_pScreen->Get())[this->m_iCurrentMainTab].m_signal();
                }
                else {
                    ImGui::TextUnformatted("Screens are empty!");
                }
            }
            ImGui::EndChild();
        }
    }
    ImGui::PopFont();
}



void GentaEngine::InitDraw(ImGuiIO * pIO)
{
    
    ImGuiStyle* styles = &ImGui::GetStyle();
    if (styles) {
        styles->WindowBorderSize = 0.0f;
        styles->FrameBorderSize = 0.0f;
        styles->TabBorderSize = 1.0f;
        styles->WindowRounding = 5.0f;
        styles->GrabRounding = 0.0f;
        styles->FramePadding = ImVec2(15.f, 10.f);
        styles->WindowTitleAlign = ImVec2(0.5f, 0.5f);
        styles->ColorButtonPosition = ImGuiDir_Left;

        ImFontConfig font_cfg;
        font_cfg.FontDataOwnedByAtlas = false;

        this -> GentaLegacyColoring(&ImGui::GetStyle());
        ImVec2 display_scale = ImVec2(
            static_cast<float>(pIO -> DisplaySize.x) * 0.00042083333f,
            static_cast<float>(pIO -> DisplaySize.y) * 0.00062592592f);
        {
            ImFontConfig font_cfg;
            font_cfg.FontDataOwnedByAtlas = false;
            pIO -> Fonts->AddFontFromMemoryTTF(
                (void*)gothic,
                sizeof(gothic),
                static_cast<float>(17) * (display_scale.x + display_scale.y),
                &font_cfg);
        }
        {
            styles->ScaleAllSizes(display_scale.x + display_scale.y);
        }
        {
            static const ImWchar iconRange[]{ ICON_MIN_FA, ICON_MAX_FA, 0 };
            ImFontConfig iconFa;
            iconFa.MergeMode = true;
            iconFa.PixelSnapH = true;
            iconFa.OversampleH = 3;
            iconFa.OversampleV = 3;
            this -> m_pCustomFont = pIO -> Fonts -> AddFontFromMemoryCompressedTTF(
                font_awesome_data,
                font_awesome_size,
                25.5f,
                &iconFa,
                iconRange);
        }

    }
}

std::unordered_map<uint32_t, Texture>* GentaEngine::GetTextureMap()
{
    return & this -> m_textureMap;
}
