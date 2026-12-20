// Audio Module created by Codex - sorry, I didn't feel like doing all that

#include "audio.h"
#include <3ds.h>
#include <cstdio>
#include <cstring>

namespace Audio
{
namespace
{
    constexpr int count = static_cast<int>(Track::Count);
    constexpr int musicChannel = static_cast<int>(Track::MenuMusic);
    constexpr int sampleRate = 32000;
    constexpr int blocks = 3;
    constexpr size_t blockBytes = 8192 * 4; // 8192 stereo frames
    const char* const paths[] = {
        "romfs:/audio/button_click.pcm", "romfs:/audio/row.pcm",
        "romfs:/audio/cast.pcm", "romfs:/audio/reel.pcm",
        "romfs:/audio/lose_fish.pcm", "romfs:/audio/menu_music.pcm",
        "romfs:/audio/main_music.pcm"
    };
    static_assert(sizeof(paths) / sizeof(*paths) == count, "Missing audio path");

    struct Asset
    {
        FILE* file = nullptr;
        size_t fileBytes = 0;
        void* samples = nullptr;
        ndspWaveBuf effect = {};
        float volume = 1.0f;
    };
    Asset assets[count];
    bool ready = false;
    int activeMusic = -1;
    bool looping = false;
    size_t remaining = 0;
    int nextBlock = 0;
    u8* stream = nullptr;
    ndspWaveBuf queue[blocks] = {};

    bool valid(int id) { return ready && id >= 0 && id < count; }

    void applyVolume(int id)
    {
        float mix[12] = {};
        mix[0] = mix[1] = assets[id].volume;
        ndspChnSetMix(id < musicChannel ? id : musicChannel, mix);
    }

    void stopMusic()
    {
        ndspChnWaveBufClear(musicChannel);
        activeMusic = -1;
        nextBlock = 0;
        remaining = 0;
        std::memset(queue, 0, sizeof(queue));
    }

    // Fill across the loop boundary so the last block needs no silent padding.
    bool fill(Asset& asset, ndspWaveBuf& wave, u8* data)
    {
        size_t used = 0;
        while (used < blockBytes)
        {
            if (!remaining)
            {
                if (!looping) break;
                if (std::fseek(asset.file, 0, SEEK_SET)) return false;
                remaining = asset.fileBytes;
            }
            size_t n = blockBytes - used;
            if (n > remaining) n = remaining;
            if (std::fread(data + used, 1, n, asset.file) != n) return false;
            used += n;
            remaining -= n;
        }
        wave.data_vaddr = data;
        wave.nsamples = used / 4;
        DSP_FlushDataCache(data, used);
        ndspChnWaveBufAdd(musicChannel, &wave);
        return true;
    }
}

bool init()
{
    if (ready) return true;
    if (R_FAILED(ndspInit())) return false;
    for (int i = 0; i <= musicChannel; ++i)
    {
        ndspChnReset(i);
        ndspChnSetRate(i, sampleRate);
        ndspChnSetInterp(i, NDSP_INTERP_LINEAR);
        ndspChnSetFormat(i, i == musicChannel ? NDSP_FORMAT_STEREO_PCM16
                                              : NDSP_FORMAT_MONO_PCM16);
    }
    ready = true;
    return true;
}

bool load(Track track)
{
    int id = static_cast<int>(track);
    if (!valid(id)) return false;
    Asset& asset = assets[id];
    if (asset.file || asset.samples) return true;

    FILE* file = std::fopen(paths[id], "rb");
    if (!file) return false;
    bool music = id >= musicChannel;
    long bytes = std::fseek(file, 0, SEEK_END) == 0 ? std::ftell(file) : -1;
    if (bytes <= 0 || bytes % (music ? 4 : 2) || std::fseek(file, 0, SEEK_SET))
    {
        std::fclose(file);
        return false;
    }
    if (music)
    {
        if (!stream) stream = static_cast<u8*>(linearAlloc(blocks * blockBytes));
        if (stream)
        {
            asset.file = file;
            asset.fileBytes = bytes;
            return true;
        }
        std::fclose(file);
        return false;
    }

    void* data = linearAlloc(bytes);
    bool ok = data && std::fread(data, 1, bytes, file) == static_cast<size_t>(bytes);
    std::fclose(file);
    if (!ok)
    {
        if (data) linearFree(data);
        return false;
    }
    DSP_FlushDataCache(data, bytes);
    asset.samples = data;
    asset.effect.data_vaddr = data;
    asset.effect.nsamples = bytes / 2;
    return true;
}

void stop(Track track)
{
    int id = static_cast<int>(track);
    if (!valid(id)) return;
    if (id < musicChannel) ndspChnWaveBufClear(id);
    else if (id == activeMusic) stopMusic();
}

void unload(Track track)
{
    int id = static_cast<int>(track);
    if (!valid(id)) return;
    stop(track);
    Asset& asset = assets[id];
    if (asset.file)
    {
        std::fclose(asset.file);
        asset.file = nullptr;
        for (int i = musicChannel; i < count; ++i)
            if (assets[i].file) return;
        linearFree(stream);
        stream = nullptr;
    }
    else if (asset.samples)
    {
        linearFree(asset.samples);
        asset.samples = nullptr;
        asset.effect = {};
    }
}

void shutdown()
{
    if (!ready) return;
    for (int i = 0; i < count; ++i) unload(static_cast<Track>(i));
    ndspExit();
    ready = false;
}

void setVolume(Track track, float volume)
{
    int id = static_cast<int>(track);
    if (!valid(id)) return;
    assets[id].volume = volume > 0 ? (volume < 1 ? volume : 1) : 0;
    if (id < musicChannel || id == activeMusic) applyVolume(id);
}

bool play(Track track)
{
    return play(track, static_cast<int>(track) >= musicChannel);
}

bool play(Track track, bool loop)
{
    int id = static_cast<int>(track);
    if (!valid(id)) return false;
    Asset& asset = assets[id];
    if (id < musicChannel)
    {
        if (!asset.samples) return false;
        stop(track);
        applyVolume(id);
        asset.effect.looping = loop;
        ndspChnWaveBufAdd(id, &asset.effect);
        return true;
    }
    if (!asset.file || std::fseek(asset.file, 0, SEEK_SET)) return false;
    stopMusic();
    activeMusic = id;
    looping = loop;
    remaining = asset.fileBytes;
    applyVolume(id);
    return update();
}

bool update()
{
    if (activeMusic < 0) return true;
    // Refill in playback order even if several blocks finished between calls.
    for (int i = 0; i < blocks && (remaining || looping); ++i)
    {
        ndspWaveBuf& wave = queue[nextBlock];
        if (wave.status != NDSP_WBUF_FREE && wave.status != NDSP_WBUF_DONE) break;
        if (!fill(assets[activeMusic], wave, stream + nextBlock * blockBytes))
        {
            stopMusic();
            return false;
        }
        nextBlock = (nextBlock + 1) % blocks;
    }
    return true;
}
}
