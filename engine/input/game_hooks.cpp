// NBA Street V3 (USA) game descriptor and runtime stability hooks.
#include <chrono>
#include <cmath>
#include <cstring>
#include <thread>

#include "app/app.h"
#include "core/config.h"
#include "core/input.h"
#include "core/log.h"
#include "cpu/x86_ops.h"
#include "input/pad_hub.h"

namespace app {

uint32_t ConsoleLanguage() {
    return br::config::Current().console_language;
}

const GameInfo kGame = {
    L"NBA Street V3",
    L"NBA Street V3",
    L"NBAStreetV3",
    "nbastreetv3",
    "settings.toml",
    L"",
    L"Place NBA Street V3.iso in /storage/emulated/0/NBAS3/",
    {{"default.xbe", "NBAStreetV3"}},
    {},
    nullptr,  // load
    nullptr,  // save
    []() {
        br::config::Load();
        LOGI("game: NBA Street V3 (USA) initialized [lang=%u, scale=%u%%, fps=%u]",
             br::config::Current().console_language,
             br::config::Current().render_scale,
             br::config::Current().fps_limit);
    },
    nullptr,  // loaded
    nullptr,  // window
    nullptr,  // message
    nullptr,  // ui (handled natively in Android Black & Red UI)
    [](int /*port*/, input::Pad& pad) {
        if (br::pad::IsOverlayActive()) {
            // Mute game input while console overlay menu is open
            pad.buttons = 0;
            for (auto& a : pad.analog) a = 0;
            pad.lx = pad.ly = pad.rx = pad.ry = 0;
        }
    },
    [](int /*port*/, uint16_t& left, uint16_t& right) {
        if (!br::config::Current().gamepad_rumble) {
            left = right = 0;
        }
    },
};

}  // namespace app

// ---------------------------------------------------------------------------
// NBA Street V3 (USA, Title ID 0x45410058) targeted stability overrides
// ---------------------------------------------------------------------------

// 1. CRT fmod(double, double) at 0x00301F88:
//    The x86 CRT transcendental dispatcher uses a computed jump table that can clobber
//    callee-saved ebx under static recompilation; replace natively (cdecl, result in ST0).
X86_FUNC(sub_00301F88) {
    double a = X86_MEMF64(ctx.esp + 4u);
    double b = X86_MEMF64(ctx.esp + 12u);
    x87_push(ctx, std::fmod(a, b));
    ctx.esp += 4u;
}

// 2. EA STRM ring-buffer stream reader at 0x002B1370:
//    Guards against spinning forever on a torn-down audio/video stream when a chunk
//    matching the reader's stream ID is no longer reachable in the ring buffer.
X86_EXTERN_FUNC(__imp__sub_002B1370);

static bool StrmReachable(uint8_t* base, uint32_t s, uint32_t p, uint32_t want, uint32_t skip) {
    uint32_t lo = X86_MEM32(s + 0x3Cu);
    uint32_t hi = X86_MEM32(s + 0x44u);
    uint32_t wrap = X86_MEM32(s + 0x40u);
    if (!lo || hi <= lo || (hi - lo) > 0x04000000u || wrap < lo || wrap >= hi) return false;
    for (int steps = 0; steps < 200000; ++steps) {
        if (p < lo || p > hi - 8u) return false;
        uint32_t h = X86_MEM32(p + 4u);
        if (p != skip && (h & 0xFF000000u) == want) return true;
        if (X86_MEM32(p) == 0xFFFFFFFFu) {
            p = wrap;
            continue;
        }
        uint32_t sz = h & 0x00FFFFFFu;
        if (!sz) return false;
        p += sz;
    }
    return false;
}

