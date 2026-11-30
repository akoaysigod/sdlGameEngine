#pragma once

#include <SDL3_mixer/SDL_mixer.h>

#include <memory>
#include <string>

namespace ge {
  class Mixer;

  // Loaded sound data. One Audio can be shared by any number of Tracks playing at once.
  class Audio {
  public:
    enum class Load {
      // Fully decoded up front; suits short sounds that replay often.
      Decode,
      // Decoded from disk while playing; suits long music.
      Stream,
    };

    explicit Audio(std::shared_ptr<MIX_Audio> audio);

    // Returns nullptr if the file can't be loaded (the reason is printed); check before using.
    static std::shared_ptr<Audio> init(const std::shared_ptr<Mixer> &mixer,
                                       const std::string &path,
                                       Load load = Load::Decode);

    // A generated sine wave, handy as a placeholder sound. amplitude is 0.0 to 1.0;
    // ms < 0 plays forever.
    static std::shared_ptr<Audio> sine(const std::shared_ptr<Mixer> &mixer,
                                       int hz,
                                       float amplitude,
                                       Sint64 ms);

    // -1 if the length is unknown or infinite.
    Sint64 getDurationMs() const;

    // From the file's metadata tags; empty if not present.
    std::string getTitle() const;
    std::string getArtist() const;
    std::string getAlbum() const;

    MIX_Audio* getCPtr() const;

  private:
    std::shared_ptr<MIX_Audio> audio;

    std::string getMetadata(const char *property) const;
  };
}
