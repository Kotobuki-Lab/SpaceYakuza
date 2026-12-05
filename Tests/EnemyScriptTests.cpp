#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <iterator>
#include <memory>
#include "../Engine/Graphics/Renderer.h"
#include "../Presentation/Gameplay/SideScrollingShooter.h"
#include "../Presentation/Gameplay/Stages/Common/StageDefinition.h"
#include "../Presentation/Gameplay/Stages/Stage1/Stage1Module.h"
#include "../Presentation/Gameplay/Stages/Stage1/Stage1EnemySheet.h"
#include "EnemyScriptParity.h"

/** @brief 敵の行動スクリプトの実行結果を検証する */
struct EnemyScriptTests {
    using Game = SideScrollingShooter;
    using Behavior = Game::ScriptedEnemyBehavior;

    /**
     * @brief 2Dのステージ1として最小限の状態を作る
     * @return 生成したゲーム
     */
    static std::unique_ptr<Game> MakeGame() {
        auto game = std::make_unique<Game>();
        game->m_stageNumber = 1;
        game->m_difficulty = Normal;
        game->m_stage = &Game::Stage1Module::Definition(Normal);
        return game;
    }

    /**
     * @brief 有効な敵弾の数を数える
     * @param game 対象のゲーム
     * @return 有効な敵弾の数
     */
    static int CountEnemyShots(const Game& game) {
        int count = 0;
        for (const auto& shot : game.m_shots) {
            if (shot.active && shot.enemy) ++count;
        }
        return count;
    }

    /**
     * @brief 浮動小数点数がほぼ等しいか判定する
     * @param a 比較する値
     * @param b 比較する値
     * @return 差が1e-4未満ならtrue
     */
    static bool Near(float a, float b) {
        return std::abs(a - b) < 1e-4f;
    }

    /** @brief 発射時の外観・判定半径と再出現時の初期化を確認する @return なし */
    static void CheckShotLook() {
        using namespace EnemyScript;
        auto game = MakeGame();
        Game::Enemy enemy {};
        enemy.x = 1.0f;
        // 同じフレームに外観を切り替え、各弾が発射時の設定を保持するか確認する
        constexpr Command shots[] = {{ShotLook, 0, 2, 5}, {FireRing, 0, 1, 0.01f},
            {ShotLook, 0, 4, 1}, {FireRing, 0, 1, 0.01f}};
        Behavior::Step(*game, enemy, {shots, 4});
        // 再利用した敵を初期化し、外観指定なしで炎を撃つ
        Behavior{}.ConfigureSpawn(*game, enemy, 0, 0, false, 0);
        Behavior::Step(*game, enemy, {shots + 1, 1});
        const auto& large = game->m_shots[0];
        const auto& needle = game->m_shots[1];
        const auto& flame = game->m_shots[2];
        assert(CountEnemyShots(*game) == 3);
        assert(large.shape == 2 && large.color == 5 && Near(large.hitRadius, 0.044f));
        assert(needle.shape == 4 && needle.color == 1 && Near(needle.hitRadius, 0.009f));
        assert(flame.shape == 0 && flame.color == 0 && Near(flame.hitRadius, 0.022f));
        assert(large.hitRadius > flame.hitRadius && flame.hitRadius > needle.hitRadius);
    }

    /** @brief MoveToが指定フレームで目的地へ着き、次のコマンドへ進むことを検証する @return なし */
    static void CheckMoveTo() {
        using namespace EnemyScript;
        static constexpr Command Commands[] = {
            {MoveTo, 10, 1.0f, 0.5f, 0.0f},
            {Move, 5, 0.0f, 0.0f, 0.0f}
        };
        const Definition script {Commands, 2, 10, 100};
        auto game = MakeGame();
        Game::Enemy enemy;
        enemy.x = 2.0f;

        // 10フレームで等速移動して目的地に着く
        for (int i = 0; i < 10; ++i) Behavior::Step(*game, enemy, script);
        assert(Near(enemy.x, 1.0f) && Near(enemy.y, 0.5f));
        assert(enemy.scriptPc == 0);

        // 次のフレームで待機へ進み、その場に留まる
        Behavior::Step(*game, enemy, script);
        assert(enemy.scriptPc == 1);
        assert(Near(enemy.x, 1.0f) && Near(enemy.y, 0.5f));
    }

