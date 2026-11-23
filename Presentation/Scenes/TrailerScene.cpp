#include "TrailerScene.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <string>

#include "../../Engine/Graphics/Renderer.h"
#include "../../Engine/Input/Input.h"
#include "../../Engine/Input/KeyCode.h"
#include "../../Infrastructure/ExternalServices/AudioService.h"
#include "../../Infrastructure/ExternalServices/MMLData.h"
#include "../Common/SpaceBackground.h"
#include "../Gameplay/GameplayRandom.h"
#include "../Gameplay/SideScrollingShooter.h"

namespace {
/** @brief 1カット分の実プレイ設定 */
struct TrailerCut {
    int stage;
    int chapter;
    bool boss;
    int skipFrames;
    bool view3D;
    PlayerType playerType;
    const char* caption;
};

// 区間の境界フレーム、60fps固定更新で合計60秒
constexpr int IntroEnd = 240;
constexpr int LogoEnd = 480;
constexpr int CrawlEnd = 1260;
constexpr int CutFrames = 300;
constexpr int WipeFrames = 16;
constexpr int TotalFrames = 3600;
// 起動直後にOSやGPUドライバーの通知が出ても録画範囲へ映らないよう待つ黒画面
constexpr int PreRollFrames = 900;

// ステージ1から最終ボスTAYAMAまでを順に見せる
constexpr std::array<TrailerCut, 6> Cuts {{
    {1, 1, false, 220, false, Homing, "ONE ROGUE COP."},
    {2, 2, false, 240, true, Spread, "NO BACKUP."},
    {3, 3, true, 120, false, Piercing, "FOUR SYNDICATE BOSSES."},
    {4, 2, false, 240, true, Homing, "TWO DIMENSIONS."},
    {5, 1, false, 300, false, Spread, "ONE FLOPPY DISK."},
    {5, 3, true, 200, false, Piercing, "CHAIRMAN TAYAMA."},
}};
constexpr int CutsEnd = CrawlEnd + static_cast<int>(Cuts.size()) * CutFrames;
static_assert(CutsEnd + 480 <= TotalFrames, "締めのロゴを見せる時間が足りない");

// 既存ストーリーの訳文をそのまま使う遠近スクロール文章
constexpr std::array<const char*, 9> CrawlLines {{
    "THE COSMIC ORDER HAS COLLAPSED.",
    "THE GALAXY IS NOW A LAWLESS WASTELAND",
    "RULED BY POWER AND VIOLENCE.",
    "",
    "CHAIRMAN TAYAMA AND HIS BLOODTHIRSTY",
    "YAKUZA SYNDICATE RULE THE FRONTIER.",
    "",
    "ONLY ONE ROGUE SPACE COP STILL RESISTS:",
    "MOMIJI.",
}};
constexpr float CrawlStartY = -1.18f;
constexpr float CrawlHorizonY = 0.93f;
constexpr float CrawlLineSpacing = 0.145f;
// 最後の行がスクロール区間の終わりに地平線へ届く速度
constexpr float CrawlFramesPerUnit = static_cast<float>(CrawlEnd - LogoEnd) /
    (CrawlHorizonY - CrawlStartY + static_cast<float>(CrawlLines.size() - 1) * CrawlLineSpacing);

constexpr ColorF CrawlColor {1.0f, 0.72f, 0.08f, 1.0f};
constexpr ColorF IntroColor {0.35f, 0.68f, 1.0f, 1.0f};
constexpr float LetterboxHeight = 0.16f;

/**
 * @brief 区間内のフェード係数を求める
 * @param local 区間開始からのフレーム
 * @param length 区間の長さ
 * @param fade フェードインとフェードアウトのフレーム数
 * @return 0から1の不透明度
 */
float FadeWindow(int local, int length, int fade) {
    return (std::clamp)((std::min)(local, length - local) / static_cast<float>(fade), 0.0f, 1.0f);
}

/**
 * @brief カット境界を横切る黒いワイプを描画する
 * @param renderer 描画先
 * @param frame 現在のフレーム
 */
void DrawWipe(Renderer& renderer, int frame) {
    for (int i = 0; i <= static_cast<int>(Cuts.size()); ++i) {
        const int d = frame - (CrawlEnd + i * CutFrames);
        if (d < -WipeFrames || d >= WipeFrames) continue;

        // 境界の前は左から覆い、境界の後は右へ抜けて次のカットを見せる
        const float p = d < 0 ? static_cast<float>(d + WipeFrames) / WipeFrames :
            static_cast<float>(d) / WipeFrames;
        const float left = d < 0 ? -1.0f : -1.0f + 2.0f * p;
        const float right = d < 0 ? -1.0f + 2.0f * p : 1.0f;
        renderer.Draw(Rect {{(left + right) * 0.5f, 0.0f}, {right - left, 2.0f}}, {0.0f, 0.0f, 0.0f, 1.0f});
        renderer.Draw(Rect {{d < 0 ? right : left, 0.0f}, {0.012f, 2.0f}}, {1.0f, 0.85f, 0.4f, 0.9f});
    }
}
}

