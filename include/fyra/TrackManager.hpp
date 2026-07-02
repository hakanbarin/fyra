#pragma once

#include "fyra/AudioTrack.hpp"
#include <string>

namespace fyra
{

class TrackManager
{
public:
    enum class LoadResult { FileNotFound, Success, ParseError };

    // Verilen parçayı yükler. Başarısızsa GetLastError() ile detay alınabilir.
    LoadResult Load(const AudioTrack& track);

    bool                HasActiveTrack() const;
    const AudioTrack*   GetActiveTrack() const;
    void                ClearActiveTrack();

    const std::string& GetLastError() const;

private:
    bool        has_active_track_ = false;
    AudioTrack  active_track_;
    std::string last_error_;
};

} // namespace fyra
