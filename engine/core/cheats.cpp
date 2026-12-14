#include "core/cheats.h"

#include <algorithm>
#include <atomic>
#include <cstdint>

#include "cpu/x86_ops.h"

namespace br::cheats {

namespace {
std::atomic<bool> g_unlimited_turbo{false};
std::atomic<bool> g_instant_gamebreaker{false};
std::atomic<bool> g_max_trick_points{false};
std::atomic<bool> g_infinite_sp{false};

// NBA Street V3 (USA, Title ID 0x45410058) float constant for full Gamebreaker meter
constexpr uint32_t kMaxGamebreakerConstVa = 0x003AE63Cu;
constexpr uint32_t kMaxSpPoints = 0x00FFFFFFu;
constexpr uint32_t kTrickPointsBonus = 0x000186A0u;  // +100,000 per trick
}  // namespace

void Configure(bool unlimited_turbo, bool instant_gamebreaker,
               bool max_trick_points, bool infinite_sp) {
    g_unlimited_turbo.store(unlimited_turbo, std::memory_order_release);
    g_instant_gamebreaker.store(instant_gamebreaker, std::memory_order_release);
    g_max_trick_points.store(max_trick_points, std::memory_order_release);
    g_infinite_sp.store(infinite_sp, std::memory_order_release);
}

void Tick() {
    // All NBA Street V3 cheats are applied synchronously inside the recompiled hooks below.
}

}  // namespace br::cheats

// [[hook]] at = 0x0003A3BF (fsub [esp+0x08]), on_true = 0x0003A3C3 (fst [esi+0x04])
// edx == 0 is Player 1's team; edx == 1 is CPU / Team 2.
bool nbas3_cheat_turbo(X86Context& ctx, uint8_t* /*base*/) {
    if (!br::cheats::g_unlimited_turbo.load(std::memory_order_acquire)) return false;
    return ctx.edx != 1u;
}

// [[hook]] at = 0x000489A0 (fld [esi+0x0C]) immediately after fstp [esi+0x0C]
// edi == 0 is Player 1's team; edi == 1 is CPU / Team 2.
void nbas3_cheat_gamebreaker(X86Context& ctx, uint8_t* base) {
    if (!br::cheats::g_instant_gamebreaker.load(std::memory_order_acquire)) return;
    if (ctx.edi == 1u || !ctx.esi) return;
    X86_MEM32(ctx.esi + 0xCu) = X86_MEM32(br::cheats::kMaxGamebreakerConstVa);
}

// [[hook]] at = 0x00038A06 (mov [eax], edx) after add edx, ecx
// esi == 0 is Player 1's team; esi == 1 is CPU / Team 2.
void nbas3_cheat_trick_points(X86Context& ctx, uint8_t* /*base*/) {
    if (!br::cheats::g_max_trick_points.load(std::memory_order_acquire)) return;
    if (ctx.esi == 1u) return;
    uint32_t boosted = ctx.edx + br::cheats::kTrickPointsBonus;
    ctx.edx = std::min<uint32_t>(boosted, 0x00FFFFFFu);
}

// [[hook]] at = 0x000EB9C8 (mov [eax+0x9678], esi)
void nbas3_cheat_sp(X86Context& ctx, uint8_t* /*base*/) {
    if (!br::cheats::g_infinite_sp.load(std::memory_order_acquire)) return;
    ctx.esi = br::cheats::kMaxSpPoints;
}