    /** @brief Repeatが指定回数だけ戻り、発射コマンドがその回数撃つことを検証する @return なし */
    static void CheckRepeatAndRing() {
        using namespace EnemyScript;
        static constexpr Command Commands[] = {
            {FireRing, 0, 4.0f, 0.01f, 0.0f},
            {Move, 5, 0.0f, 0.0f, 0.0f},
            {Repeat, 0, 0.0f, 2.0f, 0.0f}
        };
        const Definition script {Commands, 3, 10, 100};
        auto game = MakeGame();
        Game::Enemy enemy;
        enemy.x = 1.0f;

        // 初回と2回の繰り返しで4発ずつ、合計12発を撃つ
        for (int i = 0; i < 40; ++i) Behavior::Step(*game, enemy, script);
        assert(CountEnemyShots(*game) == 12);
        assert(enemy.scriptPc == 3);
        assert(enemy.scriptLoop == 0);

        // 全周弾の1発目は右向き（0度）に飛ぶ
        bool foundRight = false;
        for (const auto& shot : game->m_shots) {
            if (shot.active && shot.enemy && Near(shot.vx, 0.01f) && Near(shot.vy, 0.0f)) foundRight = true;
        }
        assert(foundRight);
    }

    /** @brief FireFanの1発が自機方向へ飛ぶことを検証する @return なし */
    static void CheckAimedFan() {
        using namespace EnemyScript;
        static constexpr Command Commands[] = {
            {FireFan, 0, 1.0f, 0.0f, 0.02f}
        };
        const Definition script {Commands, 1, 10, 100};
        auto game = MakeGame();
        game->Player().m_playerX = -1.0f;
        game->Player().m_playerY = 0.25f;
        Game::Enemy enemy;
        enemy.x = 1.0f;
        enemy.y = 0.25f;

        // 自機は真左にいるため左向きに撃つ
        Behavior::Step(*game, enemy, script);
        assert(CountEnemyShots(*game) == 1);
        for (const auto& shot : game->m_shots) {
            if (!shot.active || !shot.enemy) continue;
            assert(Near(shot.vx, -0.02f) && Near(shot.vy, 0.0f));
        }
    }

    /** @brief 一周の間の速さと反転時の旋回方向を検証する @return なし */
    static void CheckCurve() {
        using namespace EnemyScript;
        constexpr Command commands[] = {{Move, 0, 0.02f, 0}, {Curve, 64, 360}};
        auto game = MakeGame();
        for (bool mirror : {false, true}) {
            Game::Enemy enemy {};
            enemy.scriptMirror = mirror;
            // 途中の速さと四分の一周の向き、一周後の速度を確かめる
            for (int frame = 1; frame <= 64; ++frame) {
                Behavior::Step(*game, enemy, {commands, 2});
                assert(Near(std::hypot(enemy.scriptVX, enemy.scriptVY), 0.02f));
                if (frame == 16) assert(Near(enemy.scriptVY, mirror ? -0.02f : 0.02f));
            }
            assert(Near(enemy.scriptVX, 0.02f) && Near(enemy.scriptVY, 0.0f));
        }
    }

    /** @brief Sineの上下移動と、終了後に画面外へ離脱することを検証する @return なし */
    static void CheckSineAndExit() {
        using namespace EnemyScript;
        static constexpr Command Commands[] = {
            {Sine, 40, -0.01f, 0.3f, 40.0f}
        };
        const Definition script {Commands, 1, 10, 100};
        auto game = MakeGame();
        Game::Enemy enemy;
        enemy.x = 1.0f;
        enemy.y = 0.1f;

        // 周期の1/4で振幅分だけ上にいる
        for (int i = 0; i < 10; ++i) Behavior::Step(*game, enemy, script);
        assert(Near(enemy.y, 0.4f));
        assert(Near(enemy.x, 0.9f));

        // 終了後もX速度を保って左へ進む
        for (int i = 0; i < 40; ++i) Behavior::Step(*game, enemy, script);
        assert(enemy.scriptPc == 1);
        assert(Near(enemy.x, 0.5f));
    }