TrailerScene::TrailerScene() : m_game(std::make_unique<SideScrollingShooter>()) {
}

TrailerScene::~TrailerScene() = default;

void TrailerScene::Initialize() {
    // 毎回同じ映像になるよう乱数と再生位置を固定する
    GameplayRandom::State = 0x9e3779b9U;
    m_frame = 0;
    m_preRoll = PreRollFrames;
    m_cut = -1;
}

void TrailerScene::ProcessInput() {
    // 録画中の誤操作で止まらないようEscapeだけで中断する
    if (Input::GetKeyDown(KeyCode::Escape)) changeScene(SceneType::Title);
}

void TrailerScene::StartCut(int index) {
    const TrailerCut& cut = Cuts[index];
    SideScrollingShooter& game = *m_game;

    // 準備と早送りは無音で行い、BGMはトレーラー側で管理する
    game.m_externalBgm = true;
    game.Initialize(nullptr, cut.playerType, Normal);
    game.m_demoMode = true;
    game.Player().m_power = SideScrollingShooter::MaxPower;
    game.StartDebugCheckpoint(cut.stage, cut.chapter, cut.boss, false);
    for (int i = 0; i < cut.skipFrames; ++i) TickGameplay(10000 + i);
    game.m_audio = getData().audio;

    // 最終ボスのカットで曲を切り替える
    if (index == static_cast<int>(Cuts.size()) - 1 && getData().audio)
        getData().audio->PlayMMLBGM(std::string(MMLData::GetBossBgm(6)), true);
}

void TrailerScene::TickGameplay(int frame) {
    SideScrollingShooter& game = *m_game;

    // デモと同じ波形で上下へ避けつつ撃ち続け、前後にも少し揺らす
    const float targetY = 0.6f * std::sin(static_cast<float>(frame) * 0.011f);
    const float targetX = -0.5f + 0.18f * std::sin(static_cast<float>(frame) * 0.007f);
    CooperativeInput input {};
    input.held = CooperativeInput::Fire |
        (game.Player().m_playerY < targetY - 0.025f ? CooperativeInput::Up : 0) |
        (game.Player().m_playerY > targetY + 0.025f ? CooperativeInput::Down : 0) |
        (game.Player().m_playerX < targetX - 0.025f ? CooperativeInput::Right : 0) |
        (game.Player().m_playerX > targetX + 0.025f ? CooperativeInput::Left : 0);

    // カット冒頭で3D視点へ切り替え、ボス戦では中盤にボムを見せる
    const int local = m_frame - CrawlEnd - m_cut * CutFrames;
    if (frame < 10000 && Cuts[m_cut].view3D && local == 10) input.pressed |= CooperativeInput::View;
    if (frame < 10000 && Cuts[m_cut].boss && local == 150) input.pressed |= CooperativeInput::Bomb;
    game.ApplyPlayerInput(input);
    game.Tick();

    // ponytail: 点滅周期の偶数位相で無敵を維持して被弾と点滅を両方消す、被弾演出を見せたい場合は外す
    game.Player().m_invincible = 10;
}

void TrailerScene::Tick() {
    if (m_preRoll > 0) {
        --m_preRoll;
        return;
    }
    AudioService* audio = getData().audio;

    // ロゴが出る瞬間にメインテーマを鳴らし、締めでフェードアウトする
    if (m_frame == IntroEnd && audio) audio->PlayMMLBGM(std::string(MMLData::GetStageBgm(1)), true);
    if (m_frame == TotalFrames - 90 && audio) audio->StopBGM();

    // カット区間では実プレイを進める
    if (m_frame >= CrawlEnd && m_frame < CutsEnd) TickGameplay(m_frame);

    if (++m_frame >= TotalFrames) {
        changeScene(SceneType::Title);
        return;
    }

    // 描画が新しいカットを参照する前に、境界フレームで次のステージを準備する
    if (m_frame >= CrawlEnd && m_frame < CutsEnd && (m_frame - CrawlEnd) % CutFrames == 0) {
        m_cut = (m_frame - CrawlEnd) / CutFrames;
        StartCut(m_cut);
    }
}

void TrailerScene::Dispose() {
    m_game.reset();
}

