#pragma once

#include <filesystem>

// Where UndoRTS keeps what it writes (settings, saves, the server's files):
// never inside an RTS installation.
// (program_directory(): installation.hpp.)
namespace undorts::core {

// %LOCALAPPDATA%\UndoRTS, or $XDG_DATA_HOME/UndoRTS (~/.local/share/UndoRTS);
// empty when the system gives none.
[[nodiscard]] std::filesystem::path per_user_directory();
// Next to the program when a portable.txt is there, else the per-user
// folder (made when missing), else the program's folder.
[[nodiscard]] std::filesystem::path find_user_data_directory();

} // namespace undorts::core
