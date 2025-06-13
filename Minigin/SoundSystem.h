#pragma once
#include <memory>
#include <iostream>

using sound_id = unsigned short;

class SoundSystem
{
public:
    virtual ~SoundSystem() = default;
    virtual void play(const sound_id id, const float volume, bool loop = false) = 0;
    virtual void addSound(const sound_id id, const std::string& filePath) = 0;

    virtual void toggleMute() = 0;
    virtual bool isMuted() const = 0;
};

class null_sound_system final : public SoundSystem
{
public:
    void play(const sound_id , const float , bool ) override {  }

    void addSound(const sound_id, const std::string&) override {}

    void toggleMute() override {}
    bool isMuted() const override { return false; }
};


class service_locator final
{
    inline static std::unique_ptr<SoundSystem> _ss_instance = std::make_unique<null_sound_system>();

public:
    static SoundSystem& get_sound_system()
    {
        if (!_ss_instance)
            _ss_instance = std::make_unique<null_sound_system>();
        return *_ss_instance;
    }


    static void register_sound_system(std::unique_ptr<SoundSystem>&& ss)
    {
        if (!ss)
            _ss_instance = std::make_unique<null_sound_system>();
        else
            _ss_instance = std::move(ss);
    }
};
