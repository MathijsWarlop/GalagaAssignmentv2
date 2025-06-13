#pragma once

#include "BaseComponent.h"
#include "TextRendererComponent.h"
#include "GameObject.h"
#include "ServiceLocator.h"
#include "HighscoreManager.h"
#include "InputManager.h"
#include <string>
#include <cctype>
#include <array>
#include <functional>

class InitialsInputComponent : public dae::BaseComponent
{
public:
    using ConfirmCallback = std::function<void(const std::string&)>;

    explicit InitialsInputComponent(dae::GameObject* owner)
        : BaseComponent(owner)
    {
        m_Initials = { 'A', 'A', 'A' };
        m_CurrentIndex = 0;
    }

    void Update(float) override
    {


        //Decrement cooldowns
        if (m_LeftCooldown > 0) --m_LeftCooldown;
        if (m_RightCooldown > 0) --m_RightCooldown;
        if (m_UpCooldown > 0) --m_UpCooldown;
        if (m_DownCooldown > 0) --m_DownCooldown;

        // Input state
        bool left = IsInputPressed(SDL_SCANCODE_LEFT, SDL_CONTROLLER_BUTTON_DPAD_LEFT);
        bool right = IsInputPressed(SDL_SCANCODE_RIGHT, SDL_CONTROLLER_BUTTON_DPAD_RIGHT);
        bool up = IsInputPressed(SDL_SCANCODE_UP, SDL_CONTROLLER_BUTTON_DPAD_UP);
        bool down = IsInputPressed(SDL_SCANCODE_DOWN, SDL_CONTROLLER_BUTTON_DPAD_DOWN);
        bool confirm = IsInputPressed(SDL_SCANCODE_RETURN, SDL_CONTROLLER_BUTTON_B);

        // Navigate Left/right
        if (right && m_RightCooldown == 0)
        {
            m_CurrentIndex = (m_CurrentIndex + 1) % 3;
            m_RightCooldown = COOLDOWN_FRAMES;
        }

        if (left && m_LeftCooldown == 0)
        {
            m_CurrentIndex = (m_CurrentIndex + 2) % 3;
            m_LeftCooldown = COOLDOWN_FRAMES;
        }

        // Change letter
        if (up && m_UpCooldown == 0)
        {
            m_Initials[m_CurrentIndex] = NextChar(m_Initials[m_CurrentIndex]);
            m_UpCooldown = COOLDOWN_FRAMES;
        }

        if (down && m_DownCooldown == 0)
        {
            m_Initials[m_CurrentIndex] = PrevChar(m_Initials[m_CurrentIndex]);
            m_DownCooldown = COOLDOWN_FRAMES;
        }

        // Confirm once
        if (confirm && !m_ReturnWasDown && m_ConfirmCallback && !m_Confirmed)
        {
            std::cout << "highscore noted";
            m_ConfirmCallback(GetInitials());
            m_Confirmed = true;
        }
        m_ReturnWasDown = confirm;

        UpdateText();
    }

    void SetConfirmCallback(ConfirmCallback cb) { m_ConfirmCallback = std::move(cb); }

private:
    char NextChar(char c) { return c == 'Z' ? 'A' : c + 1; }
    char PrevChar(char c) { return c == 'A' ? 'Z' : c - 1; }

    std::string GetInitials() const
    {
        return std::string(m_Initials.begin(), m_Initials.end());
    }

    void UpdateText()
    {
        std::string displayText;
        for (int i = 0; i < 3; ++i)
        {
            if (i == m_CurrentIndex) displayText += "[";
            displayText += m_Initials[i];
            if (i == m_CurrentIndex) displayText += "]";
        }

        if (!m_TextRenderer)
            m_TextRenderer = GetOwner()->AddComponent<dae::TextRendererComponent>(displayText, 100.f, 300.f);
        else
            m_TextRenderer->SetText(displayText);
    }

    bool IsInputPressed(SDL_Scancode key, SDL_GameControllerButton button)
    {
        const Uint8* state = SDL_GetKeyboardState(nullptr);
        bool keyPressed = state[key] != 0;

        auto controller = dae::InputManager::GetInstance().GetController(0);
        bool buttonPressed = controller ? controller->IsButtonPressed(button) : false;

        return keyPressed || buttonPressed;
    }

private:
    std::array<char, 3> m_Initials;
    int m_CurrentIndex;
    ConfirmCallback m_ConfirmCallback;
    dae::TextRendererComponent* m_TextRenderer = nullptr;

    bool m_ReturnWasDown = false;
    bool m_Confirmed = false;

    int m_LeftCooldown = 0;
    int m_RightCooldown = 0;
    int m_UpCooldown = 0;
    int m_DownCooldown = 0;

    static constexpr int COOLDOWN_FRAMES = 8;
};