X86_FUNC(sub_002B1370) {
    constexpr uint32_t kStrmMagic = 0x4D525453u;  // "STRM"
    uint32_t r = X86_MEM32(ctx.esp + 4u);
    uint32_t s = r ? X86_MEM32(r) : 0u;
    if (r && s && X86_MEM32(s) == kStrmMagic && X86_MEM32(r + 8u) != 0u) {
        uint32_t cur = X86_MEM32(r + 0xCu);
        uint32_t lo = X86_MEM32(s + 0x3Cu);
        uint32_t hi = X86_MEM32(s + 0x44u);
        if (cur) {
            uint32_t size = X86_MEM32(cur + 4u) & 0x00FFFFFFu;
            uint32_t want = X86_MEM32(r + 4u) << 24;
            uint32_t queued = X86_MEM32(r + 8u);
            int tries = 0;
            if (int32_t(queued) < 0 || (hi > lo && queued > hi - lo)) tries = 50;
            for (; int32_t(X86_MEM32(r + 8u) - size) > 0 && tries < 50; ++tries) {
                if (StrmReachable(base, s, cur + size, want, cur)) break;
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
            if (tries == 50) {
                static int logged = 0;
                if (logged++ < 8) {
                    LOGW("strm: reader %08X (STRM %08X id=%u queued=%u cur=%08X sz=%X) broken ring — ending stream",
                         r, s, X86_MEM32(r + 4u) & 0xFFu, X86_MEM32(r + 8u), cur, size);
                }
                X86_MEM32(r + 8u) = size;
            }
        }
    }
    __imp__sub_002B1370(ctx, base);
}

// 3. Frontend gameMode?action=isOnlineAvailable at 0x00103D40:
//    Reports onlineAvailable = 0 so the main menu cleanly greys out Xbox Live.
X86_EXTERN_FUNC(sub_0020FFD0);
X86_FUNC(sub_00103D40) {
    uint32_t sp = ctx.esp;
    ctx.ecx = X86_MEM32(sp + 4u);
    X86_PUSH32(0u);           // value = 0
    X86_PUSH32(0x003C95ACu);  // "onlineAvailable"
    X86_PUSH32(0x00103D50u);  // return address
    sub_0020FFD0(ctx, base);
    ctx.esp = sp + 8u;        // ret 4
}

// 4. D3DDevice_SetBackBufferScale(float x, float y) at 0x00355070 (XDK 5849, stdcall ret 8):
//    The stock XDK body calls internal SetViewportOffsetAndScale (0x003522F0) which writes
//    directly into the NV2A hardware pushbuffer; store the scale on CDevice and return.
X86_FUNC(sub_00355070) {
    uint32_t dev = X86_MEM32(0x00362518u);
    if (dev) {
        X86_MEM32(dev + 0x96Cu) = X86_MEM32(ctx.esp + 4u);
        X86_MEM32(dev + 0x970u) = X86_MEM32(ctx.esp + 8u);
    }
    ctx.eax = 0u;
    ctx.esp += 12u;  // ret 8
}

// 5. IDirectSoundBuffer_SetEG(this, pEnvelopeDesc) at 0x00366049 (XTLID 0xB0067, stdcall ret 8)
//    and IDirectSoundBuffer_Pause(this, dwPause) at 0x003660FD (XTLID 0xB0057, stdcall ret 8):
//    DSound buffers are host HLE handles, so prevent console XDK code from dereferencing them.
X86_FUNC(sub_00366049) {
    ctx.eax = 0u;
    ctx.esp += 12u;  // ret 8
}

X86_FUNC(sub_003660FD) {
    ctx.eax = 0u;
    ctx.esp += 12u;  // ret 8
}

// 6. EA Audio pause/resume channel loop at 0x002C2214:
//    Guards against a NULL [0x0047E448] audio manager race (cleared during bank reinit)
//    and NULL COM vtables on host-managed DirectSound handles.
X86_EXTERN_FUNC(sub_002C3D5A);
X86_FUNC(sub_002C2214) {
    uint32_t flag = X86_MEM32(ctx.esp + 4u);
    uint32_t saved_esi = ctx.esi;
    uint32_t saved_edi = ctx.edi;
    for (uint32_t edi = 0; edi < 4u; ++edi) {
        if (X86_MEM32(0x0047E438u + edi * 4u) == 0u) continue;
        X86_PUSH32(0xFFFFFFFFu);
        X86_PUSH32(edi);
        X86_PUSH32(0x002C222Au);
        sub_002C3D5A(ctx, base);
        ctx.esp += 8u;
        if (ctx.eax == 0u) continue;
        for (uint32_t off = 0x40u; off < 0xA0u; off += 4u) {
            uint32_t mgr = X86_MEM32(0x0047E448u);
            if (!mgr) break;
            uint32_t chan = X86_MEM32(mgr + off);
            if (!chan) continue;
            uint32_t obj = X86_MEM32(chan + 0x12Cu);
            if (!obj) continue;
            uint32_t vtbl = X86_MEM32(obj);
            if (!vtbl) continue;
            uint32_t fn = X86_MEM32(vtbl + (flag ? 0x08u : 0x14u));
            if (!fn) continue;
            ctx.eax = obj;
            ctx.edx = vtbl;
            ctx.ecx = obj;
            X86_PUSH32(flag ? 0x002C225Cu : 0x002C2261u);
            x86_icall(ctx, base, fn);
        }
    }
    ctx.esi = saved_esi;
    ctx.edi = saved_edi;
    ctx.esp += 4u;  // cdecl ret
}