    /** @brief 真上へ去る敵は左端に届かなくても画面外で消えることを検証する @return なし */
    static void CheckVerticalExit() {
        using namespace EnemyScript;
        static constexpr Command Commands[] = {{Move, 0, 0.0f, 0.05f, 0.0f}};
        const Definition script {Commands, 1, 10, 100};
        auto game = MakeGame();
        Game::Enemy enemy;
        enemy.active = true;
        enemy.x = 1.0f;

        // 高さ2.2を越えるまでは残り、越えたフレームで消える
        for (int i = 0; i < 44; ++i) Behavior::Step(*game, enemy, script);
        assert(enemy.active);
        for (int i = 0; i < 2; ++i) Behavior::Step(*game, enemy, script);
        assert(!enemy.active && enemy.x == 1.0f);
    }

    /** @brief 時間を使わない無限ループでも1フレームで処理が戻ることを検証する @return なし */
    static void CheckInstantLoopGuard() {
        using namespace EnemyScript;
        static constexpr Command Commands[] = {
            {FireRing, 0, 1.0f, 0.01f, 0.0f},
            {Repeat, 0, 0.0f, 0.0f, 0.0f}
        };
        const Definition script {Commands, 2, 10, 100};
        auto game = MakeGame();
        Game::Enemy enemy;
        enemy.x = 1.0f;

        // 16コマンドで打ち切るため、発射は8回だけ
        Behavior::Step(*game, enemy, script);
        assert(CountEnemyShots(*game) == 8);
    }

    /** @brief エディターのプレビュー(JS)とC++の実行結果が一致することを検証する @return なし */
    static void CheckParityWithEditorPreview() {
        namespace P = EnemyScript::Parity;
        const EnemyScript::Definition script {P::Commands, P::CommandCount, 1, 0};
        auto game = MakeGame();
        game->Player().m_playerX = P::PlayerX;
        game->Player().m_playerY = P::PlayerY;
        Game::Enemy enemy;
        enemy.x = P::StartX;
        enemy.y = P::StartY;
        enemy.scriptMirror = P::Mirror;

        // 毎フレームの座標がJSの結果と一致する（doubleとfloatの差は許容する）
        const auto close = [](float a, float b) { return std::abs(a - b) < 1e-3f; };
        for (const auto& point : P::Path) {
            Behavior::Step(*game, enemy, script);
            assert(close(enemy.x, point[0]) && close(enemy.y, point[1]));
        }

        // 発射した弾の位置と速度が発射順に一致する
        int index = 0;
        for (const auto& shot : game->m_shots) {
            if (!shot.active || !shot.enemy) continue;
            assert(index < std::size(P::Shots));
            const auto& expected = P::Shots[index++];
            assert(close(shot.x, expected[0]) && close(shot.y, expected[1]));
            assert(close(shot.vx, expected[2]) && close(shot.vy, expected[3]));
            assert(shot.shape == expected[4] && shot.color == expected[5]);
        }
        assert(index == static_cast<int>(std::size(P::Shots)));

        // 停止の最終フレームで自機を動かし、再発射時の標的選択まで検証する
        int age = 0;
        for (size_t sample = 0; sample < std::size(P::Ages); ++sample) {
            while (age < P::Ages[sample]) {
                if (age == 15) game->Player().m_playerY = P::ReaimPlayerY;
                game->TickShots();
                ++age;
            }
            // 分裂で空き枠が再利用されても、位置と有効弾数が全て一致する
            bool used[Game::ShotCapacity] {};
            int expectedCount = 0;
            for (const auto& path : P::Positions) {
                const auto& point = path[sample];
                if (point[0] == 999.0f) continue;
                ++expectedCount;
                const auto it = std::find_if(game->m_shots.begin(), game->m_shots.end(), [&](const auto& shot) {
                    return shot.active && !used[&shot - game->m_shots.data()] &&
                        close(shot.x, point[0]) && close(shot.y, point[1]);
                });
                assert(it != game->m_shots.end());
                used[it - game->m_shots.begin()] = true;
            }
            assert(CountEnemyShots(*game) == expectedCount);
        }
    }

