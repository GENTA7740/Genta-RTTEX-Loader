#pragma once

#include <Entity/Entity.h>
class Screens {
	private:
		std::vector<Entity> m_screens;
		
	public:
		void InitOnce(class GentaEngine* pEngine);
	public:
		void AddScreen(std::string_view label, auto&& fn, GentaEngine* pEngine);
		Entity BindEntity(std::string_view label, auto&& fn, class GentaEngine* pEngine);
	public:
		std::vector<Entity> * Get();
	public:
		static void OnTextureInspector(class GentaEngine* pEngine);

};