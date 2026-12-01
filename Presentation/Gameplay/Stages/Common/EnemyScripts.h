#pragma once

// 自動生成ファイル: 直接編集せず EnemyScripts.json を Tools/StageEditor.html で編集すること
// CommandとDefinitionの定義は SideScrollingShooterEnemies.h にある

namespace EnemyScript {
    inline constexpr Command ArcEasyCommands[] = {
        {Move, 45, -0.032f, -0.004f, 0.0f}, // Move
        {FireFan, 0, 1.0f, 0.0f, 0.012f}, // FireAimed
        {Move, 0, -0.03f, -0.012f, 0.0f}, // Move
    };
    inline constexpr Command ArcNormalCommands[] = {
        {Move, 45, -0.032f, -0.004f, 0.0f}, // Move
        {FireFan, 0, 1.0f, 0.0f, 0.016f}, // FireAimed
        {Move, 0, -0.034f, -0.012f, 0.0f}, // Move
    };
    inline constexpr Command ArcHardCommands[] = {
        {Move, 45, -0.032f, -0.004f, 0.0f}, // Move
        {FireFan, 0, 3.0f, 24.0f, 0.018f}, // FireFan
        {Move, 0, -0.036f, -0.012f, 0.0f}, // Move
    };
    inline constexpr Command StopFanEasyCommands[] = {
        {Move, 50, -0.028f, 0.0f, 0.0f}, // Move
        {Move, 20, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 3.0f, 30.0f, 0.012f}, // FireFan
        {Move, 50, 0.0f, 0.0f, 0.0f}, // Wait
        {Move, 0, 0.0f, 0.02f, 0.0f}, // Move
    };
    inline constexpr Command StopFanNormalCommands[] = {
        {Move, 50, -0.028f, 0.0f, 0.0f}, // Move
        {Move, 20, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 5.0f, 40.0f, 0.015f}, // FireFan
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 5.0f, 40.0f, 0.019f}, // FireFan
        {Move, 40, 0.0f, 0.0f, 0.0f}, // Wait
        {Move, 0, 0.0f, 0.02f, 0.0f}, // Move
    };
    inline constexpr Command StopFanHardCommands[] = {
        {Move, 50, -0.028f, 0.0f, 0.0f}, // Move
        {Move, 15, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 7.0f, 50.0f, 0.016f}, // FireFan
        {Move, 20, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 7.0f, 50.0f, 0.021f}, // FireFan
        {Move, 20, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 7.0f, 50.0f, 0.026f}, // FireFan
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {Move, 0, 0.0f, 0.024f, 0.0f}, // Move
    };
    inline constexpr Command WaveEasyCommands[] = {
        {Sine, 420, -0.014f, 0.3f, 140.0f}, // Sine
    };
    inline constexpr Command WaveNormalCommands[] = {
        {Sine, 90, -0.014f, 0.3f, 140.0f}, // Sine
        {FireFan, 0, 1.0f, 0.0f, 0.014f}, // FireAimed
        {Sine, 330, -0.014f, 0.3f, 140.0f}, // Sine
    };
    inline constexpr Command WaveHardCommands[] = {
        {Sine, 90, -0.015f, 0.3f, 140.0f}, // Sine
        {FireFan, 0, 3.0f, 20.0f, 0.017f}, // FireFan
        {Sine, 330, -0.015f, 0.3f, 140.0f}, // Sine
    };
    inline constexpr Command TurretEasyCommands[] = {
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 6.0f, 0.01f, 0.0f}, // FireRing
        {Turn, 0, 15.0f, 0.0f, 0.0f}, // Turn
        {Move, 14, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 1.0f, 24.0f, 0.0f}, // Repeat
        {FireFan, 0, 1.0f, 0.0f, 0.013f}, // FireAimed
        {Move, 40, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 5.0f, 3.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command TurretNormalCommands[] = {
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 10.0f, 0.011f, 0.0f}, // FireRing
        {Turn, 0, 9.0f, 0.0f, 0.0f}, // Turn
        {Move, 8, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 1.0f, 19.0f, 0.0f}, // Repeat
        {FireFan, 0, 5.0f, 30.0f, 0.018f}, // FireFan
        {Move, 25, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 5.0f, 4.0f, 0.0f}, // Repeat
        {FireRing, 0, 10.0f, 0.011f, 0.0f}, // FireRing
        {Turn, 0, -9.0f, 0.0f, 0.0f}, // Turn
        {Move, 8, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 8.0f, 19.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command TurretHardCommands[] = {
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 10.0f, 0.011f, 0.0f}, // FireRing
        {FireRing, 0, 10.0f, 0.015f, 0.0f}, // FireRing
        {Turn, 0, 8.0f, 0.0f, 0.0f}, // Turn
        {Move, 10, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 1.0f, 15.0f, 0.0f}, // Repeat
        {FireFan, 0, 7.0f, 40.0f, 0.02f}, // FireFan
        {Move, 20, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 6.0f, 5.0f, 0.0f}, // Repeat
        {FireRing, 0, 10.0f, 0.011f, 0.0f}, // FireRing
        {FireRing, 0, 10.0f, 0.015f, 0.0f}, // FireRing
        {Turn, 0, -8.0f, 0.0f, 0.0f}, // Turn
        {Move, 10, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 9.0f, 15.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command TwinTurretHardCommands[] = {
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 10.0f, 0.012f, 0.0f}, // FireRing
        {Turn, 0, 7.0f, 0.0f, 0.0f}, // Turn
        {Move, 10, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 1.0f, 29.0f, 0.0f}, // Repeat
        {FireFan, 0, 5.0f, 30.0f, 0.02f}, // FireFan
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 5.0f, 3.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command PincerEasyCommands[] = {
        {Move, 40, -0.03f, -0.01f, 0.0f}, // Move
        {FireFan, 0, 2.0f, 20.0f, 0.013f}, // FireFan
        {Move, 0, -0.035f, 0.012f, 0.0f}, // Move
    };
    inline constexpr Command RingDropEasyCommands[] = {
        {Move, 60, -0.025f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 8.0f, 0.01f, 0.0f}, // FireRing
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRing, 0, 8.0f, 0.01f, 22.5f}, // FireRing
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {Move, 0, -0.02f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command SweeperEasyCommands[] = {
        {Move, 40, -0.03f, 0.0f, 0.0f}, // Move
        {FireFan, 0, 1.0f, 0.0f, 0.014f}, // FireAimed
        {Move, 10, 0.0f, -0.012f, 0.0f}, // Move
        {Repeat, 0, 1.0f, 6.0f, 0.0f}, // Repeat
        {Move, 0, -0.03f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command SquareCoreEasyCommands[] = {
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 4.0f, 0.012f, 0.0f}, // FireRing
        {Turn, 0, 11.0f, 0.0f, 0.0f}, // Turn
        {Move, 7, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 1.0f, 28.0f, 0.0f}, // Repeat
        {FireFan, 0, 4.0f, 50.0f, 0.013f}, // FireFan
        {Move, 40, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 5.0f, 4.0f, 0.0f}, // Repeat
        {FireRing, 0, 10.0f, 0.01f, 0.0f}, // FireRing
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRing, 0, 10.0f, 0.01f, 18.0f}, // FireRing
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 8.0f, 4.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command PincerNormalCommands[] = {
        {Move, 40, -0.03f, -0.01f, 0.0f}, // Move
        {FireFan, 0, 4.0f, 30.0f, 0.016f}, // FireFan
        {Move, 0, -0.035f, 0.012f, 0.0f}, // Move
    };
    inline constexpr Command RingDropNormalCommands[] = {
        {Move, 60, -0.025f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 12.0f, 0.012f, 0.0f}, // FireRing
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRing, 0, 12.0f, 0.012f, 15.0f}, // FireRing
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {Move, 0, -0.02f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command SweeperNormalCommands[] = {
        {Move, 40, -0.03f, 0.0f, 0.0f}, // Move
        {FireFan, 0, 1.0f, 0.0f, 0.018f}, // FireAimed
        {Move, 10, 0.0f, -0.012f, 0.0f}, // Move
        {Repeat, 0, 1.0f, 9.0f, 0.0f}, // Repeat
        {Move, 0, -0.03f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command SquareCoreNormalCommands[] = {
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 4.0f, 0.014f, 0.0f}, // FireRing
        {Turn, 0, 11.0f, 0.0f, 0.0f}, // Turn
        {Move, 5, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 1.0f, 40.0f, 0.0f}, // Repeat
        {FireFan, 0, 6.0f, 60.0f, 0.015f}, // FireFan
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 5.0f, 4.0f, 0.0f}, // Repeat
        {FireRing, 0, 16.0f, 0.011f, 0.0f}, // FireRing
        {Move, 20, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRing, 0, 16.0f, 0.011f, 11.25f}, // FireRing
        {Move, 20, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 8.0f, 4.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command PincerHardCommands[] = {
        {Move, 40, -0.03f, -0.01f, 0.0f}, // Move
        {FireFan, 0, 6.0f, 40.0f, 0.019f}, // FireFan
        {Move, 0, -0.035f, 0.012f, 0.0f}, // Move
    };
    inline constexpr Command RingDropHardCommands[] = {
        {Move, 60, -0.025f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 16.0f, 0.013f, 0.0f}, // FireRing
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRing, 0, 16.0f, 0.013f, 11.25f}, // FireRing
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRing, 0, 16.0f, 0.016f, 0.0f}, // FireRing
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {Move, 0, -0.02f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command SweeperHardCommands[] = {
        {Move, 40, -0.03f, 0.0f, 0.0f}, // Move
        {FireFan, 0, 3.0f, 16.0f, 0.02f}, // FireFan
        {Move, 10, 0.0f, -0.012f, 0.0f}, // Move
        {Repeat, 0, 1.0f, 11.0f, 0.0f}, // Repeat
        {Move, 0, -0.03f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command SquareCoreHardCommands[] = {
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 6.0f, 0.015f, 0.0f}, // FireRing
        {Turn, 0, 11.0f, 0.0f, 0.0f}, // Turn
        {Move, 4, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 1.0f, 50.0f, 0.0f}, // Repeat
        {FireFan, 0, 8.0f, 70.0f, 0.017f}, // FireFan
        {Move, 24, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 5.0f, 4.0f, 0.0f}, // Repeat
        {FireRing, 0, 20.0f, 0.012f, 0.0f}, // FireRing
        {Move, 16, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRing, 0, 20.0f, 0.012f, 9.0f}, // FireRing
        {Move, 16, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 8.0f, 4.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command GullEasyCommands[] = {
        {Move, 30, -0.03f, 0.0f, 0.0f}, // Move
        {Move, 12, 0.0f, 0.0f, 0.0f}, // Wait
        {Aim, 150, 0.022f, 0.0f, 0.0f}, // Aim
    };
    inline constexpr Command SpinnerEasyCommands[] = {
        {Move, 40, -0.03f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 3.0f, 0.01f, 0.0f}, // FireRing
        {Turn, 0, 17.0f, 0.0f, 0.0f}, // Turn
        {Move, 10, -0.006f, 0.0f, 0.0f}, // Move
        {Repeat, 0, 1.0f, 24.0f, 0.0f}, // Repeat
        {Move, 0, -0.02f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command SeaRiseEasyCommands[] = {
        {Move, 45, -0.03f, 0.016f, 0.0f}, // Move
        {Move, 15, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 3.0f, 30.0f, 0.013f}, // FireFan
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {Move, 0, -0.02f, -0.02f, 0.0f}, // Move
    };
    inline constexpr Command MaelstromEasyCommands[] = {
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 5.0f, 0.011f, 0.0f}, // FireRing
        {FireRing, 0, 5.0f, 0.016f, 10.0f}, // FireRing
        {Turn, 0, 13.0f, 0.0f, 0.0f}, // Turn
        {Move, 9, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 1.0f, 20.0f, 0.0f}, // Repeat
        {FireFan, 0, 5.0f, 40.0f, 0.014f}, // FireFan
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 6.0f, 4.0f, 0.0f}, // Repeat
        {FireRing, 0, 12.0f, 0.009f, 0.0f}, // FireRing
        {Turn, 0, 5.0f, 0.0f, 0.0f}, // Turn
        {Move, 24, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 9.0f, 7.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command GullNormalCommands[] = {
        {Move, 30, -0.03f, 0.0f, 0.0f}, // Move
        {Move, 12, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 1.0f, 0.0f, 0.016f}, // FireAimed
        {Aim, 150, 0.026f, 0.0f, 0.0f}, // Aim
    };
    inline constexpr Command SpinnerNormalCommands[] = {
        {Move, 40, -0.03f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 4.0f, 0.012f, 0.0f}, // FireRing
        {Turn, 0, 19.0f, 0.0f, 0.0f}, // Turn
        {Move, 10, -0.006f, 0.0f, 0.0f}, // Move
        {Repeat, 0, 1.0f, 30.0f, 0.0f}, // Repeat
        {Move, 0, -0.02f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command SeaRiseNormalCommands[] = {
        {Move, 45, -0.03f, 0.016f, 0.0f}, // Move
        {Move, 15, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 5.0f, 40.0f, 0.016f}, // FireFan
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 5.0f, 40.0f, 0.019f}, // FireFan
        {Move, 20, 0.0f, 0.0f, 0.0f}, // Wait
        {Move, 0, -0.02f, -0.02f, 0.0f}, // Move
    };
    inline constexpr Command MaelstromNormalCommands[] = {
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 7.0f, 0.011f, 0.0f}, // FireRing
        {FireRing, 0, 7.0f, 0.016f, 10.0f}, // FireRing
        {Turn, 0, 13.0f, 0.0f, 0.0f}, // Turn
        {Move, 7, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 1.0f, 26.0f, 0.0f}, // Repeat
        {FireFan, 0, 7.0f, 50.0f, 0.017f}, // FireFan
        {Move, 22, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 6.0f, 4.0f, 0.0f}, // Repeat
        {FireRing, 0, 18.0f, 0.009f, 0.0f}, // FireRing
        {Turn, 0, 5.0f, 0.0f, 0.0f}, // Turn
        {Move, 18, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 9.0f, 7.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command GullHardCommands[] = {
        {Move, 30, -0.03f, 0.0f, 0.0f}, // Move
        {Move, 12, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 3.0f, 20.0f, 0.018f}, // FireFan
        {Aim, 150, 0.03f, 0.0f, 0.0f}, // Aim
    };
    inline constexpr Command SpinnerHardCommands[] = {
        {Move, 40, -0.03f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 5.0f, 0.013f, 0.0f}, // FireRing
        {Turn, 0, 23.0f, 0.0f, 0.0f}, // Turn
        {Move, 10, -0.006f, 0.0f, 0.0f}, // Move
        {Repeat, 0, 1.0f, 36.0f, 0.0f}, // Repeat
        {Move, 0, -0.02f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command SeaRiseHardCommands[] = {
        {Move, 45, -0.03f, 0.016f, 0.0f}, // Move
        {Move, 15, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRing, 0, 12.0f, 0.012f, 0.0f}, // FireRing
        {Move, 30, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 7.0f, 40.0f, 0.021f}, // FireFan
        {Move, 20, 0.0f, 0.0f, 0.0f}, // Wait
        {Move, 0, -0.02f, -0.02f, 0.0f}, // Move
    };
    inline constexpr Command MaelstromHardCommands[] = {
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 8.0f, 0.011f, 0.0f}, // FireRing
        {FireRing, 0, 8.0f, 0.016f, 10.0f}, // FireRing
        {Turn, 0, 13.0f, 0.0f, 0.0f}, // Turn
        {Move, 7, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 1.0f, 30.0f, 0.0f}, // Repeat
        {FireFan, 0, 9.0f, 60.0f, 0.019f}, // FireFan
        {Move, 18, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 6.0f, 4.0f, 0.0f}, // Repeat
        {FireRing, 0, 22.0f, 0.009f, 0.0f}, // FireRing
        {Turn, 0, 5.0f, 0.0f, 0.0f}, // Turn
        {Move, 16, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 9.0f, 7.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command GunshipEasyCommands[] = {
        {Move, 50, -0.028f, 0.0f, 0.0f}, // Move
        {FireFan, 0, 3.0f, 30.0f, 0.012f}, // FireFan
        {FireFan, 0, 3.0f, 30.0f, 0.016f}, // FireFan
        {Move, 50, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 3.0f, 30.0f, 0.012f}, // FireFan
        {FireFan, 0, 3.0f, 30.0f, 0.016f}, // FireFan
        {Move, 40, 0.0f, 0.0f, 0.0f}, // Wait
        {Move, 0, -0.02f, 0.012f, 0.0f}, // Move
    };
    inline constexpr Command StraferEasyCommands[] = {
        {Move, 25, -0.04f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 1.0f, 0.022f, 180.0f}, // FireRing
        {FireRing, 0, 1.0f, 0.014f, 180.0f}, // FireRing
        {Move, 10, 0.0f, -0.02f, 0.0f}, // Move
        {Repeat, 0, 1.0f, 12.0f, 0.0f}, // Repeat
        {Move, 0, -0.03f, -0.02f, 0.0f}, // Move
    };
    inline constexpr Command BomberEasyCommands[] = {
        {Move, 30, -0.03f, 0.0f, 0.0f}, // Move
        {FireFan, 0, 3.0f, 15.0f, 0.012f}, // FireFan
        {FireFan, 0, 3.0f, 15.0f, 0.016f}, // FireFan
        {Move, 55, -0.006f, 0.0f, 0.0f}, // Move
        {Repeat, 0, 1.0f, 4.0f, 0.0f}, // Repeat
        {Move, 0, -0.02f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command InterceptorEasyCommands[] = {
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 5.0f, 0.012f, 0.0f}, // FireRing
        {FireRing, 0, 5.0f, 0.016f, 0.0f}, // FireRing
        {Turn, 0, 7.0f, 0.0f, 0.0f}, // Turn
        {Move, 16, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 1.0f, 16.0f, 0.0f}, // Repeat
        {FireFan, 0, 3.0f, 30.0f, 0.012f}, // FireFan
        {FireFan, 0, 3.0f, 30.0f, 0.016f}, // FireFan
        {Move, 34, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 6.0f, 5.0f, 0.0f}, // Repeat
        {FireRing, 0, 16.0f, 0.008f, 0.0f}, // FireRing
        {Turn, 0, 7.5f, 0.0f, 0.0f}, // Turn
        {Move, 22, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 10.0f, 7.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command GunshipNormalCommands[] = {
        {Move, 50, -0.028f, 0.0f, 0.0f}, // Move
        {FireFan, 0, 3.0f, 30.0f, 0.013f}, // FireFan
        {FireFan, 0, 3.0f, 30.0f, 0.017f}, // FireFan
        {FireFan, 0, 3.0f, 30.0f, 0.021f}, // FireFan
        {Move, 50, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 5.0f, 40.0f, 0.013f}, // FireFan
        {FireFan, 0, 5.0f, 40.0f, 0.017f}, // FireFan
        {FireFan, 0, 5.0f, 40.0f, 0.021f}, // FireFan
        {Move, 40, 0.0f, 0.0f, 0.0f}, // Wait
        {Move, 0, -0.02f, 0.012f, 0.0f}, // Move
    };
    inline constexpr Command StraferNormalCommands[] = {
        {Move, 25, -0.04f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 1.0f, 0.022f, 180.0f}, // FireRing
        {FireRing, 0, 1.0f, 0.014f, 180.0f}, // FireRing
        {Move, 8, 0.0f, -0.02f, 0.0f}, // Move
        {Repeat, 0, 1.0f, 16.0f, 0.0f}, // Repeat
        {Move, 0, -0.03f, -0.02f, 0.0f}, // Move
    };
    inline constexpr Command BomberNormalCommands[] = {
        {Move, 30, -0.03f, 0.0f, 0.0f}, // Move
        {FireFan, 0, 3.0f, 15.0f, 0.013f}, // FireFan
        {FireFan, 0, 3.0f, 15.0f, 0.017f}, // FireFan
        {FireFan, 0, 3.0f, 15.0f, 0.021f}, // FireFan
        {Move, 45, -0.006f, 0.0f, 0.0f}, // Move
        {Repeat, 0, 1.0f, 5.0f, 0.0f}, // Repeat
        {Move, 0, -0.02f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command InterceptorNormalCommands[] = {
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 6.0f, 0.013f, 0.0f}, // FireRing
        {FireRing, 0, 6.0f, 0.017f, 0.0f}, // FireRing
        {FireRing, 0, 6.0f, 0.021f, 0.0f}, // FireRing
        {Turn, 0, 7.0f, 0.0f, 0.0f}, // Turn
        {Move, 12, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 1.0f, 20.0f, 0.0f}, // Repeat
        {FireFan, 0, 5.0f, 40.0f, 0.013f}, // FireFan
        {FireFan, 0, 5.0f, 40.0f, 0.017f}, // FireFan
        {FireFan, 0, 5.0f, 40.0f, 0.021f}, // FireFan
        {Move, 26, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 7.0f, 5.0f, 0.0f}, // Repeat
        {FireRing, 0, 22.0f, 0.008f, 0.0f}, // FireRing
        {Turn, 0, 7.5f, 0.0f, 0.0f}, // Turn
        {Move, 16, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 12.0f, 7.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command GunshipHardCommands[] = {
        {Move, 50, -0.028f, 0.0f, 0.0f}, // Move
        {FireFan, 0, 5.0f, 40.0f, 0.013f}, // FireFan
        {FireFan, 0, 5.0f, 40.0f, 0.017f}, // FireFan
        {FireFan, 0, 5.0f, 40.0f, 0.021f}, // FireFan
        {FireFan, 0, 5.0f, 40.0f, 0.025f}, // FireFan
        {Move, 50, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 5.0f, 40.0f, 0.013f}, // FireFan
        {FireFan, 0, 5.0f, 40.0f, 0.017f}, // FireFan
        {FireFan, 0, 5.0f, 40.0f, 0.021f}, // FireFan
        {FireFan, 0, 5.0f, 40.0f, 0.025f}, // FireFan
        {Move, 40, 0.0f, 0.0f, 0.0f}, // Wait
        {Move, 0, -0.02f, 0.012f, 0.0f}, // Move
    };
    inline constexpr Command StraferHardCommands[] = {
        {Move, 25, -0.04f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 1.0f, 0.022f, 180.0f}, // FireRing
        {FireRing, 0, 1.0f, 0.014f, 180.0f}, // FireRing
        {FireRing, 0, 2.0f, 0.018f, 165.0f}, // FireRing
        {Move, 7, 0.0f, -0.02f, 0.0f}, // Move
        {Repeat, 0, 1.0f, 18.0f, 0.0f}, // Repeat
        {Move, 0, -0.03f, -0.02f, 0.0f}, // Move
    };
    inline constexpr Command BomberHardCommands[] = {
        {Move, 30, -0.03f, 0.0f, 0.0f}, // Move
        {FireFan, 0, 3.0f, 15.0f, 0.013f}, // FireFan
        {FireFan, 0, 3.0f, 15.0f, 0.017f}, // FireFan
        {FireFan, 0, 3.0f, 15.0f, 0.021f}, // FireFan
        {FireFan, 0, 3.0f, 15.0f, 0.025f}, // FireFan
        {Move, 40, -0.006f, 0.0f, 0.0f}, // Move
        {Repeat, 0, 1.0f, 6.0f, 0.0f}, // Repeat
        {Move, 0, -0.02f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command InterceptorHardCommands[] = {
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 7.0f, 0.013f, 0.0f}, // FireRing
        {FireRing, 0, 7.0f, 0.017f, 0.0f}, // FireRing
        {FireRing, 0, 7.0f, 0.021f, 0.0f}, // FireRing
        {Turn, 0, 7.0f, 0.0f, 0.0f}, // Turn
        {Move, 11, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 1.0f, 24.0f, 0.0f}, // Repeat
        {FireFan, 0, 7.0f, 50.0f, 0.013f}, // FireFan
        {FireFan, 0, 7.0f, 50.0f, 0.017f}, // FireFan
        {FireFan, 0, 7.0f, 50.0f, 0.021f}, // FireFan
        {FireFan, 0, 7.0f, 50.0f, 0.025f}, // FireFan
        {Move, 22, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 7.0f, 5.0f, 0.0f}, // Repeat
        {FireRing, 0, 26.0f, 0.008f, 0.0f}, // FireRing
        {Turn, 0, 7.5f, 0.0f, 0.0f}, // Turn
        {Move, 14, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 13.0f, 7.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command SentinelEasyCommands[] = {
        {Move, 50, -0.028f, 0.0f, 0.0f}, // Move
        {FireFan, 0, 3.0f, 30.0f, 0.014f}, // FireFan
        {Move, 28, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 2.0f, 24.0f, 0.014f}, // FireFan
        {Move, 28, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRing, 0, 8.0f, 0.01f, 0.0f}, // FireRing
        {Move, 36, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 1.0f, 1.0f, 0.0f}, // Repeat
        {Move, 0, -0.02f, 0.015f, 0.0f}, // Move
    };
    inline constexpr Command WardenEasyCommands[] = {
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 5.0f, 0.011f, 0.0f}, // FireRing
        {Turn, 0, 9.0f, 0.0f, 0.0f}, // Turn
        {Move, 10, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 1.0f, 18.0f, 0.0f}, // Repeat
        {FireFan, 0, 5.0f, 40.0f, 0.015f}, // FireFan
        {Move, 20, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 4.0f, 40.0f, 0.015f}, // FireFan
        {Move, 20, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 5.0f, 3.0f, 0.0f}, // Repeat
        {FireRing, 0, 12.0f, 0.01f, 0.0f}, // FireRing
        {Move, 24, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRing, 0, 12.0f, 0.01f, 15.0f}, // FireRing
        {Move, 24, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 10.0f, 3.0f, 0.0f}, // Repeat
        {FireRing, 0, 5.0f, 0.011f, 0.0f}, // FireRing
        {Turn, 0, -9.0f, 0.0f, 0.0f}, // Turn
        {Move, 10, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 15.0f, 18.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command SentinelNormalCommands[] = {
        {Move, 50, -0.028f, 0.0f, 0.0f}, // Move
        {FireFan, 0, 5.0f, 40.0f, 0.017f}, // FireFan
        {Move, 22, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 4.0f, 36.0f, 0.017f}, // FireFan
        {Move, 22, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRing, 0, 12.0f, 0.012f, 0.0f}, // FireRing
        {Move, 28, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 1.0f, 1.0f, 0.0f}, // Repeat
        {Move, 0, -0.02f, 0.015f, 0.0f}, // Move
    };
    inline constexpr Command WardenNormalCommands[] = {
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 6.0f, 0.011f, 0.0f}, // FireRing
        {FireRing, 0, 6.0f, 0.016f, 0.0f}, // FireRing
        {Turn, 0, 9.0f, 0.0f, 0.0f}, // Turn
        {Move, 8, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 1.0f, 22.0f, 0.0f}, // Repeat
        {FireFan, 0, 7.0f, 50.0f, 0.018f}, // FireFan
        {Move, 16, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 6.0f, 50.0f, 0.018f}, // FireFan
        {Move, 16, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 6.0f, 3.0f, 0.0f}, // Repeat
        {FireRing, 0, 18.0f, 0.011f, 0.0f}, // FireRing
        {Move, 18, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRing, 0, 18.0f, 0.011f, 10.0f}, // FireRing
        {Move, 18, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 11.0f, 3.0f, 0.0f}, // Repeat
        {FireRing, 0, 6.0f, 0.011f, 0.0f}, // FireRing
        {FireRing, 0, 6.0f, 0.016f, 0.0f}, // FireRing
        {Turn, 0, -9.0f, 0.0f, 0.0f}, // Turn
        {Move, 8, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 16.0f, 22.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };
    inline constexpr Command SentinelHardCommands[] = {
        {Move, 50, -0.028f, 0.0f, 0.0f}, // Move
        {FireFan, 0, 7.0f, 50.0f, 0.019f}, // FireFan
        {Move, 18, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 6.0f, 48.0f, 0.019f}, // FireFan
        {Move, 18, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRing, 0, 16.0f, 0.013f, 0.0f}, // FireRing
        {Move, 24, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 1.0f, 1.0f, 0.0f}, // Repeat
        {Move, 0, -0.02f, 0.015f, 0.0f}, // Move
    };
    inline constexpr Command WardenHardCommands[] = {
        {Move, 60, -0.02f, 0.0f, 0.0f}, // Move
        {FireRing, 0, 6.0f, 0.011f, 0.0f}, // FireRing
        {FireRing, 0, 6.0f, 0.015f, 0.0f}, // FireRing
        {FireRing, 0, 6.0f, 0.019f, 0.0f}, // FireRing
        {Turn, 0, 9.0f, 0.0f, 0.0f}, // Turn
        {Move, 9, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 1.0f, 26.0f, 0.0f}, // Repeat
        {FireFan, 0, 9.0f, 60.0f, 0.02f}, // FireFan
        {Move, 14, 0.0f, 0.0f, 0.0f}, // Wait
        {FireFan, 0, 8.0f, 60.0f, 0.02f}, // FireFan
        {Move, 14, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 7.0f, 3.0f, 0.0f}, // Repeat
        {FireRing, 0, 22.0f, 0.012f, 0.0f}, // FireRing
        {Move, 16, 0.0f, 0.0f, 0.0f}, // Wait
        {FireRing, 0, 22.0f, 0.012f, 8.181818181818182f}, // FireRing
        {Move, 16, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 12.0f, 3.0f, 0.0f}, // Repeat
        {FireRing, 0, 6.0f, 0.011f, 0.0f}, // FireRing
        {FireRing, 0, 6.0f, 0.015f, 0.0f}, // FireRing
        {FireRing, 0, 6.0f, 0.019f, 0.0f}, // FireRing
        {Turn, 0, -9.0f, 0.0f, 0.0f}, // Turn
        {Move, 9, 0.0f, 0.0f, 0.0f}, // Wait
        {Repeat, 0, 17.0f, 26.0f, 0.0f}, // Repeat
        {Move, 0, -0.008f, 0.0f, 0.0f}, // Move
    };

    /** @brief スクリプト番号順の行動スクリプト一覧 */
    inline constexpr Definition Scripts[] = {
        {ArcEasyCommands, 3, 8, 100, 0},
        {ArcNormalCommands, 3, 8, 100, 0},
        {ArcHardCommands, 3, 8, 100, 1},
        {StopFanEasyCommands, 5, 30, 300, 0},
        {StopFanNormalCommands, 7, 30, 300, 0},
        {StopFanHardCommands, 9, 30, 300, 3},
        {WaveEasyCommands, 1, 8, 100, 0},
        {WaveNormalCommands, 3, 8, 100, 0},
        {WaveHardCommands, 3, 8, 100, 1},
        {TurretEasyCommands, 9, 400, 5000, 0},
        {TurretNormalCommands, 13, 600, 8000, 0},
        {TurretHardCommands, 15, 600, 10000, 8},
        {TwinTurretHardCommands, 9, 400, 8000, 5},
        {PincerEasyCommands, 3, 8, 100, 0},
        {RingDropEasyCommands, 6, 30, 300, 0},
        {SweeperEasyCommands, 5, 30, 300, 0},
        {SquareCoreEasyCommands, 14, 500, 6000, 0},
        {PincerNormalCommands, 3, 8, 100, 0},
        {RingDropNormalCommands, 6, 30, 300, 0},
        {SweeperNormalCommands, 5, 30, 300, 0},
        {SquareCoreNormalCommands, 14, 700, 9000, 0},
        {PincerHardCommands, 3, 8, 100, 1},
        {RingDropHardCommands, 8, 30, 300, 3},
        {SweeperHardCommands, 5, 30, 300, 1},
        {SquareCoreHardCommands, 14, 700, 12000, 8},
        {GullEasyCommands, 3, 8, 100, 0},
        {SpinnerEasyCommands, 6, 100, 800, 0},
        {SeaRiseEasyCommands, 5, 30, 300, 0},
        {MaelstromEasyCommands, 14, 500, 6000, 0},
        {GullNormalCommands, 4, 8, 100, 0},
        {SpinnerNormalCommands, 6, 100, 800, 0},
        {SeaRiseNormalCommands, 7, 30, 300, 0},
        {MaelstromNormalCommands, 14, 750, 10000, 0},
        {GullHardCommands, 4, 8, 100, 1},
        {SpinnerHardCommands, 6, 100, 800, 3},
        {SeaRiseHardCommands, 7, 30, 300, 2},
        {MaelstromHardCommands, 14, 750, 13000, 8},
        {GunshipEasyCommands, 8, 100, 800, 0},
        {StraferEasyCommands, 6, 30, 300, 0},
        {BomberEasyCommands, 6, 140, 1000, 0},
        {InterceptorEasyCommands, 15, 600, 7000, 0},
        {GunshipNormalCommands, 10, 100, 800, 0},
        {StraferNormalCommands, 6, 30, 300, 0},
        {BomberNormalCommands, 7, 140, 1000, 0},
        {InterceptorNormalCommands, 17, 850, 11000, 0},
        {GunshipHardCommands, 12, 100, 800, 3},
        {StraferHardCommands, 7, 30, 300, 1},
        {BomberHardCommands, 8, 140, 1000, 5},
        {InterceptorHardCommands, 18, 850, 14000, 8},
        {SentinelEasyCommands, 9, 110, 900, 0},
        {WardenEasyCommands, 20, 700, 8000, 0},
        {SentinelNormalCommands, 9, 110, 900, 0},
        {WardenNormalCommands, 22, 1000, 13000, 0},
        {SentinelHardCommands, 9, 110, 900, 4},
        {WardenHardCommands, 24, 1000, 16000, 10},
    };
    inline constexpr int ScriptCount = 55;
}