    /** @brief 速度順の段撃ちが上下端で反射し、一度だけ分裂することを確認する @return なし */
    static void CheckShotMotions() {
        using namespace EnemyScript;
        constexpr Command commands[] = {{ShotPattern, 0, 1, 2}, {ShotSplit, 0, 2, 3}, {FireRing, 0, 1, 0.05f, 90}};
        auto game = MakeGame();
        Game::Enemy enemy {};
        enemy.x = 1;
        enemy.y = Game::Side2DPlayerMaxY - 0.01f;
        Behavior::Step(*game, enemy, {commands, 3, 1, 0});
        assert(CountEnemyShots(*game) == 2 && game->m_shots[1].vy > game->m_shots[0].vy);
        // 初回の反射と分裂後の非再帰性を実フレームで調べる
        game->TickShots();
        assert(game->m_shots[0].vy < 0 && game->m_shots[0].y < enemy.y);
        game->TickShots();
        assert(CountEnemyShots(*game) == 6);
        game->TickShots();
        game->TickShots();
        assert(CountEnemyShots(*game) == 6);
    }

    /** @brief 3Dでは2Dの横移動を奥行きへ読み替え、自機狙い弾が自機を通ることを検証する @return なし */
    static void CheckRailConversion() {
        using namespace EnemyScript;
        static constexpr Command Commands[] = {
            {MoveTo, 10, 1.0f, 0.5f, 0.0f},
            {FireFan, 0, 1.0f, 0.0f, 0.02f}
        };
        const Definition script {Commands, 2, 10, 100};
        auto game = MakeGame();
        game->m_viewMode = game->m_nextViewMode = Game::ViewMode::Rail3D;
        game->Player().m_playerX = -0.4f;
        game->Player().m_playerY = -0.2f;
        Game::Enemy enemy;
        enemy.baseX = enemy.x = 0.5f;
        enemy.z = Game::EnemyRailFarZ;
        const auto close = [](float a, float b) { return std::abs(a - b) < 1e-3f; };

        // 出現奥行きは2Dの出現Xに対応し、MoveToの目的地Xは奥行きへ変換される
        assert(close(Behavior::ScriptXFromRailZ(enemy.z), 2.8f));
        for (int i = 0; i < 10; ++i) Behavior::Step(*game, enemy, script);
        assert(close(enemy.z, Behavior::RailZFromScriptX(1.0f)) && close(enemy.y, 0.5f));
        assert(enemy.x == 0.5f);

        // 自機狙い弾は自機の奥行きに着いた時に自機の横位置と高さを通る
        Behavior::Step(*game, enemy, script);
        assert(CountEnemyShots(*game) == 1);
        for (const auto& shot : game->m_shots) {
            if (!shot.active || !shot.enemy) continue;
            const float frames = (Game::PlayerRailZ - shot.z) / shot.vz;
            assert(frames > 0.0f);
            assert(close(shot.x + shot.vx * frames, -0.4f) && close(shot.y + shot.vy * frames, -0.2f));
        }

        // 横揺れの端から発射した輪の4点が同じ奥行きで円を広げる
        static constexpr Command ringCommands[] = {
            {Weave, 1, 0.25f, 4.0f}, {Turn, 0, 60.0f}, {FireRing, 0, 4.0f, 0.02f, 30.0f}
        };
        const Definition ring {ringCommands, 3};
        enemy.scriptPc = enemy.scriptCommandAge = 0;
        Behavior::Step(*game, enemy, ring);
        assert(close(enemy.x, 0.75f));
        Behavior::Step(*game, enemy, ring);
        assert(CountEnemyShots(*game) == 5);
        const auto* shots = &game->m_shots[1];
        for (int i = 0; i < 4; ++i) {
            assert(close(shots[i].x, 0.75f) && shots[i].vz < 0.0f && close(shots[i].vz, shots[0].vz));
        }
        assert(close((shots[0].vy - shots[2].vy) * Game::WorldYScale, 0.04f));
        assert(close((shots[3].vx - shots[1].vx) * Game::WorldXScale, 0.04f));

        // 2DではWeaveを同じフレームで飛ばし、元の角度で輪を撃つ
        auto side = MakeGame();
        Game::Enemy sideEnemy {};
        sideEnemy.x = 1.0f;
        Behavior::Step(*side, sideEnemy, ring);
        assert(CountEnemyShots(*side) == 4);
        assert(close(side->m_shots[0].vx, 0) && close(side->m_shots[0].vy, 0.02f));
    }

