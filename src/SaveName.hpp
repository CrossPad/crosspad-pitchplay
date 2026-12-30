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

} // namespace pitchplay
