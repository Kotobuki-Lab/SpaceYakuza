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
            const auto& expected = P::Shots[index++];
            assert(close(shot.x, expected[0]) && close(shot.y, expected[1]));
            assert(close(shot.vx, expected[2]) && close(shot.vy, expected[3]));
        }
        assert(index == static_cast<int>(std::size(P::Shots)));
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
        Game::Enemy expected;
        expected.hp = EnemyScript::Scripts[0].hp;
        game->ApplyDifficultyToEnemyHp(expected);
        assert(spawned->maxHp == expected.maxHp);
        assert(spawned->behavior->Score(*spawned) == EnemyScript::Scripts[0].score);
        assert(spawned->shotInterval == 0);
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

    /** @brief Stage1ボスの弾幕がEASYは部位弾幕のみ、NORMALは扇、HARDはさらに全周弾を重ねることを検証する @return なし */
    static void CheckStage1BossBarrageByDifficulty() {
        int counts[3] = {};
        const DifficultyType difficulties[] = {Easy, Normal, Hard};
        for (int i = 0; i < 3; ++i) {
            auto game = MakeGame();
            game->m_difficulty = difficulties[i];
            game->m_stage = &Game::Stage1Module::Definition(difficulties[i]);
            Game::Enemy& boss = game->m_enemies[0];
            game->m_stage->ConfigureBoss(boss, false);
            game->m_stage->ConfigureBossPartHp(boss);
            boss.active = true;
            boss.x = 1.8f;
            boss.z = Game::ToRailZFromSideX(boss.x);
            boss.bossPhase = Game::BossNormalPhase1;
            Game::Stage1Module::FireBossPartBarrage(*game, boss);
            counts[i] = CountEnemyShots(*game);
        }
        assert(counts[0] > 0);
        assert(counts[1] == counts[0] + 5);
        assert(counts[2] == counts[0] + 7 + 12);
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
            if (hp <= 10) assert(size < 1.0f);
            if (hp > 200) assert(size > 1.3f);
            assert(Near(behavior.CollisionRadius(enemy), 0.065f * size));
            smallest = (std::min)(smallest, size);
            largest = (std::max)(largest, size);
        }
        assert(smallest < largest);
    }
};

/** @brief 行動スクリプトのチェックを実行する @return 成功時0 */
int main() {
    EnemyScriptTests::CheckMoveTo();
    EnemyScriptTests::CheckRepeatAndRing();
    EnemyScriptTests::CheckAimedFan();
    EnemyScriptTests::CheckSineAndExit();
    EnemyScriptTests::CheckInstantLoopGuard();
    EnemyScriptTests::CheckVerticalExit();
    EnemyScriptTests::CheckSpawn();
    EnemyScriptTests::CheckParityWithEditorPreview();
    EnemyScriptTests::CheckRailConversion();
    EnemyScriptTests::CheckSheetCountAndMirror();
    EnemyScriptTests::CheckRevengeOnlyOnHard();
    EnemyScriptTests::CheckStage1BossBarrageByDifficulty();
    EnemyScriptTests::CheckSizeTiers();
    std::puts("EnemyScriptTests passed");
    return 0;
}
