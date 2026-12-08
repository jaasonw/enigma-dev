#include "Platforms/General/POSIX/POSIXprogdir.h"
#include <mach-o/dyld.h>
#include <climits>
#include <cstdlib>
#include <string>

namespace enigma {

  void initialize_program_directory() {
    uint32_t size = 0;
    _NSGetExecutablePath(nullptr, &size);
    std::string raw(size, '\0');
    if (_NSGetExecutablePath(raw.data(), &size) == 0) {
      char *resolved = realpath(raw.c_str(), nullptr);
      enigma_user::program_directory = resolved ? enigma_user::filename_path(resolved) : "";
      free(resolved);
    }
  }

} // namespace enigma