void TrailerScene::Render(Renderer& renderer) {
    if (m_preRoll > 0) {
        renderer.Draw(Rect {{0.0f, 0.0f}, {2.0f, 2.0f}}, {0.0f, 0.0f, 0.0f, 1.0f});
        return;
    }
    const float seconds = static_cast<float>(m_frame) / 60.0f;

    if (m_frame < IntroEnd) {
        // 黒地に青い導入文だけを静かに見せる
        renderer.Draw(Rect {{0.0f, 0.0f}, {2.0f, 2.0f}}, {0.0f, 0.0f, 0.0f, 1.0f});
        const float alpha = FadeWindow(m_frame - 20, IntroEnd - 60, 40);
        renderer.DrawText("IN THE LAWLESS FRONTIER OF THE GALAXY,", TextAlign::Center, 0.022f,
            {IntroColor.r, IntroColor.g, IntroColor.b, alpha}, {0.0f, 0.05f}, 0.003f);
        renderer.DrawText("ONE COP STANDS ALONE....", TextAlign::Center, 0.022f,
            {IntroColor.r, IntroColor.g, IntroColor.b, alpha}, {0.0f, -0.05f}, 0.003f);
    } else if (m_frame < LogoEnd) {
        // ロゴを星空の奥へ指数的に遠ざける
        SpaceBackground::Render(renderer, seconds);
        const float t = static_cast<float>(m_frame - IntroEnd) / (LogoEnd - IntroEnd);
        const float size = 0.17f * std::pow(0.03f, t);
        const float alpha = (std::clamp)((1.0f - t) / 0.3f, 0.0f, 1.0f);
        renderer.DrawText("SPACE YAKUZA", TextAlign::Center, size,
            {CrawlColor.r, CrawlColor.g, CrawlColor.b, alpha}, Vector2::Zero, size * 0.12f);
    } else if (m_frame < CrawlEnd) {
        // ストーリーシーンと同じ遠近法で文章を奥へ流す
        SpaceBackground::Render(renderer, seconds);
        const float scroll = static_cast<float>(m_frame - LogoEnd) / CrawlFramesPerUnit;
        for (size_t i = 0; i < CrawlLines.size(); ++i) {
            const float y = CrawlStartY + scroll - static_cast<float>(i) * CrawlLineSpacing;
            if (y < -1.08f || y > CrawlHorizonY || CrawlLines[i][0] == '\0') continue;
            const float depth = (std::clamp)((1.0f - y) * 0.5f, 0.0f, 1.0f);
            const float horizonFade = (std::clamp)((CrawlHorizonY - y) / 0.22f, 0.0f, 1.0f);
            renderer.DrawText(CrawlLines[i], TextAlign::Center, 0.010f + depth * 0.020f,
                {CrawlColor.r, CrawlColor.g, CrawlColor.b, horizonFade}, {0.0f, y}, 0.0015f);
        }
    } else if (m_frame < CutsEnd) {
        // 実プレイの上にシネマスコープの黒帯と煽り文句を重ねる
        m_game->Render(renderer);
        renderer.Draw(Rect {{0.0f, 1.0f - LetterboxHeight * 0.5f}, {2.0f, LetterboxHeight}}, {0.0f, 0.0f, 0.0f, 1.0f});
        renderer.Draw(Rect {{0.0f, -1.0f + LetterboxHeight * 0.5f}, {2.0f, LetterboxHeight}}, {0.0f, 0.0f, 0.0f, 1.0f});
        const int local = m_frame - CrawlEnd - m_cut * CutFrames;
        const float alpha = FadeWindow(local - 30, CutFrames - 70, 15);
        // 煽り文句は下の黒帯へ収めて自機や弾に重ねない
        renderer.DrawText(Cuts[m_cut].caption, TextAlign::Center, 0.032f,
            {CrawlColor.r, CrawlColor.g, CrawlColor.b, alpha}, {0.0f, -1.0f + LetterboxHeight * 0.5f}, 0.006f);
    } else {
        // 締めのロゴと告知を星空の上へ浮かび上がらせる
        SpaceBackground::Render(renderer, seconds);
        const int local = m_frame - CutsEnd;
        const float logoAlpha = FadeWindow(local - 20, TotalFrames - CutsEnd - 50, 45);
        const float size = 0.07f + 0.012f * static_cast<float>(local) / (TotalFrames - CutsEnd);
        renderer.DrawText("SPACE YAKUZA", TextAlign::Center, size,
            {CrawlColor.r, CrawlColor.g, CrawlColor.b, logoAlpha}, {0.0f, 0.12f}, size * 0.12f);
        const float subAlpha = (std::min)(logoAlpha, FadeWindow(local - 110, TotalFrames - CutsEnd - 140, 30));
        renderer.DrawText("A WHOLE SHOOTING GAME ON ONE FLOPPY DISK", TextAlign::Center, 0.018f,
            {1.0f, 1.0f, 1.0f, subAlpha}, {0.0f, -0.12f}, 0.003f);
        const float soonAlpha = (std::min)(logoAlpha, FadeWindow(local - 200, TotalFrames - CutsEnd - 230, 30));
        renderer.DrawText("COMING SOON", TextAlign::Center, 0.026f,
            {IntroColor.r, IntroColor.g, IntroColor.b, soonAlpha}, {0.0f, -0.32f}, 0.006f);
    }

    DrawWipe(renderer, m_frame);
}
