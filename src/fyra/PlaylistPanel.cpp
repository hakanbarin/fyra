#include "fyra/PlaylistPanel.hpp"

namespace fyra
{

PlaylistPanel::PlaylistPanel() = default;

bool PlaylistPanel::AddTrack(const AudioTrack& track)
{
    if (tracks_.size() >= kMaxTrackCount)
        return false;
    tracks_.push_back(track);
    return true;
}

void PlaylistPanel::ClearTracks()
{
    tracks_.clear();
    selected_index_ = -1;
    load_state_     = LoadState::Idle;
    load_error_.clear();
}

bool PlaylistPanel::HasSelectedTrack() const
{
    return selected_index_ >= 0 && selected_index_ < static_cast<int>(tracks_.size());
}

const AudioTrack* PlaylistPanel::GetSelectedTrack() const
{
    if (!HasSelectedTrack())
        return nullptr;
    return &tracks_[selected_index_];
}

void PlaylistPanel::SetOnTrackLoad(std::function<bool(const AudioTrack&)> callback)
{
    on_track_load_ = std::move(callback);
}

void PlaylistPanel::SetLoadError(const std::string& message)
{
    load_error_ = message;
    load_state_ = LoadState::Failed;
}

void PlaylistPanel::Draw()
{
    ImGui::TextUnformatted("CALMA LISTESI");
    ImGui::Spacing();

    // 0.0f genislik = mevcut pencere genisligini doldur
    if (ImGui::BeginChild("##track_list", ImVec2(0.0f, 300.0f), ImGuiChildFlags_Borders))
    {
        for (int i = 0; i < static_cast<int>(tracks_.size()); ++i)
        {
            DrawTrackRow(tracks_[i], i);

            if (i < static_cast<int>(tracks_.size()) - 1)
                ImGui::Separator();
        }
    }
    ImGui::EndChild();

    ImGui::Spacing();
    DrawLoadButton();
}

void PlaylistPanel::DrawTrackRow(const AudioTrack& track, int index)
{
    const bool  is_selected = (index == selected_index_);
    const float line_h      = ImGui::GetTextLineHeightWithSpacing();
    const float row_h       = line_h * 2.0f;

    ImGui::PushID(index);

    // Pozisyonu Selectable'dan ÖNCE al — GetItemRectMin() yerine bu daha güvenilir
    ImVec2 pos = ImGui::GetCursorScreenPos();

    if (ImGui::Selectable("##row", is_selected, ImGuiSelectableFlags_None, ImVec2(0.0f, row_h)))
    {
        selected_index_ = index;
        load_state_     = LoadState::Idle;
        load_error_.clear();
    }

    // Metni draw list ile Selectable'ın üstüne çiz
    ImDrawList* dl    = ImGui::GetWindowDrawList();
    const float pad_x = ImGui::GetStyle().ItemInnerSpacing.x;
    const float pad_y = ImGui::GetStyle().ItemInnerSpacing.y;

    dl->AddText(ImVec2(pos.x + pad_x, pos.y + pad_y),
                ImGui::GetColorU32(ImGuiCol_Text),
                track.title.c_str());
    dl->AddText(ImVec2(pos.x + pad_x, pos.y + pad_y + line_h),
                ImGui::GetColorU32(ImGuiCol_TextDisabled),
                track.duration.c_str());

    ImGui::PopID();
}

void PlaylistPanel::DrawLoadButton()
{
    const bool can_load = HasSelectedTrack();

    if (!can_load)
    {
        ImGui::BeginDisabled();
        ImGui::Button("PARCA YUKLE");
        ImGui::EndDisabled();

        if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
            ImGui::SetTooltip("Once listeden bir parca secin.");
        return;
    }

    if (ImGui::Button("PARCA YUKLE"))
    {
        if (on_track_load_)
        {
            const bool ok = on_track_load_(tracks_[selected_index_]);
            load_state_   = ok ? LoadState::Success : LoadState::Failed;
            if (ok)
                load_error_.clear();
        }
    }

    if (load_state_ == LoadState::Success)
    {
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(0.2f, 0.85f, 0.2f, 1.0f), "Yuklendi.");
    }
    else if (load_state_ == LoadState::Failed)
    {
        ImGui::SameLine();
        const char* msg = load_error_.empty() ? "Yuklenemedi!" : load_error_.c_str();
        ImGui::TextColored(ImVec4(0.9f, 0.2f, 0.2f, 1.0f), "%s", msg);
    }
}

} // namespace fyra
