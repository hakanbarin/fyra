#include "fyra/TrackManager.hpp"
#include <cstdio>

// Dosya varlığını kontrol etmek için platform-bağımsız yardımcı
static bool file_exists(const std::string& path)
{
    FILE* f = fopen(path.c_str(), "r");
    if (f) { fclose(f); return true; }
    return false;
}

namespace fyra
{

TrackManager::LoadResult TrackManager::Load(const AudioTrack& track)
{
    last_error_.clear();

    if (track.path.empty() || !file_exists(track.path))
    {
        last_error_ = "Dosya bulunamadi: " + track.path;
        has_active_track_ = false;
        return LoadResult::FileNotFound;
    }

    // TODO: Buraya gerçek parse (WAV/FLAC başlık çözümleme vb.) eklenecek.
    // Şimdilik dosya varsa yükleme başarılı sayılıyor.

    active_track_     = track;
    has_active_track_ = true;
    return LoadResult::Success;
}

bool TrackManager::HasActiveTrack() const
{
    return has_active_track_;
}

const AudioTrack* TrackManager::GetActiveTrack() const
{
    if (!has_active_track_)
        return nullptr;
    return &active_track_;
}

void TrackManager::ClearActiveTrack()
{
    has_active_track_ = false;
    active_track_     = {};
    last_error_.clear();
}

const std::string& TrackManager::GetLastError() const
{
    return last_error_;
}

} // namespace fyra