    /** @brief SpawnEnemyがスクリプト番号を渡し、範囲外の番号でも0番を使うことを検証する @return なし */
    static void CheckSpawn() {
        auto game = MakeGame();
        game->SpawnEnemy(Game::Stage::ScriptedEnemy, 2.6f, 0.0f, 0.2f, 60.0f, 200);
        const Game::Enemy* spawned = nullptr;
        for (const auto& enemy : game->m_enemies) {
            if (enemy.active) spawned = &enemy;
        }
        assert(spawned != nullptr);
        assert(spawned->type == Game::Stage::ScriptedEnemy);
        assert(spawned->behavior == &Game::ScriptedEnemyBehaviorInstance());
        assert(spawned->maxHp == EnemyScript::Scripts[0].hp);
        assert(spawned->behavior->Score(*spawned) == EnemyScript::Scripts[0].score);
        assert(spawned->shotInterval == 0);
    }

    /** @brief 各難易度で道中の敵のHPと狙い弾の移動量、ボスのHPを検証する @return なし */
    static void CheckRoadDifficulty() {
        float distances[3] {};
        for (const auto difficulty : {Easy, Normal, Hard}) {
            // 同じスクリプトを出現させ、最初の自機狙い弾を撃つまで進める
            auto game = MakeGame();
            game->m_difficulty = difficulty;
            game->m_stage = &Game::Stage1Module::Definition(difficulty);
            game->SpawnEnemy(Game::Stage::ScriptedEnemy, 2.8f, 0.0f, 0.2f, 60.0f, 0);
            auto& enemy = game->m_enemies[0];
            assert(enemy.hp == EnemyScript::Scripts[0].hp && enemy.maxHp == enemy.hp);
            for (int frame = 0; frame < 120 && !game->m_shots[0].active; ++frame)
                enemy.behavior->Tick(*game, enemy);

            // 狙い弾の実際の1フレームの移動距離を記録する
            const auto& shot = game->m_shots[0];
            assert(shot.active && shot.enemy);
            const float x = shot.x, y = shot.y;
            game->TickShots();
            distances[difficulty] = std::hypot(shot.x - x, shot.y - y);

            // 通常のボス登場処理を通して本体の難易度倍率を確認する
            const int baseHp = game->m_stage->BossMaxHp();
            game->StartBossBattle(false);
            const int percent = difficulty == Easy ? 70 : difficulty == Hard ? 150 : 100;
            assert(game->m_enemies[0].hp == (baseHp * percent + 50) / 100);
        }
        // Normalの実測距離を基準に両難易度の倍率を確認する
        assert(distances[Normal] > 0.0f);
        assert(Near(distances[Easy], distances[Normal] * 0.85f));
        assert(Near(distances[Hard], distances[Normal] * 1.3f));
    }

    /** @brief 隕石に接触し続けても被弾後30フレームはHPが減らないことを検証する @return なし */
    static void CheckMeteorDamage() {
        auto game = MakeGame();
        auto& meteor = game->m_stage1.meteors[0];
        meteor.destroyed = false;
        meteor.scale = 4.0f;
        auto& enemy = game->m_enemies[0];
        enemy.active = true;
        enemy.x = 1.85f;
        enemy.baseY = 0.55f;
        enemy.hp = 10;

        // 初回の被弾から無敵時間の終了まで毎フレーム確認する
        for (int frame = 0; frame <= 31; ++frame) {
            game->TickEnemies();
            assert(enemy.active && enemy.hp == (frame <= 30 ? 8 : 6));
        }
    }

    /** @brief 自機が破壊した通常の親隕石だけが分裂することを検証する @return なし */
    static void CheckMeteorSplit() {
        auto game = MakeGame();
        auto& meteors = game->m_stage1.meteors;
        auto& parent = meteors[0];
        const auto liveCount = [&] {
            return std::count_if(meteors.begin(), meteors.end(), [](const auto& m) { return !m.destroyed; });
        };

        // 親と同じ位置を続けて撃ち、破片が一世代で尽きることを確認する
        parent.destroyed = false;
        parent.hp = 1;
        Game::Shot shot {};
        shot.x = 1.85f;
        shot.y = 0.55f;
        shot.damage = 1;
        for (int expected : {2, 1, 0}) {
            shot.active = true;
            assert(Game::Stage1Module::TryDamageTarget(*game, shot));
            assert(parent.destroyed && liveCount() == expected);
        }

        // 同じ親をボスに接触させた場合は破片が残らない
        parent.destroyed = false;
        parent.hp = 1;
        auto& boss = game->m_enemies[0];
        boss.behavior = &Game::BossEnemyBehaviorInstance();
        boss.x = shot.x;
        boss.y = shot.y;
        Game::Stage1Module::HandleBossInteractionAfterTick(*game, boss);
        assert(liveCount() == 0);
    }

