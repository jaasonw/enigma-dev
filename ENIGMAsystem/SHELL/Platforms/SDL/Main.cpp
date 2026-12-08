#include "Platforms/General/PFmain.h"

#include <SDL2/SDL.h> //sdl does a #define main SDL_main...
#include <cstdlib>
#include <string>
#ifdef _WIN32
#include <windows.h>
#include "Universal_System/estring.h"
#endif

namespace enigma {
    void initialize_directory_globals() {
    #ifdef __ANDROID__ //FIXME: this is wrong path but better to set it somewhere I guess
      enigma_user::working_directory = SDL_AndroidGetInternalStoragePath();
      enigma_user::program_directory = enigma_user::working_directory;
    #else
      char *base = SDL_GetBasePath();
      if (base) {
        enigma_user::working_directory = base;
        enigma_user::program_directory = base;
        SDL_free(base);
      }
    #endif
    #if defined(_WIN32)
      WCHAR buffer[MAX_PATH];
      if (GetTempPathW(MAX_PATH, buffer)) // result always ends in a backslash
        enigma_user::temp_directory = shorten(buffer);
    #elif !defined(__ANDROID__) // Android has no /tmp; leave it unset
      const char *tmp = getenv("TMPDIR");
      enigma_user::temp_directory = tmp ? std::string(tmp) : "/tmp/";
      if (!enigma_user::temp_directory.empty() && enigma_user::temp_directory.back() != '/')
        enigma_user::temp_directory += '/';
    #endif
    }
}

int main(int argc, char** argv) {
  return enigma::enigma_main(argc, argv);
}
