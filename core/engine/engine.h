#pragma once
#include <memory>
#include <vector>
#include <unordered_map>
#include <texture/texture.h>
#include <screens/Screens.h>
#include <imgui.h>
class GentaEngine {
	private:
		ImFont * m_pCustomFont = nullptr;
		std::unordered_map<uint32_t, Texture> m_textureMap;
		std::unique_ptr<Screens> m_pScreen;
		ImVec4 m_vecRainbow = { 1.f, 1.f, 1.f, 1.f };
		int m_iCurrentMainTab = 0;
	public:
		bool UnloadTexture(uint32_t hashID);
		Texture * LoadImageToGPU(std::string label, std::vector<uint8_t>& bytes, rttex_header rtHeader, rttex_mip_header rtMipMapHeader);
		Texture * LoadTextureFromFile(const std::string& file);
		bool UnpackTextureFromFile(const std::string& file, std::vector<uint8_t>& outPixels, rttex_header& rtHeader, rttex_mip_header& rtMipMapHeader);
		void GentaLegacyColoring(ImGuiStyle* pStyle);

	public:
		void OnRender();

	public:
		GentaEngine() = default;
		~GentaEngine() = default;
		void InitOnce();
		void InitDraw(ImGuiIO * pIO);

	public:
		std::unordered_map<uint32_t, Texture> * GetTextureMap();
};