    /** @brief 出現回数で編隊が打ち切られ、チャプター境界と上下反転が反映されることを検証する @return なし */
    static void CheckSheetCountAndMirror() {
        static constexpr SpawnSheet::Rule Rules[] = {
            {Game::Stage::ScriptedEnemy, SpawnSheet::MirrorY, 1, 3, 5, 10, 104, -40, 32, 60},
            {Game::Stage::BasicEnemy, 0, 0, 0, 0, 0, 40, 0, -64, 50}
        };
        static constexpr std::uint8_t FirstRule[] = {0, 1, 2};
        static constexpr SpawnSheet::Sheet Sheet {Rules, FirstRule, 100, 2};
        const Game::Stage1EnemySheet stage(Sheet);
        assert(stage.ChapterCount() == 2 && stage.ChapterFrameLength() == 100);

        // チャプター1の規則は5, 15, 25フレームの3回だけ出る
        int frames[8] = {};
        int count = 0;
        for (int frame = 0; frame < 100; ++frame) {
            Game::Stage::EnemySpawnRule spawn;
            int chapter = 0;
            if (!stage.TrySelectEnemySpawn(frame, 0, spawn, chapter)) continue;
            assert(chapter == 1 && spawn.mirror && spawn.scriptId == 1);
            assert(Near(spawn.y, 0.5f) && Near(spawn.railX, -0.4f) && Near(spawn.sideX, 2.6f));
            frames[count++] = frame;
        }
        assert(count == 3 && frames[0] == 5 && frames[1] == 15 && frames[2] == 25);

        // チャプター2の規則は開始時に1回、チャプター外では何も出ない
        Game::Stage::EnemySpawnRule spawn;
        int chapter = 0;
        assert(stage.TrySelectEnemySpawn(100, 0, spawn, chapter) && chapter == 2 && !spawn.mirror);
        assert(Near(spawn.y, -1.0f) && Near(spawn.railZ, 50.0f));
        assert(!stage.TrySelectEnemySpawn(200, 0, spawn, chapter));
    }

    /** @brief 撃ち返し弾がHARDの撃破時だけ出ることを検証する @return なし */
    static void CheckRevengeOnlyOnHard() {
        using namespace EnemyScript;
        // 撃ち返し弾を持つスクリプトを探す
        int scriptId = 0;
        while (scriptId < ScriptCount && Scripts[scriptId].revenge <= 0) ++scriptId;
        assert(scriptId < ScriptCount);
        for (const DifficultyType difficulty : {Normal, Hard}) {
            auto game = MakeGame();
            game->m_difficulty = difficulty;
            game->SpawnEnemy(Game::Stage::ScriptedEnemy, 2.6f, 0.0f, 0.0f, 60.0f, scriptId);
            Game::Enemy* enemy = nullptr;
            for (auto& e : game->m_enemies) if (e.active) enemy = &e;
            assert(enemy != nullptr);
            enemy->x = 1.0f;
            enemy->hp = 1;

            // 敵の位置へ自機弾を置いて撃破させる
            Game::Shot& shot = game->m_shots[0];
            shot = {};
            shot.active = true;
            shot.x = enemy->x;
            shot.y = enemy->y;
            shot.z = enemy->z;
            shot.damage = 5;
            game->HitPlayerShotTargets(shot);
            assert(!enemy->active);
            assert(CountEnemyShots(*game) == (difficulty == Hard ? Scripts[scriptId].revenge : 0));
        }
    }

