#include <unordered_map>
#include <string>
#include <SDL.h>
#include <iostream>
#include <thread>
#include <chrono>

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

    void play(const sound_id id, const float volume) override
    {
        auto it = soundBuffers.find(id);
        if (it == soundBuffers.end()) return;

        auto& sound = it->second;
        sound.buffer = sound.originalBuffer;  // Reset buffer to the start of the sound
        sound.length = sound.originalLength;  // Reset length to the original length

        currentSound = &sound;

        // Start or resume playback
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
    SoundData* currentSound = nullptr;

    static void audioCallback(void* userdata, Uint8* stream, int len)
    {
        auto* system = static_cast<sdl_sound_system*>(userdata);

        if (!system->currentSound || system->currentSound->length == 0) {
            SDL_PauseAudioDevice(system->audioDevice, 1);
            return;
        }

        int toCopy = std::min(len, static_cast<int>(system->currentSound->length));
        SDL_memcpy(stream, system->currentSound->buffer, toCopy);

        system->currentSound->buffer += toCopy;
        system->currentSound->length -= toCopy;
    }
};