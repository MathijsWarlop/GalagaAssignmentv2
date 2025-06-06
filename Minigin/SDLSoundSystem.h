#pragma once
#include <unordered_map>
#include <string>
#include <SDL.h>
#include <iostream>
#include <thread>
#include <chrono>
#include <mutex>

class sdl_sound_system final : public SoundSystem
{
public:
    sdl_sound_system()
    {
        if (SDL_Init(SDL_INIT_AUDIO) < 0) {
            std::cerr << "SDL_Init failed! SDL_Error: " << SDL_GetError() << std::endl;
        }

        SDL_AudioSpec desiredSpec;
        desiredSpec.freq = 44100;
        desiredSpec.format = AUDIO_S16SYS;
        desiredSpec.channels = 2;
        desiredSpec.samples = 2048;
        desiredSpec.callback = audioCallback;
        desiredSpec.userdata = this;

        audioDevice = SDL_OpenAudioDevice(NULL, 0, &desiredSpec, &obtainedSpec, 0);
        if (audioDevice == 0) {
            std::cerr << "SDL_OpenAudioDevice failed! SDL_Error: " << SDL_GetError() << std::endl;
        }
    }

    ~sdl_sound_system() override
    {
        for (auto& [id, data] : soundBuffers) {
            SDL_FreeWAV(data.originalBuffer); // Free the original buffer
        }
        SDL_CloseAudioDevice(audioDevice);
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

        data.buffer = data.originalBuffer;
        data.originalLength = data.length;  // Save the original length
        soundBuffers[id] = data;
    }

    float currentVolume = 1.0f; // Add this to the class

    void play(const sound_id id, const float volume) override
    {
        if (_isMuted) return; // NEW: respect mute

        auto it = soundBuffers.find(id);
        if (it == soundBuffers.end()) return;

        auto& sound = it->second;

        Uint8* clonedBuffer = new Uint8[sound.originalLength];
        std::memcpy(clonedBuffer, sound.originalBuffer, sound.originalLength);

        activeSounds.push_back(PlayingSound{
            clonedBuffer,
            sound.originalLength,
            volume
            });

        SDL_PauseAudioDevice(audioDevice, 0);
    }




    void checkIfPlaying()
    {
        while (true)
        {
            // Check the audio device's playback state
            if (SDL_GetAudioDeviceStatus(audioDevice) != SDL_AUDIO_PLAYING)
            {
                // If not playing, break the loop
                break;
            }

            // Wait for some time before checking again
            SDL_Delay(100);  // Check every 100ms
        }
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
    SDL_AudioDeviceID audioDevice;
    SDL_AudioSpec obtainedSpec, wavSpec;

    struct SoundData {
        Uint8* originalBuffer = nullptr;
        Uint8* buffer = nullptr;
        Uint32 length = 0;
        Uint32 originalLength = 0;
    };

    std::unordered_map<sound_id, SoundData> soundBuffers;
    
    struct PlayingSound {
        Uint8* buffer;
        Uint32 length;
        float volume;
    };

    std::vector<PlayingSound> activeSounds;
    std::mutex soundMutex;

    bool _isMuted = false; 

    static void audioCallback(void* userdata, Uint8* stream, int len)
    {
        auto* system = static_cast<sdl_sound_system*>(userdata);
        SDL_memset(stream, 0, len);

        //std::lock_guard lock(system->soundMutex);

        for (auto it = system->activeSounds.begin(); it != system->activeSounds.end(); ) {
            auto& sound = *it;
            int toCopy = std::min(len, static_cast<int>(sound.length));

            for (int i = 0; i < toCopy; i += 4) // 4 bytes = 2 samples (L + R)
            {
                Sint16* srcSampleLeft = (Sint16*)(sound.buffer + i);
                Sint16* srcSampleRight = (Sint16*)(sound.buffer + i + 2);

                Sint16* dstSampleLeft = (Sint16*)(stream + i);
                Sint16* dstSampleRight = (Sint16*)(stream + i + 2);

                // Apply volume and mix left channel
                Sint32 mixedLeft = *dstSampleLeft + static_cast<Sint16>((*srcSampleLeft) * sound.volume);
                if (mixedLeft > INT16_MAX) mixedLeft = INT16_MAX;
                if (mixedLeft < INT16_MIN) mixedLeft = INT16_MIN;
                *dstSampleLeft = static_cast<Sint16>(mixedLeft);

                // Apply volume and mix right channel
                Sint32 mixedRight = *dstSampleRight + static_cast<Sint16>((*srcSampleRight) * sound.volume);
                if (mixedRight > INT16_MAX) mixedRight = INT16_MAX;
                if (mixedRight < INT16_MIN) mixedRight = INT16_MIN;
                *dstSampleRight = static_cast<Sint16>(mixedRight);
            }


            sound.buffer += toCopy;
            sound.length -= toCopy;

            if (sound.length == 0)
                it = system->activeSounds.erase(it);
            else
                ++it;
        }

        if (system->activeSounds.empty()) {
            SDL_PauseAudioDevice(system->audioDevice, 1);
        }
    }


};