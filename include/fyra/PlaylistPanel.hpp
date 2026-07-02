#pragma once

#include "imgui.h"
#include "fyra/AudioTrack.hpp"
#include <functional>
#include <string>
#include <vector>

namespace fyra
{

enum class LoadState { Idle, Success, Failed };

class PlaylistPanel
{
public:
    PlaylistPanel();

    void Draw();

    bool AddTrack(const AudioTrack& track);
    void ClearTracks();

    bool              HasSelectedTrack() const;
    const AudioTrack* GetSelectedTrack() const;

    // Callback true dönerse başarılı, false dönerse başarısız kabul edilir.
    void SetOnTrackLoad(std::function<bool(const AudioTrack&)> callback);

    // Yükleme başarısız olduğunda gösterilecek mesajı dışarıdan set etmek için.
    void SetLoadError(const std::string& message);

private:
    void DrawTrackRow(const AudioTrack& track, int index);
    void DrawLoadButton();

private:
    std::vector<AudioTrack>                 tracks_;
    int                                     selected_index_ = -1;
    std::function<bool(const AudioTrack&)>  on_track_load_;

    LoadState   load_state_  = LoadState::Idle;
    std::string load_error_;

    static constexpr std::size_t kMaxTrackCount = 100;
};

} // namespace fyra
