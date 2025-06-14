#pragma once
#include <unordered_map>
#include <string>
#include <SDL.h>
#include <iostream>
#include <vector>
#include <mutex>
#include <memory>
#include <algorithm> // for std::clamp

class sdl_sound_system final : public SoundSystem
{
public:
    sdl_sound_system()
    {
        if (SDL_Init(SDL_INIT_AUDIO) < 0) {
            std::cerr << "SDL_Init failed! SDL_Error: " << SDL_GetError() << std::endl;
            return;
        }

        SDL_AudioSpec desiredSpec{};
        desiredSpec.freq = 44100;
        desiredSpec.format = AUDIO_S16SYS;
        desiredSpec.channels = 2;
        desiredSpec.samples = 2048;
        desiredSpec.callback = audioCallback;
        desiredSpec.userdata = this;

        audioDevice = SDL_OpenAudioDevice(nullptr, 0, &desiredSpec, &obtainedSpec, 0);
        if (audioDevice == 0) {
            std::cerr << "SDL_OpenAudioDevice failed! SDL_Error: " << SDL_GetError() << std::endl;
            SDL_Quit();
            return;
        }
    }

    ~sdl_sound_system() override
    {
        if (audioDevice != 0) {
            SDL_PauseAudioDevice(audioDevice, 1); // Pause audio playback
            SDL_Delay(10); // Give audio thread time to stop
        }

        {
            std::lock_guard lock(soundMutex);
            activeSounds.clear();  // Stop all playing sounds
        }

        for (auto& [id, data] : soundBuffers) {
            if (data.originalBuffer) {
                SDL_FreeWAV(data.originalBuffer);
                data.originalBuffer = nullptr;
            }
        }
        soundBuffers.clear();

        if (audioDevice != 0) {
            SDL_CloseAudioDevice(audioDevice);
            audioDevice = 0;
        }

        SDL_Quit();
    }

    void addSound(const sound_id id, const std::string& filePath) override
    {
        if (soundBuffers.contains(id)) return;

        SoundData data{};
        if (SDL_LoadWAV(filePath.c_str(), &wavSpec, &data.originalBuffer, &data.length) == nullptr) {
            std::cerr << "Failed to load sound " << filePath << ": " << SDL_GetError() << std::endl;
            return;
        }
        data.originalLength = data.length;
        soundBuffers[id] = std::move(data);
    }

    void play(const sound_id id, const float volume, bool loop) override
    {
        if (_isMuted) return;

        auto it = soundBuffers.find(id);
        if (it == soundBuffers.end()) return;

        const SoundData& sound = it->second;
        if (!sound.originalBuffer || sound.originalLength == 0) return;

        std::vector<Uint8> bufferCopy(sound.originalLength);
        std::copy(sound.originalBuffer, sound.originalBuffer + sound.originalLength, bufferCopy.begin());
        auto sharedBuffer = std::make_shared<std::vector<Uint8>>(std::move(bufferCopy));

        {
            std::lock_guard lock(soundMutex);
            activeSounds.emplace_back(PlayingSound{
                sharedBuffer,
                0,
                sound.originalLength,
                volume,
                loop
                });
        }

        SDL_PauseAudioDevice(audioDevice, 0);
    }


    void toggleMute() override
    {
        _isMuted = !_isMuted;
        std::cout << (_isMuted ? "Sound muted\n" : "Sound unmuted\n");
    }

    bool isMuted() const override
    {
        return _isMuted;
    }

private:
    struct SoundData {
        Uint8* originalBuffer = nullptr;
        Uint32 length = 0;
        Uint32 originalLength = 0;
    };

    struct PlayingSound {
        std::shared_ptr<std::vector<Uint8>> buffer;
        Uint32 position = 0;
        Uint32 length = 0;
        float volume = 1.0f;
        bool loop = false;
    };

    SDL_AudioDeviceID audioDevice = 0;
    SDL_AudioSpec obtainedSpec{};
    SDL_AudioSpec wavSpec{};
    std::unordered_map<sound_id, SoundData> soundBuffers;
    std::vector<PlayingSound> activeSounds;
    std::mutex soundMutex;
    bool _isMuted = false;

    static void audioCallback(void* userdata, Uint8* stream, int len)
    {
        auto* system = static_cast<sdl_sound_system*>(userdata);

        SDL_memset(stream, 0, len);

        std::lock_guard lock(system->soundMutex);

        if (system->_isMuted) {
            // Don't mix any sounds if muted
            return;
        }

        for (auto it = system->activeSounds.begin(); it != system->activeSounds.end();) {
            PlayingSound& sound = *it;

            int bytesLeft = static_cast<int>(sound.length - sound.position);
            int toCopy = std::min(len, bytesLeft);

            // Mix sound data with volume control (assuming stereo 16-bit audio)
            for (int i = 0; i < toCopy; i += 4) // 4 bytes per sample frame (2 channels x 16-bit)
            {
                Sint16* srcLeft = reinterpret_cast<Sint16*>(sound.buffer->data() + sound.position + i);
                Sint16* srcRight = reinterpret_cast<Sint16*>(sound.buffer->data() + sound.position + i + 2);
                Sint16* dstLeft = reinterpret_cast<Sint16*>(stream + i);
                Sint16* dstRight = reinterpret_cast<Sint16*>(stream + i + 2);

                Sint32 mixedLeft = *dstLeft + static_cast<Sint16>((*srcLeft) * sound.volume);
                Sint32 mixedRight = *dstRight + static_cast<Sint16>((*srcRight) * sound.volume);

                *dstLeft = static_cast<Sint16>(std::clamp(mixedLeft, static_cast<Sint32>(INT16_MIN), static_cast<Sint32>(INT16_MAX)));
                *dstRight = static_cast<Sint16>(std::clamp(mixedRight, static_cast<Sint32>(INT16_MIN), static_cast<Sint32>(INT16_MAX)));
            }

            sound.position += toCopy;

            if (sound.position >= sound.length) {
                if (sound.loop) {
                    sound.position = 0; // Loop playback
                    ++it;
                }
                else {
                    it = system->activeSounds.erase(it); // Remove finished sound
                }
            }
            else {
                ++it;
            }
        }

        if (system->activeSounds.empty()) {
            SDL_PauseAudioDevice(system->audioDevice, 1); // Pause device if no sounds playing
        }
    }
};
