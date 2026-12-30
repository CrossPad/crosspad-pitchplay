// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "crosspad/kit/KitPathUtils.hpp"
#include "crosspad/platform/IFileSystem.hpp"

#include <string>

namespace pitchplay {

/// Saving the instrument opened from @p open ("" for one with no file) as
/// @p path would replace another one. A card that does not answer for the
/// file counts as having it. Both paths are logical.
inline bool name_taken(const std::string& path, const std::string& open)
{
    return path != open &&
           crosspad::getFileSystem().stat(crosspad::kitFsPath(path).c_str(), nullptr) != crosspad::FsStat::Missing;
}

/// SAVE under another instrument's name: refused once, and the same name given
/// again is the player's yes. The yes is for the question just asked: whatever
/// ends it -- CANCEL, back, another instrument, leaving the app -- calls forget().
class SaveQuestion {
public:
    /// True when the player has to be asked before @p path is written.
    bool ask(const std::string& path, const std::string& open)
    {
        const bool yes = !asked_.empty() && asked_ == path;
        asked_.clear();
        if (yes || !name_taken(path, open)) return false;
        asked_ = path;
        return true;
    }
    void forget() { asked_.clear(); }

private:
    std::string asked_;
};

} // namespace pitchplay
