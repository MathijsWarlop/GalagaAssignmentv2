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
    explicit MenuSelectorComponent(dae::GameObject* pOwner, SDL_GameController* pController = nullptr)
        : dae::BaseComponent(pOwner)
        , m_pController(pController)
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

        bool downPressed = IsInputPressed(SDL_SCANCODE_DOWN, SDL_CONTROLLER_BUTTON_DPAD_DOWN);
        bool upPressed = IsInputPressed(SDL_SCANCODE_UP, SDL_CONTROLLER_BUTTON_DPAD_UP);
        bool aPressed = IsInputPressed(SDL_SCANCODE_SPACE, SDL_CONTROLLER_BUTTON_A);

        if (downPressed && !m_PreviousDown) Navigate(1);
        if (upPressed && !m_PreviousUp) Navigate(-1);
        if (aPressed && !m_PreviousReturn) Select();

        m_PreviousDown = downPressed;
        m_PreviousUp = upPressed;
        m_PreviousReturn = aPressed;
    }

    void AddOption(dae::GameObject* option, std::function<void()> callback)
    {
        m_Options.push_back(option);
        m_Callbacks.push_back(std::move(callback));
    }

    ~MenuSelectorComponent() override = default;

    void SetController(SDL_GameController* pController)
    {
        m_pController = pController;
    }

private:
    void Navigate(int direction)
    {
        SetOptionColor(m_SelectedIndex, { 255, 255, 255, 255 }); 
        m_SelectedIndex = (m_SelectedIndex + direction + m_Options.size()) % m_Options.size();
        SetOptionColor(m_SelectedIndex, { 255, 255, 0, 255 });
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

    bool IsInputPressed(SDL_Scancode key, SDL_GameControllerButton button)
    {
        const Uint8* state = SDL_GetKeyboardState(nullptr);
        bool keyPressed = state[key] != 0;

        auto controller = dae::InputManager::GetInstance().GetController(0); 
        bool buttonPressed = controller ? controller->IsButtonPressed(button) : false;

        return keyPressed || buttonPressed;
    }


    bool IsControllerButtonPressed(SDL_GameControllerButton button) const
    {
        if (!m_pController)
            return false;
        return SDL_GameControllerGetButton(m_pController, button) != 0;
    }

private:
    std::vector<dae::GameObject*> m_Options;              
    std::vector<std::function<void()>> m_Callbacks;
    size_t m_SelectedIndex{ 0 };
    bool m_Initialized = false;

    bool m_PreviousDown = false;
    bool m_PreviousUp = false;
    bool m_PreviousReturn = false;

    SDL_GameController* m_pController{ nullptr };  
};
