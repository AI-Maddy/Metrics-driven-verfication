#pragma once
#include <string>
#include <vector>

// Facade pattern — provides a simplified interface to a complex subsystem.
// Teaches: subsystem hiding, coupling reduction, unified entry point.

// Subsystem classes (complex internal APIs)
class VideoDecoder {
public:
    bool decode(const std::string& file) {
        lastFile_ = file;
        return !file.empty();
    }
    const std::string& lastFile() const { return lastFile_; }
private:
    std::string lastFile_;
};

class AudioDecoder {
public:
    bool decode(const std::string& file) {
        lastFile_ = file;
        return !file.empty();
    }
    const std::string& lastFile() const { return lastFile_; }
private:
    std::string lastFile_;
};

class DisplayRenderer {
public:
    void render() { rendered_ = true; }
    bool wasRendered() const { return rendered_; }
private:
    bool rendered_ = false;
};

// Facade — single call to play a media file
class MediaPlayer {
    VideoDecoder video_;
    AudioDecoder audio_;
    DisplayRenderer display_;
public:
    bool play(const std::string& file) {
        if (!video_.decode(file)) return false;
        if (!audio_.decode(file)) return false;
        display_.render();
        return true;
    }

    // Expose subsystem state for testing
    const VideoDecoder& videoDecoder() const { return video_; }
    const AudioDecoder& audioDecoder() const { return audio_; }
    const DisplayRenderer& renderer() const { return display_; }
};
