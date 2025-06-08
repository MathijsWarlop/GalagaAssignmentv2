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
        auto& input = dae::InputManager::GetInstance();

        // Decrement cooldowns (if > 0)
        if (m_LeftCooldown > 0) --m_LeftCooldown;
        if (m_RightCooldown > 0) --m_RightCooldown;
        if (m_UpCooldown > 0) --m_UpCooldown;
        if (m_DownCooldown > 0) --m_DownCooldown;

        // Move left/right with cooldown
        if (input.IsKeyDown(SDL_SCANCODE_RIGHT))
        {
            if (m_RightCooldown == 0)
            {
                m_CurrentIndex = (m_CurrentIndex + 1) % 3;
                m_RightCooldown = COOLDOWN_FRAMES;
            }
        }
        else
        {
            m_RightCooldown = 0; // reset cooldown when key released
        }

        if (input.IsKeyDown(SDL_SCANCODE_LEFT))
        {
            if (m_LeftCooldown == 0)
            {
                m_CurrentIndex = (m_CurrentIndex + 2) % 3; // +2 mod 3 moves left
                m_LeftCooldown = COOLDOWN_FRAMES;
            }
        }
        else
        {
            m_LeftCooldown = 0;
        }

        // Scroll letter up/down with cooldown
        if (input.IsKeyDown(SDL_SCANCODE_UP))
        {
            if (m_UpCooldown == 0)
            {
                m_Initials[m_CurrentIndex] = NextChar(m_Initials[m_CurrentIndex]);
                m_UpCooldown = COOLDOWN_FRAMES;
            }
        }
        else
        {
            m_UpCooldown = 0;
        }

        if (input.IsKeyDown(SDL_SCANCODE_DOWN))
        {
            if (m_DownCooldown == 0)
            {
                m_Initials[m_CurrentIndex] = PrevChar(m_Initials[m_CurrentIndex]);
                m_DownCooldown = COOLDOWN_FRAMES;
            }
        }
        else
        {
            m_DownCooldown = 0;
        }

        // Confirm with Enter **only once**
        bool returnIsDown = input.IsKeyDown(SDL_SCANCODE_RETURN);
        if (returnIsDown && !m_ReturnWasDown && m_ConfirmCallback && !m_Confirmed)
        {
            std::cout << "highscore noted";
            m_ConfirmCallback(GetInitials());
            m_Confirmed = true;  // prevent future calls
        }
        m_ReturnWasDown = returnIsDown;

        UpdateText();
    }

    void SetConfirmCallback(ConfirmCallback cb) { m_ConfirmCallback = std::move(cb); }

private:
    char NextChar(char c)
    {
        return c == 'Z' ? 'A' : c + 1;
    }

    char PrevChar(char c)
    {
        return c == 'A' ? 'Z' : c - 1;
    }

    std::string GetInitials() const
    {
        return std::string(m_Initials.begin(), m_Initials.end());
    }

    void UpdateText()
    {
        // Render initials with cursor indication (e.g. brackets around current letter)
        std::string displayText;
        for (int i = 0; i < 3; ++i)
        {
            if (i == m_CurrentIndex) displayText += "[";

            displayText += m_Initials[i];

            if (i == m_CurrentIndex) displayText += "]";
        }

        if (!m_TextRenderer)
        {
            m_TextRenderer = GetOwner()->AddComponent<dae::TextRendererComponent>(displayText, 100.f, 300.f);
        }
        else
        {
            m_TextRenderer->SetText(displayText);
        }
    }

    std::array<char, 3> m_Initials;
    int m_CurrentIndex;
    ConfirmCallback m_ConfirmCallback;
    dae::TextRendererComponent* m_TextRenderer = nullptr;
    bool m_ReturnWasDown = false;

    int m_LeftCooldown = 0;
    int m_RightCooldown = 0;
    int m_UpCooldown = 0;
    int m_DownCooldown = 0;
    static constexpr int COOLDOWN_FRAMES = 8; // how many frames between repeats

    bool m_Confirmed = false;
};


