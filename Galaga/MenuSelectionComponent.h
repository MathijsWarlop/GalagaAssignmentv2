#pragma once
#include "BaseComponent.h"
#include "GameObject.h"
#include "TextRendererComponent.h"
#include <functional>
#include <SDL.h>
#include <vector>

class MenuSelectorComponent final : public dae::BaseComponent
{
public:
    explicit MenuSelectorComponent(dae::GameObject* pOwner)
        : dae::BaseComponent(pOwner)
    {
    }

    void Update(float) override
    {
        if (!m_Initialized)
        {
            if (!m_Options.empty())
            {
                SetOptionColor(m_SelectedIndex, { 255, 255, 0, 255 }); // Highlight first option yellow
            }
            m_Initialized = true;
        }

        if (IsKeyPressed(SDL_SCANCODE_DOWN) && !m_PreviousDown) Navigate(1);
        if (IsKeyPressed(SDL_SCANCODE_UP) && !m_PreviousUp) Navigate(-1);
        if (IsKeyPressed(SDL_SCANCODE_RETURN) && !m_PreviousReturn) Select();

        m_PreviousDown = IsKeyPressed(SDL_SCANCODE_DOWN);
        m_PreviousUp = IsKeyPressed(SDL_SCANCODE_UP);
        m_PreviousReturn = IsKeyPressed(SDL_SCANCODE_RETURN);
    }

    // Accept raw pointer to GameObject (non-owning)
    void AddOption(dae::GameObject* option, std::function<void()> callback)
    {
        m_Options.push_back(option);
        m_Callbacks.push_back(std::move(callback));
    }

    ~MenuSelectorComponent() override = default;

private:
    void Navigate(int direction)
    {
        SetOptionColor(m_SelectedIndex, { 255, 255, 255, 255 }); // White old
        m_SelectedIndex = (m_SelectedIndex + direction + m_Options.size()) % m_Options.size();
        SetOptionColor(m_SelectedIndex, { 255, 255, 0, 255 }); // Yellow new
    }

    void Select()
    {
        if (m_SelectedIndex < m_Callbacks.size())
            m_Callbacks[m_SelectedIndex]();
    }

    void SetOptionColor(size_t index, SDL_Color color)
    {
        if (index < m_Options.size())
        {
            auto textRenderer = m_Options[index]->GetComponent<dae::TextRendererComponent>();
            if (textRenderer)
                textRenderer->SetColor(color);
        }
    }

    static bool IsKeyPressed(SDL_Scancode key)
    {
        const Uint8* state = SDL_GetKeyboardState(nullptr);
        return state[key];
    }

private:
    std::vector<dae::GameObject*> m_Options;              // raw pointers, non-owning
    std::vector<std::function<void()>> m_Callbacks;
    size_t m_SelectedIndex{ 0 };
    bool m_Initialized = false;

    bool m_PreviousDown = false;
    bool m_PreviousUp = false;
    bool m_PreviousReturn = false;
};