    /** @brief 両視点で最初のボス斉射までの時間と実弾数を難易度順に比較する @return なし */
    static void CheckBossBarragesByDifficulty() {
        for (bool rail : {false, true}) for (int stage = 1; stage <= 3; ++stage) {
            int previousFrames = 1000, previousShots = 0;
            for (auto difficulty : {Easy, Normal, Hard}) {
                auto game = MakeGame();
                game->m_viewMode = rail ? Game::ViewMode::Rail3D : Game::ViewMode::Side2D;
                game->m_difficulty = difficulty;
                game->m_stageNumber = stage;
                game->m_stage = &Game::StageForNumber(stage, difficulty);
                game->StartBossBattle(false);
                game->m_bossIntroductionPhase = Game::BossIntroductionPhase::None;
                auto& boss = game->m_enemies[0];
                if (rail) game->m_stage->ConfigureBossRailAnchor(boss);
                else game->m_stage->ConfigureBossSideAnchor(boss);

                // 他の発射周期を混ぜず、予告が終わるフレームの敵弾だけを調べる
                int frames = 1, warning = 0;
                while (boss.barrageCooldown != 1 && frames < 150) {
                    game->TickEnemies();
                    if (boss.barrageCooldown <= 30 && boss.barrageCooldown > 0) ++warning;
                    ++frames;
                }
                assert(warning == 30 && frames < previousFrames);
                game->ResetShots();
                game->TickEnemies();
                int shots = 0, needles = 0, meteors = 0;
                for (const auto& shot : game->m_shots) {
                    if (!shot.active || !shot.enemy) continue;
                    assert(!shot.roadEnemyShot);
                    // 甲板の別タイマーで同時に発射した機銃弾だけを除く
                    if (stage == 3 && !shot.shape && !shot.stage2.delayedEngine) continue;
                    ++shots;
                    needles += shot.shape == 4;
                    meteors += shot.shape == 5;
                }
                assert(boss.barrageCooldown == 0 && shots > previousShots);
                if (stage == 1 && difficulty == Hard) assert(needles == 17 && meteors == 20);
                // 次の斉射まで同じ間隔が実際に繰り返されることを確かめる
                for (int frame = 1; frame <= frames; ++frame) {
                    game->TickEnemies();
                    assert((boss.barrageCooldown == 0) == (frame == frames));
                }
                previousShots = shots;
                previousFrames = frames;
            }
        }
    }

    /** @brief 倒しやすい雑魚は小さく、中型機は大きく描かれ、接触判定も同じ倍率になることを検証する @return なし */
    static void CheckSizeTiers() {
        const Behavior& behavior = static_cast<const Behavior&>(Game::ScriptedEnemyBehaviorInstance());
        float smallest = 10.0f, largest = 0.0f;
        for (int id = 0; id < EnemyScript::ScriptCount; ++id) {
            Game::Enemy enemy;
            enemy.type = Game::Stage::ScriptedEnemy;
            enemy.scriptId = id;
            const float size = Behavior::SizeFor(enemy);
            const int hp = EnemyScript::Scripts[id].hp;
            // HPが低い雑魚ほど小さく、中型機ほど大きい
            assert(Near(size, hp == 2 ? 0.8f : hp == 9 ? 1.0f : hp == 24 ? 1.3f : 1.6f));
            assert(Near(behavior.CollisionRadius(enemy), 0.065f * size));
            smallest = (std::min)(smallest, size);
            largest = (std::max)(largest, size);
        }
        assert(smallest < largest);
    }
};

/** @brief 行動スクリプトのチェックを実行する @return 成功時0 */
int main() {
    EnemyScriptTests::CheckShotLook();
    EnemyScriptTests::CheckShotMotions();
    EnemyScriptTests::CheckMoveTo();
    EnemyScriptTests::CheckRepeatAndRing();
    EnemyScriptTests::CheckAimedFan();
    EnemyScriptTests::CheckCurve();
    EnemyScriptTests::CheckSineAndExit();
    EnemyScriptTests::CheckInstantLoopGuard();
    EnemyScriptTests::CheckVerticalExit();
    EnemyScriptTests::CheckSpawn();
    EnemyScriptTests::CheckRoadDifficulty();
    EnemyScriptTests::CheckMeteorDamage();
    EnemyScriptTests::CheckMeteorSplit();
    EnemyScriptTests::CheckParityWithEditorPreview();
    EnemyScriptTests::CheckRailConversion();
    EnemyScriptTests::CheckSheetCountAndMirror();
    EnemyScriptTests::CheckRevengeOnlyOnHard();
    EnemyScriptTests::CheckBossBarragesByDifficulty();
    EnemyScriptTests::CheckSizeTiers();
    std::puts("EnemyScriptTests passed");
    return 0;
}
