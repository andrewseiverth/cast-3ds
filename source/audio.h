// Audio Module created by Codex - sorry, I didn't feel like doing all that

#pragma once

// Call from the game thread after romfsInit(). This module owns NDSP channels 0-5.
// romfs/audio/*.pcm: headerless signed 16-bit little-endian PCM at 32000 Hz.
// Effects are mono. Music is interleaved stereo (left, right).
namespace Audio
{
    enum class Track
    {
        ButtonClick, Row, Cast, Reel, LoseFish,
        MenuMusic, MainMusic,
        Count
    };

    bool init();
    void shutdown(); // Unloads all tracks. Call before romfsExit().

    // Load before playing. Music keeps an open file, effects stay in RAM.
    bool load(Track track);
    void unload(Track track); // Also stops this track.

    // Restarts the track. Music loops by default and replaces any other music.
    // Different effects can overlap. Use play(track, true) for a looping effect.
    bool play(Track track);
    bool play(Track track, bool loop);
    void stop(Track track);
    void setVolume(Track track, float volume); // 0.0 to 1.0

    // Call once per frame, including in menus and input waits.
    // Returns false on a music stream error. Idle is a success.
    bool update();
}
