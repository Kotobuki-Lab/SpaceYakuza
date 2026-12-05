#pragma once

// 自動生成ファイル: 直接編集せず EnemyScripts.json を Tools/StageEditor.html で編集すること
// CommandとDefinitionの定義は SideScrollingShooterEnemies.h にある

namespace EnemyScript {
    inline constexpr Command ArcEasyCommands[] = {
        {ShotPattern, 0, 0.0f, 2.0f, 0.0f}, // ShotPattern
        {ShotLook, 0, 3.0f, 2.0f, 0.0f}, // ShotLook
        {Move, 45, -0.032f, -0.004f, 0.0f}, // Move
        {FireFan, 0, 1.0f, 0.0f, 0.012f}, // FireAimed
        {Move, 0, -0.03f, -0.012f, 0.0f}, // Move
    };
    inline constexpr Command ArcNormalCommands[] = {
        {ShotPattern, 0, 0.0f, 2.0f, 0.0f}, // ShotPattern
        {ShotLook, 0, 3.0f, 2.0f, 0.0f}, // ShotLook
        {Move, 45, -0.032f, -0.004f, 0.0f}, // Move
        {FireFan, 0, 1.0f, 0.0f, 0.016f}, // FireAimed
        {Move, 0, -0.034f, -0.012f, 0.0f}, // Move
    };
    inline constexpr Command ArcHardCommands[] = {
        {ShotPattern, 0, 0.0f, 2.0f, 0.0f}, // ShotPattern
        {ShotLook, 0, 3.0f, 2.0f, 0.0f}, // ShotLook
        {Move, 45, -0.032f, -0.004f, 0.0f}, // Move
        {FireFan, 0, 1.0f, 0.0f, 0.018f}, // FireFan
        {Move, 0, -0.036f, -0.012f, 0.0f}, // Move
    };
    inline constexpr Command StopFanEasyCommands[] = {
        {ShotSplit, 0, 32.0f, 2.0f, 0.0f}, // ShotSplit
        {ShotLook, 0, 2.0f, 1.0f, 0.0f}, // ShotLook
        {Move, 50, -0.028f, 0.0f, 0.0f}, // Move
        {Move, 20, 0.0f, 0.0f, 0.0f}, // Wait
        {ShotStyle, 0, -0.00012f, 0.0f, 42.0f}, // ShotStyle
        {FireFan, 0, 1.0f, 30.0f, 0.012f}, // FireFan
        {Move, 50, 0.0f, 0.0f, 0.0f}, // Wait
        {Move, 0, 0.0f, 0.02f, 0.0f}, // Move
    };
    inline constexpr Command StopFanNormalCommands[] = {
        {ShotSplit, 0, 32.0f, 2.0f, 0.0f}, // ShotSplit
        {ShotLook, 0, 2.0f, 1.0f, 0.0f}, // ShotLook
        {Move, 50, -0.028f, 0.0f, 0.0f}, // Move
        {Move, 20, 0.0f, 0.0f, 0.0f}, // Wait
        {ShotStyle, 0, -0.00012f, 0.0f, 42.0f}, // ShotStyle
        {FireFan, 0, 2.0f, 40.0f, 0.015f}, // FireFan
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 2.0f, 40.0f, 0.019f}, // FireFan
        {Move, 40, 0.0f, 0.0f, 0.0f}, // Wait
        {Move, 0, 0.0f, 0.02f, 0.0f}, // Move
    };
    inline constexpr Command StopFanHardCommands[] = {
        {ShotSplit, 0, 32.0f, 2.0f, 0.0f}, // ShotSplit
        {ShotLook, 0, 2.0f, 1.0f, 0.0f}, // ShotLook
        {Move, 50, -0.028f, 0.0f, 0.0f}, // Move
        {Move, 15, 0.0f, 0.0f, 0.0f}, // Wait
        {ShotStyle, 0, -0.00012f, 0.0f, 42.0f}, // ShotStyle
        {FireFan, 0, 3.0f, 50.0f, 0.016f}, // FireFan
        {Move, 20, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 3.0f, 50.0f, 0.021f}, // FireFan
        {Move, 20, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 3.0f, 50.0f, 0.026f}, // FireFan
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {Move, 0, 0.0f, 0.024f, 0.0f}, // Move
    };
    inline constexpr Command WaveEasyCommands[] = {
        {Sine, 420, -0.014f, 0.3f, 140.0f}, // Sine
    };
    inline constexpr Command WaveNormalCommands[] = {
        {ShotPattern, 0, 1.0f, 1.0f, 0.0f}, // ShotPattern
        {ShotLook, 0, 1.0f, 4.0f, 0.0f}, // ShotLook
        {Sine, 90, -0.014f, 0.3f, 140.0f}, // Sine
        {FireFan, 0, 1.0f, 0.0f, 0.014f}, // FireAimed
        {Sine, 330, -0.014f, 0.3f, 140.0f}, // Sine
    };
    inline constexpr Command WaveHardCommands[] = {
        {ShotPattern, 0, 1.0f, 1.0f, 0.0f}, // ShotPattern
        {ShotLook, 0, 1.0f, 4.0f, 0.0f}, // ShotLook
        {Sine, 90, -0.015f, 0.3f, 140.0f}, // Sine
        {FireFan, 0, 2.0f, 20.0f, 0.017f}, // FireFan
        {Sine, 330, -0.015f, 0.3f, 140.0f}, // Sine
    };
    inline constexpr Command TurretEasyCommands[] = {
        {ShotLook, 0, 5.0f, 2.0f, 0.0f}, // ShotLook
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 6.0f, 0.01f, 0.0f}, // FireRing
        {Turn, 0, 15.0f, 0.0f, 0.0f}, // Turn
        {Move, 14, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 2.0f, 24.0f, 0.0f}, // Repeat
        {FireFan, 0, 1.0f, 0.0f, 0.013f}, // FireAimed
        {Move, 40, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 6.0f, 3.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command TurretNormalCommands[] = {
        {ShotLook, 0, 5.0f, 2.0f, 0.0f}, // ShotLook
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 10.0f, 0.011f, 0.0f}, // FireRing
        {Turn, 0, 9.0f, 0.0f, 0.0f}, // Turn
        {Move, 8, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 2.0f, 19.0f, 0.0f}, // Repeat
        {FireFan, 0, 5.0f, 30.0f, 0.018f}, // FireFan
        {Move, 25, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 6.0f, 4.0f, 0.0f}, // Repeat
        {FireRing, 0, 10.0f, 0.011f, 0.0f}, // FireRing
        {Turn, 0, -9.0f, 0.0f, 0.0f}, // Turn
        {Move, 8, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 9.0f, 19.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command TurretHardCommands[] = {
        {ShotLook, 0, 5.0f, 2.0f, 0.0f}, // ShotLook
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 10.0f, 0.011f, 0.0f}, // FireRing
        {FireRing, 0, 10.0f, 0.015f, 0.0f}, // FireRing
        {Turn, 0, 8.0f, 0.0f, 0.0f}, // Turn
        {Move, 10, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 2.0f, 15.0f, 0.0f}, // Repeat
        {FireFan, 0, 7.0f, 40.0f, 0.02f}, // FireFan
        {Move, 20, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 7.0f, 5.0f, 0.0f}, // Repeat
        {FireRing, 0, 10.0f, 0.011f, 0.0f}, // FireRing
        {FireRing, 0, 10.0f, 0.015f, 0.0f}, // FireRing
        {Turn, 0, -8.0f, 0.0f, 0.0f}, // Turn
        {Move, 10, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 10.0f, 15.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command TwinTurretHardCommands[] = {
        {ShotLook, 0, 5.0f, 1.0f, 0.0f}, // ShotLook
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 10.0f, 0.012f, 0.0f}, // FireRing
        {Turn, 0, 7.0f, 0.0f, 0.0f}, // Turn
        {Move, 10, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 2.0f, 29.0f, 0.0f}, // Repeat
        {FireFan, 0, 5.0f, 30.0f, 0.02f}, // FireFan
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 6.0f, 3.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command PincerEasyCommands[] = {
        {ShotPattern, 0, 0.0f, 2.0f, 0.0f}, // ShotPattern
        {ShotLook, 0, 3.0f, 3.0f, 0.0f}, // ShotLook
        {Move, 40, -0.03f, -0.01f, 0.0f}, // Move
        {FireFan, 0, 1.0f, 0.0f, 0.013f}, // FireFan
        {Move, 0, -0.035f, 0.012f, 0.0f}, // Move
    };
    inline constexpr Command RingDropEasyCommands[] = {
        {ShotPattern, 0, 1.0f, 1.0f, 0.0f}, // ShotPattern
        {ShotLook, 0, 1.0f, 3.0f, 0.0f}, // ShotLook
        {Move, 60, -0.025f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 8.0f, 0.01f, 0.0f}, // FireRing
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {ShotLook, 0, 4.0f, 3.0f, 0.0f}, // ShotLook
        {ShotStyle, 0, 0.00022f, 0.0f, 0.0f}, // ShotStyle
        {FireRing, 0, 8.0f, 0.01f, 22.5f}, // FireRing
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {Move, 0, -0.02f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command SweeperEasyCommands[] = {
        {ShotLook, 0, 4.0f, 0.0f, 0.0f}, // ShotLook
        {Move, 40, -0.03f, 0.0f, 0.0f}, // Move
        {FireFan, 0, 1.0f, 0.0f, 0.014f}, // FireAimed
        {Move, 10, 0.0f, -0.012f, 0.0f}, // Move
        {Repeat, 0, 2.0f, 6.0f, 0.0f}, // Repeat
        {Move, 0, -0.03f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command SquareCoreEasyCommands[] = {
        {ShotLook, 0, 5.0f, 3.0f, 0.0f}, // ShotLook
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 4.0f, 0.012f, 0.0f}, // FireRing
        {Turn, 0, 11.0f, 0.0f, 0.0f}, // Turn
        {Move, 7, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 2.0f, 28.0f, 0.0f}, // Repeat
        {FireFan, 0, 4.0f, 50.0f, 0.013f}, // FireFan
        {Move, 40, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 6.0f, 4.0f, 0.0f}, // Repeat
        {FireRing, 0, 10.0f, 0.01f, 0.0f}, // FireRing
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRing, 0, 10.0f, 0.01f, 18.0f}, // FireRing
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 9.0f, 4.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command PincerNormalCommands[] = {
        {ShotPattern, 0, 0.0f, 2.0f, 0.0f}, // ShotPattern
        {ShotLook, 0, 3.0f, 3.0f, 0.0f}, // ShotLook
        {Move, 40, -0.03f, -0.01f, 0.0f}, // Move
        {FireFan, 0, 2.0f, 30.0f, 0.016f}, // FireFan
        {Move, 0, -0.035f, 0.012f, 0.0f}, // Move
    };
    inline constexpr Command RingDropNormalCommands[] = {
        {ShotPattern, 0, 1.0f, 1.0f, 0.0f}, // ShotPattern
        {ShotLook, 0, 1.0f, 3.0f, 0.0f}, // ShotLook
        {Move, 60, -0.025f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 12.0f, 0.012f, 0.0f}, // FireRing
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {ShotLook, 0, 4.0f, 3.0f, 0.0f}, // ShotLook
        {ShotStyle, 0, 0.00022f, 0.0f, 0.0f}, // ShotStyle
        {FireRing, 0, 12.0f, 0.012f, 15.0f}, // FireRing
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {Move, 0, -0.02f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command SweeperNormalCommands[] = {
        {ShotLook, 0, 4.0f, 0.0f, 0.0f}, // ShotLook
        {Move, 40, -0.03f, 0.0f, 0.0f}, // Move
        {FireFan, 0, 1.0f, 0.0f, 0.018f}, // FireAimed
        {Move, 10, 0.0f, -0.012f, 0.0f}, // Move
        {Repeat, 0, 2.0f, 9.0f, 0.0f}, // Repeat
        {Move, 0, -0.03f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command SquareCoreNormalCommands[] = {
        {ShotLook, 0, 5.0f, 3.0f, 0.0f}, // ShotLook
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 4.0f, 0.014f, 0.0f}, // FireRing
        {Turn, 0, 11.0f, 0.0f, 0.0f}, // Turn
        {Move, 5, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 2.0f, 40.0f, 0.0f}, // Repeat
        {FireFan, 0, 6.0f, 60.0f, 0.015f}, // FireFan
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 6.0f, 4.0f, 0.0f}, // Repeat
        {FireRing, 0, 16.0f, 0.011f, 0.0f}, // FireRing
        {Move, 20, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRing, 0, 16.0f, 0.011f, 11.25f}, // FireRing
        {Move, 20, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 9.0f, 4.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command PincerHardCommands[] = {
        {ShotPattern, 0, 0.0f, 2.0f, 0.0f}, // ShotPattern
        {ShotLook, 0, 3.0f, 3.0f, 0.0f}, // ShotLook
        {Move, 40, -0.03f, -0.01f, 0.0f}, // Move
        {FireFan, 0, 2.0f, 40.0f, 0.019f}, // FireFan
        {Move, 0, -0.035f, 0.012f, 0.0f}, // Move
    };
    inline constexpr Command RingDropHardCommands[] = {
        {ShotPattern, 0, 1.0f, 1.0f, 0.0f}, // ShotPattern
        {ShotLook, 0, 1.0f, 3.0f, 0.0f}, // ShotLook
        {Move, 60, -0.025f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 16.0f, 0.013f, 0.0f}, // FireRing
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {ShotLook, 0, 4.0f, 3.0f, 0.0f}, // ShotLook
        {ShotStyle, 0, 0.00022f, 0.0f, 0.0f}, // ShotStyle
        {FireRing, 0, 16.0f, 0.013f, 11.25f}, // FireRing
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRing, 0, 16.0f, 0.016f, 0.0f}, // FireRing
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {Move, 0, -0.02f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command SweeperHardCommands[] = {
        {ShotLook, 0, 4.0f, 0.0f, 0.0f}, // ShotLook
        {Move, 40, -0.03f, 0.0f, 0.0f}, // Move
        {FireFan, 0, 3.0f, 16.0f, 0.02f}, // FireFan
        {Move, 10, 0.0f, -0.012f, 0.0f}, // Move
        {Repeat, 0, 2.0f, 11.0f, 0.0f}, // Repeat
        {Move, 0, -0.03f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command SquareCoreHardCommands[] = {
        {ShotLook, 0, 5.0f, 3.0f, 0.0f}, // ShotLook
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 6.0f, 0.015f, 0.0f}, // FireRing
        {Turn, 0, 11.0f, 0.0f, 0.0f}, // Turn
        {Move, 4, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 2.0f, 50.0f, 0.0f}, // Repeat
        {FireFan, 0, 8.0f, 70.0f, 0.017f}, // FireFan
        {Move, 24, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 6.0f, 4.0f, 0.0f}, // Repeat
        {FireRing, 0, 20.0f, 0.012f, 0.0f}, // FireRing
        {Move, 16, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRing, 0, 20.0f, 0.012f, 9.0f}, // FireRing
        {Move, 16, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 9.0f, 4.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command GullEasyCommands[] = {
        {Move, 30, -0.03f, 0.0f, 0.0f}, // Move
        {Move, 12, 0.0f, 0.0f, 0.0f}, // Wait
        {Aim, 150, 0.022f, 0.0f, 0.0f}, // Aim
    };
    inline constexpr Command SpinnerEasyCommands[] = {
        {ShotLook, 0, 5.0f, 4.0f, 0.0f}, // ShotLook
        {Move, 40, -0.03f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 3.0f, 0.01f, 0.0f}, // FireRing
        {Turn, 0, 17.0f, 0.0f, 0.0f}, // Turn
        {Move, 10, -0.006f, 0.0f, 0.0f}, // Move
        {Repeat, 0, 2.0f, 24.0f, 0.0f}, // Repeat
        {Move, 0, -0.02f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command SeaRiseEasyCommands[] = {
        {ShotSplit, 0, 32.0f, 2.0f, 0.0f}, // ShotSplit
        {ShotLook, 0, 1.0f, 1.0f, 0.0f}, // ShotLook
        {Move, 45, -0.03f, 0.016f, 0.0f}, // Move
        {Move, 15, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRandom, 2, 1.0f, 72.0f, 0.013f}, // FireRandom
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {Move, 0, -0.02f, -0.02f, 0.0f}, // Move
    };
    inline constexpr Command MaelstromEasyCommands[] = {
        {ShotLook, 0, 5.0f, 1.0f, 0.0f}, // ShotLook
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 5.0f, 0.011f, 0.0f}, // FireRing
        {FireRing, 0, 5.0f, 0.016f, 10.0f}, // FireRing
        {Turn, 0, 13.0f, 0.0f, 0.0f}, // Turn
        {Move, 9, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 2.0f, 20.0f, 0.0f}, // Repeat
        {FireFan, 0, 5.0f, 40.0f, 0.014f}, // FireFan
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 7.0f, 4.0f, 0.0f}, // Repeat
        {FireRing, 0, 12.0f, 0.009f, 0.0f}, // FireRing
        {Turn, 0, 5.0f, 0.0f, 0.0f}, // Turn
        {Move, 24, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 10.0f, 7.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command GullNormalCommands[] = {
        {ShotLook, 0, 3.0f, 4.0f, 0.0f}, // ShotLook
        {Move, 30, -0.03f, 0.0f, 0.0f}, // Move
        {Move, 12, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 1.0f, 0.0f, 0.016f}, // FireAimed
        {Aim, 150, 0.026f, 0.0f, 0.0f}, // Aim
    };
    inline constexpr Command SpinnerNormalCommands[] = {
        {ShotLook, 0, 5.0f, 4.0f, 0.0f}, // ShotLook
        {Move, 40, -0.03f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 4.0f, 0.012f, 0.0f}, // FireRing
        {Turn, 0, 19.0f, 0.0f, 0.0f}, // Turn
        {Move, 10, -0.006f, 0.0f, 0.0f}, // Move
        {Repeat, 0, 2.0f, 30.0f, 0.0f}, // Repeat
        {Move, 0, -0.02f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command SeaRiseNormalCommands[] = {
        {ShotSplit, 0, 32.0f, 2.0f, 0.0f}, // ShotSplit
        {ShotLook, 0, 1.0f, 1.0f, 0.0f}, // ShotLook
        {Move, 45, -0.03f, 0.016f, 0.0f}, // Move
        {Move, 15, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRandom, 2, 2.0f, 72.0f, 0.016f}, // FireRandom
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 2.0f, 40.0f, 0.019f}, // FireFan
        {Move, 20, 0.0f, 0.0f, 0.0f}, // Wait
        {Move, 0, -0.02f, -0.02f, 0.0f}, // Move
    };
    inline constexpr Command MaelstromNormalCommands[] = {
        {ShotLook, 0, 5.0f, 1.0f, 0.0f}, // ShotLook
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 7.0f, 0.011f, 0.0f}, // FireRing
        {FireRing, 0, 7.0f, 0.016f, 10.0f}, // FireRing
        {Turn, 0, 13.0f, 0.0f, 0.0f}, // Turn
        {Move, 7, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 2.0f, 26.0f, 0.0f}, // Repeat
        {FireFan, 0, 7.0f, 50.0f, 0.017f}, // FireFan
        {Move, 22, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 7.0f, 4.0f, 0.0f}, // Repeat
        {FireRing, 0, 18.0f, 0.009f, 0.0f}, // FireRing
        {Turn, 0, 5.0f, 0.0f, 0.0f}, // Turn
        {Move, 18, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 10.0f, 7.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command GullHardCommands[] = {
        {ShotLook, 0, 3.0f, 4.0f, 0.0f}, // ShotLook
        {Move, 30, -0.03f, 0.0f, 0.0f}, // Move
        {Move, 12, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 2.0f, 20.0f, 0.018f}, // FireFan
        {Aim, 150, 0.03f, 0.0f, 0.0f}, // Aim
    };
    inline constexpr Command SpinnerHardCommands[] = {
        {ShotLook, 0, 5.0f, 4.0f, 0.0f}, // ShotLook
        {Move, 40, -0.03f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 5.0f, 0.013f, 0.0f}, // FireRing
        {Turn, 0, 23.0f, 0.0f, 0.0f}, // Turn
        {Move, 10, -0.006f, 0.0f, 0.0f}, // Move
        {Repeat, 0, 2.0f, 36.0f, 0.0f}, // Repeat
        {Move, 0, -0.02f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command SeaRiseHardCommands[] = {
        {ShotSplit, 0, 32.0f, 2.0f, 0.0f}, // ShotSplit
        {ShotLook, 0, 1.0f, 1.0f, 0.0f}, // ShotLook
        {Move, 45, -0.03f, 0.016f, 0.0f}, // Move
        {Move, 15, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRing, 0, 6.0f, 0.012f, 0.0f}, // FireRing
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRandom, 2, 3.0f, 72.0f, 0.021f}, // FireRandom
        {Move, 20, 0.0f, 0.0f, 0.0f}, // Wait
        {Move, 0, -0.02f, -0.02f, 0.0f}, // Move
    };
    inline constexpr Command MaelstromHardCommands[] = {
        {ShotLook, 0, 5.0f, 1.0f, 0.0f}, // ShotLook
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 8.0f, 0.011f, 0.0f}, // FireRing
        {FireRing, 0, 8.0f, 0.016f, 10.0f}, // FireRing
        {Turn, 0, 13.0f, 0.0f, 0.0f}, // Turn
        {Move, 7, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 2.0f, 30.0f, 0.0f}, // Repeat
        {FireFan, 0, 9.0f, 60.0f, 0.019f}, // FireFan
        {Move, 18, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 7.0f, 4.0f, 0.0f}, // Repeat
        {FireRing, 0, 22.0f, 0.009f, 0.0f}, // FireRing
        {Turn, 0, 5.0f, 0.0f, 0.0f}, // Turn
        {Move, 16, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 10.0f, 7.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command GunshipEasyCommands[] = {
        {ShotPattern, 0, 0.0f, 2.0f, 0.0f}, // ShotPattern
        {ShotLook, 0, 3.0f, 1.0f, 0.0f}, // ShotLook
        {Move, 50, -0.028f, 0.0f, 0.0f}, // Move
        {FireFan, 0, 1.0f, 0.0f, 0.012f}, // FireFan
        {FireFan, 0, 1.0f, 0.0f, 0.016f}, // FireFan
        {Move, 50, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 1.0f, 0.0f, 0.012f}, // FireFan
        {FireFan, 0, 1.0f, 0.0f, 0.016f}, // FireFan
        {Move, 40, 0.0f, 0.0f, 0.0f}, // Wait
        {Move, 0, -0.02f, 0.012f, 0.0f}, // Move
    };
    inline constexpr Command StraferEasyCommands[] = {
        {ShotLook, 0, 4.0f, 2.0f, 0.0f}, // ShotLook
        {Move, 25, -0.04f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 1.0f, 0.022f, 180.0f}, // FireRing
        {FireRing, 0, 1.0f, 0.014f, 180.0f}, // FireRing
        {Move, 10, 0.0f, -0.02f, 0.0f}, // Move
        {Repeat, 0, 2.0f, 12.0f, 0.0f}, // Repeat
        {Move, 0, -0.03f, -0.02f, 0.0f}, // Move
    };
    inline constexpr Command BomberEasyCommands[] = {
        {ShotSplit, 0, 32.0f, 2.0f, 0.0f}, // ShotSplit
        {ShotLook, 0, 2.0f, 1.0f, 0.0f}, // ShotLook
        {Move, 30, -0.03f, 0.0f, 0.0f}, // Move
        {FireRandom, 2, 2.0f, 64.0f, 0.014f}, // FireRandom
        {FireFan, 0, 1.0f, 15.0f, 0.016f}, // FireFan
        {Move, 55, -0.006f, 0.0f, 0.0f}, // Move
        {Repeat, 0, 3.0f, 4.0f, 0.0f}, // Repeat
        {Move, 0, -0.02f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command InterceptorEasyCommands[] = {
        {ShotLook, 0, 5.0f, 2.0f, 0.0f}, // ShotLook
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 5.0f, 0.012f, 0.0f}, // FireRing
        {FireRing, 0, 5.0f, 0.016f, 0.0f}, // FireRing
        {Turn, 0, 7.0f, 0.0f, 0.0f}, // Turn
        {Move, 16, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 2.0f, 16.0f, 0.0f}, // Repeat
        {FireFan, 0, 3.0f, 30.0f, 0.012f}, // FireFan
        {FireFan, 0, 3.0f, 30.0f, 0.016f}, // FireFan
        {Move, 34, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 7.0f, 5.0f, 0.0f}, // Repeat
        {FireRing, 0, 16.0f, 0.008f, 0.0f}, // FireRing
        {Turn, 0, 7.5f, 0.0f, 0.0f}, // Turn
        {Move, 22, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 11.0f, 7.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command GunshipNormalCommands[] = {
        {ShotPattern, 0, 0.0f, 2.0f, 0.0f}, // ShotPattern
        {ShotLook, 0, 3.0f, 1.0f, 0.0f}, // ShotLook
        {Move, 50, -0.028f, 0.0f, 0.0f}, // Move
        {FireFan, 0, 1.0f, 0.0f, 0.013f}, // FireFan
        {FireFan, 0, 1.0f, 0.0f, 0.017f}, // FireFan
        {FireFan, 0, 1.0f, 0.0f, 0.021f}, // FireFan
        {Move, 50, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 2.0f, 40.0f, 0.013f}, // FireFan
        {FireFan, 0, 2.0f, 40.0f, 0.017f}, // FireFan
        {FireFan, 0, 2.0f, 40.0f, 0.021f}, // FireFan
        {Move, 40, 0.0f, 0.0f, 0.0f}, // Wait
        {Move, 0, -0.02f, 0.012f, 0.0f}, // Move
    };
    inline constexpr Command StraferNormalCommands[] = {
        {ShotLook, 0, 4.0f, 2.0f, 0.0f}, // ShotLook
        {Move, 25, -0.04f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 1.0f, 0.022f, 180.0f}, // FireRing
        {FireRing, 0, 1.0f, 0.014f, 180.0f}, // FireRing
        {Move, 8, 0.0f, -0.02f, 0.0f}, // Move
        {Repeat, 0, 2.0f, 16.0f, 0.0f}, // Repeat
        {Move, 0, -0.03f, -0.02f, 0.0f}, // Move
    };
    inline constexpr Command BomberNormalCommands[] = {
        {ShotSplit, 0, 32.0f, 2.0f, 0.0f}, // ShotSplit
        {ShotLook, 0, 2.0f, 1.0f, 0.0f}, // ShotLook
        {Move, 30, -0.03f, 0.0f, 0.0f}, // Move
        {FireRandom, 2, 2.0f, 64.0f, 0.014f}, // FireRandom
        {FireFan, 0, 1.0f, 15.0f, 0.017f}, // FireFan
        {FireFan, 0, 1.0f, 15.0f, 0.021f}, // FireFan
        {Move, 45, -0.006f, 0.0f, 0.0f}, // Move
        {Repeat, 0, 3.0f, 5.0f, 0.0f}, // Repeat
        {Move, 0, -0.02f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command InterceptorNormalCommands[] = {
        {ShotLook, 0, 5.0f, 2.0f, 0.0f}, // ShotLook
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 6.0f, 0.013f, 0.0f}, // FireRing
        {FireRing, 0, 6.0f, 0.017f, 0.0f}, // FireRing
        {FireRing, 0, 6.0f, 0.021f, 0.0f}, // FireRing
        {Turn, 0, 7.0f, 0.0f, 0.0f}, // Turn
        {Move, 12, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 2.0f, 20.0f, 0.0f}, // Repeat
        {FireFan, 0, 5.0f, 40.0f, 0.013f}, // FireFan
        {FireFan, 0, 5.0f, 40.0f, 0.017f}, // FireFan
        {FireFan, 0, 5.0f, 40.0f, 0.021f}, // FireFan
        {Move, 26, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 8.0f, 5.0f, 0.0f}, // Repeat
        {FireRing, 0, 22.0f, 0.008f, 0.0f}, // FireRing
        {Turn, 0, 7.5f, 0.0f, 0.0f}, // Turn
        {Move, 16, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 13.0f, 7.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command GunshipHardCommands[] = {
        {ShotPattern, 0, 0.0f, 2.0f, 0.0f}, // ShotPattern
        {ShotLook, 0, 3.0f, 1.0f, 0.0f}, // ShotLook
        {Move, 50, -0.028f, 0.0f, 0.0f}, // Move
        {FireFan, 0, 2.0f, 40.0f, 0.013f}, // FireFan
        {FireFan, 0, 2.0f, 40.0f, 0.017f}, // FireFan
        {FireFan, 0, 2.0f, 40.0f, 0.021f}, // FireFan
        {FireFan, 0, 2.0f, 40.0f, 0.025f}, // FireFan
        {Move, 50, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 2.0f, 40.0f, 0.013f}, // FireFan
        {FireFan, 0, 2.0f, 40.0f, 0.017f}, // FireFan
        {FireFan, 0, 2.0f, 40.0f, 0.021f}, // FireFan
        {FireFan, 0, 2.0f, 40.0f, 0.025f}, // FireFan
        {Move, 40, 0.0f, 0.0f, 0.0f}, // Wait
        {Move, 0, -0.02f, 0.012f, 0.0f}, // Move
    };
    inline constexpr Command StraferHardCommands[] = {
        {ShotLook, 0, 4.0f, 2.0f, 0.0f}, // ShotLook
        {Move, 25, -0.04f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 1.0f, 0.022f, 180.0f}, // FireRing
        {FireRing, 0, 1.0f, 0.014f, 180.0f}, // FireRing
        {FireRing, 0, 2.0f, 0.018f, 165.0f}, // FireRing
        {Move, 7, 0.0f, -0.02f, 0.0f}, // Move
        {Repeat, 0, 2.0f, 18.0f, 0.0f}, // Repeat
        {Move, 0, -0.03f, -0.02f, 0.0f}, // Move
    };
    inline constexpr Command BomberHardCommands[] = {
        {ShotSplit, 0, 32.0f, 2.0f, 0.0f}, // ShotSplit
        {ShotLook, 0, 2.0f, 1.0f, 0.0f}, // ShotLook
        {Move, 30, -0.03f, 0.0f, 0.0f}, // Move
        {FireRandom, 2, 2.0f, 64.0f, 0.014f}, // FireRandom
        {FireFan, 0, 1.0f, 15.0f, 0.017f}, // FireFan
        {FireFan, 0, 1.0f, 15.0f, 0.021f}, // FireFan
        {FireFan, 0, 1.0f, 15.0f, 0.025f}, // FireFan
        {Move, 40, -0.006f, 0.0f, 0.0f}, // Move
        {Repeat, 0, 3.0f, 6.0f, 0.0f}, // Repeat
        {Move, 0, -0.02f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command InterceptorHardCommands[] = {
        {ShotLook, 0, 5.0f, 2.0f, 0.0f}, // ShotLook
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 7.0f, 0.013f, 0.0f}, // FireRing
        {FireRing, 0, 7.0f, 0.017f, 0.0f}, // FireRing
        {FireRing, 0, 7.0f, 0.021f, 0.0f}, // FireRing
        {Turn, 0, 7.0f, 0.0f, 0.0f}, // Turn
        {Move, 11, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 2.0f, 24.0f, 0.0f}, // Repeat
        {FireFan, 0, 7.0f, 50.0f, 0.013f}, // FireFan
        {FireFan, 0, 7.0f, 50.0f, 0.017f}, // FireFan
        {FireFan, 0, 7.0f, 50.0f, 0.021f}, // FireFan
        {FireFan, 0, 7.0f, 50.0f, 0.025f}, // FireFan
        {Move, 22, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 8.0f, 5.0f, 0.0f}, // Repeat
        {FireRing, 0, 26.0f, 0.008f, 0.0f}, // FireRing
        {Turn, 0, 7.5f, 0.0f, 0.0f}, // Turn
        {Move, 14, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 14.0f, 7.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command SentinelEasyCommands[] = {
        {ShotLook, 0, 1.0f, 5.0f, 0.0f}, // ShotLook
        {Move, 50, -0.028f, 0.0f, 0.0f}, // Move
        {FireFan, 0, 3.0f, 30.0f, 0.014f}, // FireFan
        {Move, 28, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRandom, 1, 2.0f, 82.0f, 0.014f}, // FireRandom
        {Move, 28, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRing, 0, 8.0f, 0.01f, 0.0f}, // FireRing
        {Move, 36, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 2.0f, 1.0f, 0.0f}, // Repeat
        {Move, 0, -0.02f, 0.015f, 0.0f}, // Move
    };
    inline constexpr Command WardenEasyCommands[] = {
        {ShotLook, 0, 5.0f, 5.0f, 0.0f}, // ShotLook
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 5.0f, 0.011f, 0.0f}, // FireRing
        {Turn, 0, 9.0f, 0.0f, 0.0f}, // Turn
        {Move, 10, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 2.0f, 18.0f, 0.0f}, // Repeat
        {ShotLook, 0, 2.0f, 5.0f, 0.0f}, // ShotLook
        {ShotStyle, 0, -0.00012f, 0.0f, 44.0f}, // ShotStyle
        {FireFan, 0, 5.0f, 40.0f, 0.015f}, // FireFan
        {Move, 20, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 4.0f, 40.0f, 0.015f}, // FireFan
        {Move, 20, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 8.0f, 3.0f, 0.0f}, // Repeat
        {ShotLook, 0, 5.0f, 5.0f, 0.0f}, // ShotLook
        {ShotStyle, 0, 0.0f, 0.0f, 0.0f}, // ShotStyle
        {FireRing, 0, 12.0f, 0.01f, 0.0f}, // FireRing
        {Move, 24, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRing, 0, 12.0f, 0.01f, 15.0f}, // FireRing
        {Move, 24, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 15.0f, 3.0f, 0.0f}, // Repeat
        {FireRing, 0, 5.0f, 0.011f, 0.0f}, // FireRing
        {Turn, 0, -9.0f, 0.0f, 0.0f}, // Turn
        {Move, 10, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 20.0f, 18.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command SentinelNormalCommands[] = {
        {ShotLook, 0, 1.0f, 5.0f, 0.0f}, // ShotLook
        {Move, 50, -0.028f, 0.0f, 0.0f}, // Move
        {FireFan, 0, 5.0f, 40.0f, 0.017f}, // FireFan
        {Move, 22, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRandom, 1, 4.0f, 82.0f, 0.017f}, // FireRandom
        {Move, 22, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRing, 0, 12.0f, 0.012f, 0.0f}, // FireRing
        {Move, 28, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 2.0f, 1.0f, 0.0f}, // Repeat
        {Move, 0, -0.02f, 0.015f, 0.0f}, // Move
    };
    inline constexpr Command WardenNormalCommands[] = {
        {ShotLook, 0, 5.0f, 5.0f, 0.0f}, // ShotLook
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 6.0f, 0.011f, 0.0f}, // FireRing
        {FireRing, 0, 6.0f, 0.016f, 0.0f}, // FireRing
        {Turn, 0, 9.0f, 0.0f, 0.0f}, // Turn
        {Move, 8, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 2.0f, 22.0f, 0.0f}, // Repeat
        {ShotLook, 0, 2.0f, 5.0f, 0.0f}, // ShotLook
        {ShotStyle, 0, -0.00012f, 0.0f, 44.0f}, // ShotStyle
        {FireFan, 0, 7.0f, 50.0f, 0.018f}, // FireFan
        {Move, 16, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 6.0f, 50.0f, 0.018f}, // FireFan
        {Move, 16, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 9.0f, 3.0f, 0.0f}, // Repeat
        {ShotLook, 0, 5.0f, 5.0f, 0.0f}, // ShotLook
        {ShotStyle, 0, 0.0f, 0.0f, 0.0f}, // ShotStyle
        {FireRing, 0, 18.0f, 0.011f, 0.0f}, // FireRing
        {Move, 18, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRing, 0, 18.0f, 0.011f, 10.0f}, // FireRing
        {Move, 18, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 16.0f, 3.0f, 0.0f}, // Repeat
        {FireRing, 0, 6.0f, 0.011f, 0.0f}, // FireRing
        {FireRing, 0, 6.0f, 0.016f, 0.0f}, // FireRing
        {Turn, 0, -9.0f, 0.0f, 0.0f}, // Turn
        {Move, 8, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 21.0f, 22.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command SentinelHardCommands[] = {
        {ShotLook, 0, 1.0f, 5.0f, 0.0f}, // ShotLook
        {Move, 50, -0.028f, 0.0f, 0.0f}, // Move
        {FireFan, 0, 7.0f, 50.0f, 0.019f}, // FireFan
        {Move, 18, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRandom, 1, 6.0f, 82.0f, 0.019f}, // FireRandom
        {Move, 18, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRing, 0, 16.0f, 0.013f, 0.0f}, // FireRing
        {Move, 24, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 2.0f, 1.0f, 0.0f}, // Repeat
        {Move, 0, -0.02f, 0.015f, 0.0f}, // Move
    };
    inline constexpr Command WardenHardCommands[] = {
        {ShotLook, 0, 5.0f, 5.0f, 0.0f}, // ShotLook
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 5.0f, 0.011f, 0.0f}, // FireRing
        {FireRing, 0, 5.0f, 0.015f, 0.0f}, // FireRing
        {FireRing, 0, 5.0f, 0.019f, 0.0f}, // FireRing
        {Turn, 0, 9.0f, 0.0f, 0.0f}, // Turn
        {Move, 9, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 2.0f, 20.0f, 0.0f}, // Repeat
        {ShotLook, 0, 2.0f, 5.0f, 0.0f}, // ShotLook
        {ShotStyle, 0, -0.00012f, 0.0f, 44.0f}, // ShotStyle
        {FireFan, 0, 9.0f, 60.0f, 0.02f}, // FireFan
        {Move, 14, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 8.0f, 60.0f, 0.02f}, // FireFan
        {Move, 14, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 10.0f, 3.0f, 0.0f}, // Repeat
        {ShotLook, 0, 5.0f, 5.0f, 0.0f}, // ShotLook
        {ShotStyle, 0, 0.0f, 0.0f, 0.0f}, // ShotStyle
        {FireRing, 0, 22.0f, 0.012f, 0.0f}, // FireRing
        {Move, 16, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRing, 0, 22.0f, 0.012f, 8.181818181818182f}, // FireRing
        {Move, 16, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 17.0f, 3.0f, 0.0f}, // Repeat
        {FireRing, 0, 5.0f, 0.011f, 0.0f}, // FireRing
        {FireRing, 0, 5.0f, 0.015f, 0.0f}, // FireRing
        {FireRing, 0, 5.0f, 0.019f, 0.0f}, // FireRing
        {Turn, 0, -9.0f, 0.0f, 0.0f}, // Turn
        {Move, 9, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 22.0f, 20.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command CometCommands[] = {
        {ShotLook, 0, 4.0f, 2.0f, 0.0f}, // ShotLook
        {Move, 27, -0.036f, -0.005f, 0.0f}, // Move
        {Weave, 23, 0.48f, 92.0f, 0.0f}, // Weave
        {ShotStyle, 0, 0.0002f, 0.0f, 0.0f}, // ShotStyle
        {FireFan, 0, 1.0f, 0.0f, 0.009f}, // FireAimed
        {Move, 0, -0.048f, -0.008f, 0.0f}, // Move
    };
    inline constexpr Command SandForkCommands[] = {
        {ShotPattern, 0, 1.0f, 1.0f, 0.0f}, // ShotPattern
        {ShotLook, 0, 2.0f, 3.0f, 0.0f}, // ShotLook
        {Move, 36, -0.038f, -0.012f, 0.0f}, // Move
        {ShotStyle, 0, -0.00009f, 0.0f, 36.0f}, // ShotStyle
        {FireFan, 0, 2.0f, 48.0f, 0.014f}, // FireFan
        {Move, 0, -0.044f, 0.009f, 0.0f}, // Move
    };
    inline constexpr Command WakeCommands[] = {
        {ShotPattern, 0, 1.0f, 1.0f, 0.0f}, // ShotPattern
        {ShotLook, 0, 5.0f, 4.0f, 0.0f}, // ShotLook
        {Move, 38, -0.034f, 0.009f, 0.0f}, // Move
        {ShotStyle, 0, 0.0f, 1.1f, 0.0f}, // ShotStyle
        {FireRing, 0, 2.0f, 0.016f, 24.0f}, // FireRing
        {Turn, 0, 36.0f, 0.0f, 0.0f}, // Turn
        {Move, 14, -0.028f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 2.0f, 0.016f, 24.0f}, // FireRing
        {Move, 0, -0.05f, -0.01f, 0.0f}, // Move
    };
    inline constexpr Command SlipstreamCommands[] = {
        {ShotLook, 0, 4.0f, 1.0f, 0.0f}, // ShotLook
        {Move, 18, -0.042f, -0.003f, 0.0f}, // Move
        {Weave, 32, -0.54f, 100.0f, 0.0f}, // Weave
        {FireFan, 0, 2.0f, 54.0f, 0.018f}, // FireFan
        {Move, 0, -0.048f, -0.011f, 0.0f}, // Move
    };
    inline constexpr Command ForkLightningCommands[] = {
        {Move, 35, -0.04f, -0.014f, 0.0f}, // Move
        {ShotLook, 0, 5.0f, 5.0f, 0.0f}, // ShotLook
        {ShotStyle, 0, 0.0f, 0.0f, 30.0f}, // ShotStyle
        {FireRing, 0, 3.0f, 0.016f, 20.0f}, // FireRing
        {Move, 16, -0.036f, -0.005f, 0.0f}, // Move
        {ShotLook, 0, 4.0f, 5.0f, 0.0f}, // ShotLook
        {ShotStyle, 0, 0.00032f, 0.0f, 0.0f}, // ShotStyle
        {FireFan, 0, 1.0f, 0.0f, 0.008f}, // FireAimed
        {Move, 0, -0.048f, -0.008f, 0.0f}, // Move
    };
    inline constexpr Command CircleCommands[] = {
        {ShotLook, 0, 1.0f, 3.0f, 0.0f}, // ShotLook
        {Move, 33, -0.05f, 0.0f, 0.0f}, // Move
        {Weave, 12, 0.28f, 48.0f, 0.0f}, // Weave
        {Move, 0, -0.035f, 0.0f, 0.0f}, // Move
        {Curve, 60, 360.0f, 0.0f, 0.0f}, // Curve
        {FireFan, 0, 1.0f, 0.0f, 0.014f}, // FireAimed
        {Move, 0, -0.05f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command SplitCommands[] = {
        {ShotLook, 0, 1.0f, 3.0f, 0.0f}, // ShotLook
        {Move, 36, -0.044f, 0.0f, 0.0f}, // Move
        {Curve, 16, 90.0f, 0.0f, 0.0f}, // Curve
        {FireFan, 0, 1.0f, 0.0f, 0.014f}, // FireAimed
    };
    inline constexpr Command UTurnCommands[] = {
        {ShotLook, 0, 1.0f, 3.0f, 0.0f}, // ShotLook
        {Move, 44, -0.045f, 0.0f, 0.0f}, // Move
        {Move, 6, -0.018f, 0.0f, 0.0f}, // Move
        {Curve, 18, 90.0f, 0.0f, 0.0f}, // Curve
        {FireFan, 0, 1.0f, 0.0f, 0.014f}, // FireAimed
        {Curve, 18, 90.0f, 0.0f, 0.0f}, // Curve
        {Move, 0, 0.05f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command LoopCommands[] = {
        {ShotLook, 0, 1.0f, 3.0f, 0.0f}, // ShotLook
        {Move, 48, -0.05f, 0.0f, 0.0f}, // Move
        {Move, 0, -0.028f, 0.0f, 0.0f}, // Move
        {Curve, 40, 180.0f, 0.0f, 0.0f}, // Curve
        {FireFan, 0, 1.0f, 0.0f, 0.014f}, // FireAimed
        {Curve, 40, 180.0f, 0.0f, 0.0f}, // Curve
        {Weave, 12, 0.28f, 48.0f, 0.0f}, // Weave
        {Move, 0, -0.045f, -0.009f, 0.0f}, // Move
    };
    inline constexpr Command SnakeCommands[] = {
        {ShotLook, 0, 1.0f, 3.0f, 0.0f}, // ShotLook
        {Move, 22, -0.045f, 0.0f, 0.0f}, // Move
        {Curve, 9, 45.0f, 0.0f, 0.0f}, // Curve
        {FireFan, 0, 1.0f, 0.0f, 0.014f}, // FireAimed
        {Curve, 18, -90.0f, 0.0f, 0.0f}, // Curve
        {Curve, 18, 90.0f, 0.0f, 0.0f}, // Curve
        {Repeat, 0, 4.0f, 3.0f, 0.0f}, // Repeat
    };
    inline constexpr Command PassReturnCommands[] = {
        {ShotLook, 0, 1.0f, 3.0f, 0.0f}, // ShotLook
        {Move, 81, -0.05f, 0.0f, 0.0f}, // Move
        {Curve, 12, 90.0f, 0.0f, 0.0f}, // Curve
        {FireFan, 0, 1.0f, 0.0f, 0.014f}, // FireAimed
        {Curve, 12, 90.0f, 0.0f, 0.0f}, // Curve
    };
    inline constexpr Command SpiralCommands[] = {
        {ShotLook, 0, 1.0f, 3.0f, 0.0f}, // ShotLook
        {Move, 42, -0.046f, 0.0f, 0.0f}, // Move
        {Curve, 24, 180.0f, 0.0f, 0.0f}, // Curve
        {Move, 0, 0.032f, 0.0f, 0.0f}, // Move
        {Curve, 24, 180.0f, 0.0f, 0.0f}, // Curve
        {FireFan, 0, 1.0f, 0.0f, 0.014f}, // FireAimed
        {Move, 0, -0.02f, 0.0f, 0.0f}, // Move
        {Curve, 24, 180.0f, 0.0f, 0.0f}, // Curve
        {Move, 0, 0.012f, 0.0f, 0.0f}, // Move
        {Curve, 24, 180.0f, 0.0f, 0.0f}, // Curve
        {Weave, 12, 0.28f, 48.0f, 0.0f}, // Weave
        {Move, 0, -0.05f, 0.0f, 0.0f}, // Move
    };

    /** @brief スクリプト番号順の行動スクリプト一覧 */
    inline constexpr Definition Scripts[] = {
        {ArcEasyCommands, 5, 2, 100, 0},
        {ArcNormalCommands, 5, 2, 100, 0},
        {ArcHardCommands, 5, 2, 100, 1},
        {StopFanEasyCommands, 8, 9, 300, 0},
        {StopFanNormalCommands, 10, 9, 300, 0},
        {StopFanHardCommands, 12, 9, 300, 3},
        {WaveEasyCommands, 1, 2, 100, 0},
        {WaveNormalCommands, 5, 2, 100, 0},
        {WaveHardCommands, 5, 2, 100, 1},
        {TurretEasyCommands, 10, 70, 5000, 0},
        {TurretNormalCommands, 14, 70, 8000, 0},
        {TurretHardCommands, 16, 70, 10000, 8},
        {TwinTurretHardCommands, 10, 70, 8000, 5},
        {PincerEasyCommands, 5, 2, 100, 0},
        {RingDropEasyCommands, 10, 9, 300, 0},
        {SweeperEasyCommands, 6, 9, 300, 0},
        {SquareCoreEasyCommands, 15, 70, 6000, 0},
        {PincerNormalCommands, 5, 2, 100, 0},
        {RingDropNormalCommands, 10, 9, 300, 0},
        {SweeperNormalCommands, 6, 9, 300, 0},
        {SquareCoreNormalCommands, 15, 70, 9000, 0},
        {PincerHardCommands, 5, 2, 100, 1},
        {RingDropHardCommands, 12, 9, 300, 3},
        {SweeperHardCommands, 6, 9, 300, 1},
        {SquareCoreHardCommands, 15, 70, 12000, 8},
        {GullEasyCommands, 3, 2, 100, 0},
        {SpinnerEasyCommands, 7, 24, 800, 0},
        {SeaRiseEasyCommands, 7, 9, 300, 0},
        {MaelstromEasyCommands, 15, 70, 6000, 0},
        {GullNormalCommands, 5, 2, 100, 0},
        {SpinnerNormalCommands, 7, 24, 800, 0},
        {SeaRiseNormalCommands, 9, 9, 300, 0},
        {MaelstromNormalCommands, 15, 70, 10000, 0},
        {GullHardCommands, 5, 2, 100, 1},
        {SpinnerHardCommands, 7, 24, 800, 3},
        {SeaRiseHardCommands, 9, 9, 300, 2},
        {MaelstromHardCommands, 15, 70, 13000, 8},
        {GunshipEasyCommands, 10, 24, 800, 0},
        {StraferEasyCommands, 7, 9, 300, 0},
        {BomberEasyCommands, 8, 24, 1000, 0},
        {InterceptorEasyCommands, 16, 70, 7000, 0},
        {GunshipNormalCommands, 12, 24, 800, 0},
        {StraferNormalCommands, 7, 9, 300, 0},
        {BomberNormalCommands, 9, 24, 1000, 0},
        {InterceptorNormalCommands, 18, 70, 11000, 0},
        {GunshipHardCommands, 14, 24, 800, 3},
        {StraferHardCommands, 8, 9, 300, 1},
        {BomberHardCommands, 10, 24, 1000, 5},
        {InterceptorHardCommands, 19, 70, 14000, 8},
        {SentinelEasyCommands, 10, 24, 900, 0},
        {WardenEasyCommands, 25, 70, 8000, 0},
        {SentinelNormalCommands, 10, 24, 900, 0},
        {WardenNormalCommands, 27, 70, 13000, 0},
        {SentinelHardCommands, 10, 24, 900, 4},
        {WardenHardCommands, 29, 70, 16000, 10},
        {CometCommands, 6, 2, 100, 0},
        {SandForkCommands, 6, 2, 100, 0},
        {WakeCommands, 9, 2, 100, 0},
        {SlipstreamCommands, 5, 2, 100, 0},
        {ForkLightningCommands, 9, 2, 100, 0},
        {CircleCommands, 7, 2, 100, 0},
        {SplitCommands, 4, 2, 100, 0},
        {UTurnCommands, 7, 2, 100, 0},
        {LoopCommands, 8, 2, 100, 0},
        {SnakeCommands, 7, 2, 100, 0},
        {PassReturnCommands, 5, 2, 100, 0},
        {SpiralCommands, 12, 2, 100, 0},
    };
    inline constexpr int ScriptCount = 67;
}
