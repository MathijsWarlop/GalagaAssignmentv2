#pragma once

#include "Singleton.h"
#include "Command.h"
#include "Controller.h"
#include <unordered_map>
#include <memory>
#include <set>
#include <iostream>

namespace dae
{
    class InputManager final : public Singleton<InputManager>
    {
    public:
        InputManager();
        ~InputManager();

        bool ProcessInput();

        // Bind commands for press, hold, and release actions
        void BindCommand(int button,
            std::unique_ptr<Command> pressCommand,
            std::unique_ptr<Command> holdCommand,
            std::unique_ptr<Command> releaseCommand,
            bool isControllerButton,
            int controllerIndex = 0);

        void UnbindCommand(int button, bool isControllerButton, int controllerIndex = 0);
        void ClearBindings();

        bool IsMouseClicked(float x, float y, float width, float height)
        {
            int mouseX, mouseY;
            Uint32 buttons = SDL_GetMouseState(&mouseX, &mouseY);
            if (buttons & SDL_BUTTON(SDL_BUTTON_LEFT))
            {
                return mouseX >= x && mouseX <= (x + width) &&
                    mouseY >= y && mouseY <= (y + height);
            }
            return false;
        }

        bool IsKeyDown(int key) const;

        Controller* GetController(int index)
        {
            auto it = m_controllers.find(index);
            if (it != m_controllers.end())
                return it->second.get();
            return nullptr;
        }

        const std::unordered_map<int, std::unique_ptr<Controller>>& GetControllers() const
        {
            return m_controllers;
        }

    private:
        void HandleControllerEvent(int controllerIndex, bool connected);

        std::set<int> m_HeldKeys;
        std::unordered_map<int, std::unique_ptr<Command>> m_PressCommands;
        std::unordered_map<int, std::unique_ptr<Command>> m_HoldCommands;
        std::unordered_map<int, std::unique_ptr<Command>> m_ReleaseCommands;

        std::unordered_map<int, bool> m_KeyStates; // Track key/button states
        std::unordered_map<int, std::unique_ptr<Controller>> m_controllers;
    };
}
