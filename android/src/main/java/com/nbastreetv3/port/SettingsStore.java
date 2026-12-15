package com.nbastreetv3.port;

import android.content.Context;
import android.content.SharedPreferences;

/**
 * Persistent user settings model shared between ConsoleOverlayMenu,
 * LiquidGlassPadView, GameActivity, and native libnbastreetv3.so.
 */
public final class SettingsStore {
    private static final String PREFS = "nbastreetv3_settings";

    public static final int PRESET_LOW_END = 0;   // 75% scale, 30fps Full Speed, Auto Skip ON
    public static final int PRESET_BALANCED = 1;  // 100% (480p), 60fps smooth, Aniso 2x, FXAA ON
    public static final int PRESET_HIGH_END = 2;  // 150% (720p), 60fps smooth, Aniso 8x, FXAA ON
    public static final int PRESET_CUSTOM = 3;
    public static final int PRESET_RECORD = 4;    // 85% scale, 60fps Smooth/Record, Auto Skip ON, FXAA OFF

    // Video & Performance
    public int perfPreset = PRESET_BALANCED;
    public int renderScale = 100;       // 50, 75, 85, 100 (480p), 125 (600p), 150 (720p), 200 (960p)
    public int aspectMode = 1;          // 0=4:3 Original, 1=16:9 Widescreen, 2=Fill Screen
    public int fpsLimit = 60;           // 60=60 FPS, 30=30 FPS Full Speed, 0=Unlimited
    public boolean vsync = false;       // Off by default to prevent FIFO 60->30fps cliff
    public boolean frameSkip = false;   // Auto render frameskip (off by default to avoid video-transition stalls)
    public int anisotropy = 2;          // 0, 2, 4, 8, 16
    public int postFilter = 0;          // 0=Off, 1=Sharpen, 2=Vivid, 3=CRT
    public boolean fxaa = true;

    public static final int STYLE_MINIMALIST = 0;
    public static final int STYLE_IWAK = 1;

    // Controls & Minimalist Overlay
    public int buttonStyle = STYLE_MINIMALIST; // 0=Minimalist, 1=Iwak
    public int stickMode = 0;           // 0=Stick + D-Pad, 1=Stick Only, 2=D-Pad Only
    public boolean floatingStick = false;
    public int buttonOpacity = 78;      // 30..100%
    public boolean hapticTouch = true;
    public boolean gamepadRumble = true;
    public boolean showBlackWhite = true;      // L1 / R1 Turbo shoulder pills
    public boolean showRightStick = true;      // Right Stick (Trick Stick in NBA Street V3)
    public boolean showButtonHints = true;     // Clean minimalist action labels (Pass, Shoot, Trick, Rebound)

    // Audio & Custom Music
    public int masterVolume = 100;      // 0..100
    public boolean muted = false;
    public int audioLatency = 1;        // 0=Low, 1=Balanced, 2=Safe
    public boolean customMusicEnabled = false;
    public int customMusicVolume = 80;  // 0..100
    public boolean customMusicShuffle = true;

    // System, Cheats & Logs
    public int consoleLanguage = 1;     // 1=EN, 2=JA, 3=DE, 4=FR, 5=ES, 6=IT
    public boolean showFpsHud = true;
    public boolean verboseLog = false;
    public boolean unlimitedTurbo = false;
    public boolean instantGamebreaker = false;
    public boolean maxTrickPoints = false;
    public boolean infiniteSp = false;

    public void applyPreset(int preset) {
        this.perfPreset = preset;
        if (preset == PRESET_LOW_END) {
            renderScale = 75;
            fpsLimit = 30;
            frameSkip = true;
            vsync = false;
            anisotropy = 0;
            postFilter = 0;
            fxaa = false;
        } else if (preset == PRESET_RECORD) {
            renderScale = 85;
            fpsLimit = 60;
            frameSkip = true;
            vsync = false;
            anisotropy = 0;
            postFilter = 0;
            fxaa = false;
        } else if (preset == PRESET_BALANCED) {
            renderScale = 100;
            fpsLimit = 60;
            frameSkip = false;
            vsync = false;
            anisotropy = 2;
            postFilter = 0;
            fxaa = true;
        } else if (preset == PRESET_HIGH_END) {
            renderScale = 150;
            fpsLimit = 60;
            frameSkip = false;
            vsync = false;
            anisotropy = 8;
            postFilter = 0;
            fxaa = true;
        }
    }

