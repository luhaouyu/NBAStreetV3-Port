#pragma once
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace br::storage {

inline constexpr const char* kExpectedSha1 = "d7676ac8f729c056d5b24dfda3a42aec103599f1";

struct ResolvedPaths {
    std::filesystem::path project_dir;     // e.g. /storage/emulated/0/NBAS3
    std::filesystem::path internal_dir;    // app files dir fallback
    std::filesystem::path hdd_dir;         // <project_dir>/hdd
    std::filesystem::path config_dir;      // <project_dir>/config
    std::filesystem::path shader_cache;    // <internal_dir>/shader_cache
    std::string custom_iso_path;           // optional SAF /proc/self/fd/N or explicit ISO path
};

void Configure(const std::string& project_dir, const std::string& internal_dir, const std::string& custom_iso);
const ResolvedPaths& Paths();
void SetCustomIso(const std::string& custom_iso);

// Locates & mounts NBA Street V3 ISO (without copying) and extracts default.xbe into memory.
bool MountAndLoadXbe(std::vector<uint8_t>& out_xbe, std::string& out_error);
std::string ActiveIsoPath();

}  // namespace br::storage
