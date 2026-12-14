// ARM64 Linux headless boot verifier for Bloody Roar: Extreme (USA) (XDK 5233)
#include <chrono>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <dlfcn.h>
#include <execinfo.h>
#include <filesystem>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#include "app/app.h"
#include "core/config.h"
#include "core/log.h"
#include "core/logger.h"
#include "image_symbols.h"
#include "input/pad_hub.h"
#include "kernel/disc.h"
#include "kernel/kernel.h"

namespace br::pad {
bool IsOverlayActive() { return false; }
}

static void CrashHandler(int sig, siginfo_t* info, void*) {
    uintptr_t fault = reinterpret_cast<uintptr_t>(info ? info->si_addr : nullptr);
    uintptr_t guest_base = reinterpret_cast<uintptr_t>(kernel::g_base);
    std::fprintf(stderr, "\n=== CRASH sig=%d fault=%p guest_va=0x%08llX ===\n",
                 sig, info ? info->si_addr : nullptr,
                 (unsigned long long)(fault - guest_base));
    void* bt[48];
    int n = backtrace(bt, 48);
    for (int i = 0; i < n; ++i) {
        Dl_info dl{};
        if (dladdr(bt[i], &dl) && dl.dli_sname) {
            std::fprintf(stderr, "  #%02d %p %s + 0x%lx\n", i, bt[i], dl.dli_sname,
                         (unsigned long)((uintptr_t)bt[i] - (uintptr_t)dl.dli_saddr));
        } else {
            std::fprintf(stderr, "  #%02d %p\n", i, bt[i]);
        }
    }
    std::fflush(stderr);
    logx::Flush();
    std::_Exit(128 + sig);
}

int main(int argc, char** argv) {
    struct sigaction sa{};
    sa.sa_sigaction = CrashHandler;
    sa.sa_flags = SA_SIGINFO;
    sigaction(SIGSEGV, &sa, nullptr);
    sigaction(SIGBUS, &sa, nullptr);
    sigaction(SIGABRT, &sa, nullptr);
    sigaction(SIGILL, &sa, nullptr);
    sigaction(SIGFPE, &sa, nullptr);
    std::string iso_path = argc > 1 ? argv[1] : "/storage/emulated/0/NBAS3/NBA Street V3.iso";
    int run_secs = argc > 2 ? std::atoi(argv[2]) : 6;
    std::filesystem::path proj_dir = std::filesystem::path(iso_path).parent_path();

    br::logger::Initialize(proj_dir);
    br::logger::SetVerbose(true);
    br::config::SetConfigDir(proj_dir / "config");
    br::config::Load();

    LOGI("headless: mounting ISO %s", iso_path.c_str());
    auto disc = std::make_unique<kernel::Disc>();
    std::string err;
    if (!disc->Open(iso_path, err)) {
        LOGE("headless: failed to open ISO: %s", err.c_str());
        return 1;
    }
    std::vector<uint8_t> xbe;
    if (!disc->Load(IMAGE_XBE, xbe)) {
        LOGE("headless: failed to read %s from ISO", IMAGE_XBE);
        return 1;
    }
    LOGI("headless: loaded %s (%zu bytes) from ISO", IMAGE_XBE, xbe.size());
    kernel::MountDisc(std::move(disc));

    if (app::kGame.init) app::kGame.init();
    std::filesystem::path hdd = proj_dir / "hdd";
    std::error_code ec;
    std::filesystem::create_directories(hdd, ec);

    if (!kernel::Boot(std::move(xbe), IMAGE_XBE, proj_dir.string(), hdd.string())) {
        LOGE("headless: kernel::Boot failed");
        return 1;
    }

    for (int i = 0; i < run_secs; ++i) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        logx::Flush();
    }
    LOGI("headless: survived %d seconds cleanly!", run_secs);
    logx::Flush();
    std::_Exit(0);
}
