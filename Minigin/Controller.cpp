#include "Controller.h"
#include <iostream>
#include <unordered_set>


Controller::Controller(int index)
    : m_Index(index), m_pController(nullptr)
{
    if (SDL_IsGameController(index))
    {
        m_pController = SDL_GameControllerOpen(index);
        if (!m_pController)
        {
            std::cerr << "Failed to open controller " << index << ": " << SDL_GetError() << std::endl;
        }
        else
        {
            std::cout << "Controller " << index << " initialized successfully!" << std::endl;
        }
    }
}

Controller::~Controller()
{
    if (m_pController)
    {
        SDL_GameControllerClose(m_pController);
    }
}

void Controller::ProcessInput()
{
    if (!m_pController) return;

    SDL_GameControllerUpdate();  

    std::unordered_set<int> allButtons;
    for (const auto& [button, _] : m_PressCommands)   allButtons.insert(button);
    for (const auto& [button, _] : m_HoldCommands)    allButtons.insert(button);
    for (const auto& [button, _] : m_ReleaseCommands) allButtons.insert(button);

    for (int button : allButtons)
    {
        bool isPressed = SDL_GameControllerGetButton(m_pController, static_cast<SDL_GameControllerButton>(button));
        bool wasPressed = m_PreviousButtonStates[button];

        if (isPressed && !wasPressed)
        {
            if (m_PressCommands.contains(button) && m_PressCommands[button])
                m_PressCommands[button]->Execute();
        }
        else if (isPressed && wasPressed)
        {
            if (m_HoldCommands.contains(button) && m_HoldCommands[button])
                m_HoldCommands[button]->Execute();
        }
        else if (!isPressed && wasPressed)
        {
            if (m_ReleaseCommands.contains(button) && m_ReleaseCommands[button])
                m_ReleaseCommands[button]->Execute();
        }

        m_PreviousButtonStates[button] = isPressed;
    }

}

void Controller::BindCommand(int button, std::unique_ptr<Command> pressCommand,
    std::unique_ptr<Command> holdCommand,
    std::unique_ptr<Command> releaseCommand)
{
    if (pressCommand)   m_PressCommands[button] = std::move(pressCommand);
    if (holdCommand)    m_HoldCommands[button] = std::move(holdCommand);
    if (releaseCommand) m_ReleaseCommands[button] = std::move(releaseCommand);
}

void Controller::UnbindCommand(int button)
{
    m_PressCommands.erase(button);
    m_HoldCommands.erase(button);
    m_ReleaseCommands.erase(button);
}

int Controller::GetIndex() const
{
    return m_Index;
}

int Controller::GetConnectedControllerCount()
{
    return SDL_NumJoysticks();
}
bool Controller::IsButtonPressed(SDL_GameControllerButton button) const
{
    if (m_pController)
    {
        return SDL_GameControllerGetButton(m_pController, button) != 0;
    }
    return false;
}

