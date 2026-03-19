#include "Screens.h"
#include <engine/engine.h>

void Screens::InitOnce(GentaEngine* pEngine)
{
    this->AddScreen("Inspector", Screens::OnTextureInspector, pEngine);
}

void Screens::AddScreen(std::string_view label, auto&& fn, GentaEngine* pEngine)
{
    this->m_screens.emplace_back(
        this->BindEntity(label, fn, pEngine)
    );
}
 
Entity Screens::BindEntity(std::string_view label, auto&& fn, GentaEngine* pEngine) {
    Entity e{ label, {} };
    e.m_signal.connect(std::bind(fn, pEngine));
    return e;
}

std::vector<Entity>* Screens::Get()
{
    return &this -> m_screens;
}