    public static SettingsStore load(Context ctx) {
        SharedPreferences p = ctx.getSharedPreferences(PREFS, Context.MODE_PRIVATE);
        SettingsStore s = new SettingsStore();
        s.perfPreset = p.getInt("perfPreset", PRESET_BALANCED);
        s.renderScale = p.getInt("renderScale", 100);
        s.aspectMode = p.getInt("aspectMode", 1);
        s.fpsLimit = p.getInt("fpsLimit", 60);
        s.vsync = p.getBoolean("vsync", false);
        s.frameSkip = p.getBoolean("frameSkip", false);
        s.anisotropy = p.getInt("anisotropy", 2);
        s.postFilter = p.getInt("postFilter", 0);
        s.fxaa = p.getBoolean("fxaa", true);

        s.buttonStyle = Math.max(0, Math.min(1, p.getInt("buttonStyle", STYLE_MINIMALIST)));
        s.stickMode = p.getInt("stickMode", 0);
        s.floatingStick = p.getBoolean("floatingStick", false);
        s.buttonOpacity = p.getInt("buttonOpacity", 78);
        s.hapticTouch = p.getBoolean("hapticTouch", true);
        s.gamepadRumble = p.getBoolean("gamepadRumble", true);
        s.showBlackWhite = p.getBoolean("showBlackWhite", true);
        s.showRightStick = p.getBoolean("showRightStick", true);
        s.showButtonHints = p.getBoolean("showButtonHints", true);

        s.masterVolume = p.getInt("masterVolume", 100);
        s.muted = p.getBoolean("muted", false);
        s.audioLatency = p.getInt("audioLatency", 1);
        s.customMusicEnabled = p.getBoolean("customMusicEnabled", false);
        s.customMusicVolume = p.getInt("customMusicVolume", 80);
        s.customMusicShuffle = p.getBoolean("customMusicShuffle", true);

        s.consoleLanguage = p.getInt("consoleLanguage", 1);
        s.showFpsHud = p.getBoolean("showFpsHud", true);
        s.verboseLog = p.getBoolean("verboseLog", false);
        s.unlimitedTurbo = p.getBoolean("unlimitedTurbo", false);
        s.instantGamebreaker = p.getBoolean("instantGamebreaker", false);
        s.maxTrickPoints = p.getBoolean("maxTrickPoints", false);
        s.infiniteSp = p.getBoolean("infiniteSp", false);
        return s;
    }

    public void save(Context ctx) {
        ctx.getSharedPreferences(PREFS, Context.MODE_PRIVATE).edit()
                .putInt("perfPreset", perfPreset)
                .putInt("renderScale", renderScale)
                .putInt("aspectMode", aspectMode)
                .putInt("fpsLimit", fpsLimit)
                .putBoolean("vsync", vsync)
                .putBoolean("frameSkip", frameSkip)
                .putInt("anisotropy", anisotropy)
                .putInt("postFilter", postFilter)
                .putBoolean("fxaa", fxaa)
                .putInt("buttonStyle", buttonStyle)
                .putInt("stickMode", stickMode)
                .putBoolean("floatingStick", floatingStick)
                .putInt("buttonOpacity", buttonOpacity)
                .putBoolean("hapticTouch", hapticTouch)
                .putBoolean("gamepadRumble", gamepadRumble)
                .putBoolean("showBlackWhite", showBlackWhite)
                .putBoolean("showRightStick", showRightStick)
                .putBoolean("showButtonHints", showButtonHints)
                .putInt("masterVolume", masterVolume)
                .putBoolean("muted", muted)
                .putInt("audioLatency", audioLatency)
                .putBoolean("customMusicEnabled", customMusicEnabled)
                .putInt("customMusicVolume", customMusicVolume)
                .putBoolean("customMusicShuffle", customMusicShuffle)
                .putInt("consoleLanguage", consoleLanguage)
                .putBoolean("showFpsHud", showFpsHud)
                .putBoolean("verboseLog", verboseLog)
                .putBoolean("unlimitedTurbo", unlimitedTurbo)
                .putBoolean("instantGamebreaker", instantGamebreaker)
                .putBoolean("maxTrickPoints", maxTrickPoints)
                .putBoolean("infiniteSp", infiniteSp)
                .apply();
    }

    public void pushToNative() {
        try {
            NativeEngine.nativeApplyConfig(
                    renderScale, aspectMode, fpsLimit, vsync, frameSkip,
                    anisotropy, postFilter, fxaa,
                    masterVolume, muted, audioLatency,
                    hapticTouch, gamepadRumble, consoleLanguage,
                    showFpsHud, verboseLog,
                    unlimitedTurbo, instantGamebreaker, maxTrickPoints, infiniteSp);
        } catch (UnsatisfiedLinkError ignored) {
            // libnbastreetv3.so may not be loaded yet
        }
    }
}
