#pragma once

#include <memory>

#include "../../Application/Interfaces/IScene.h"
#include "../../Domain/ValueObjects/SceneSharedData.h"
#include "../../Domain/ValueObjects/SceneType.h"

class SideScrollingShooter;

/**
 * @brief 宇宙叙事詩風の60秒ゲームプレイトレーラーを自動再生するシーン
 *
 * 導入文、遠ざかるロゴ、遠近スクロール、実プレイのカット集、締めのロゴの順に流す
 */
class TrailerScene : public IScene<SceneType, SceneSharedData> {
public:
    /** @brief トレーラーシーンを生成する */
    TrailerScene();
    /** @brief トレーラーシーンを破棄する */
    ~TrailerScene() override;

    /** @brief 再生位置を先頭へ戻す */
    void Initialize() override;
    /** @brief Escapeでタイトルへ戻る */
    void ProcessInput() override;
    /** @brief タイムラインと実プレイを1フレーム進める */
    void Tick() override;
    /** @brief ゲーム本体を解放する */
    void Dispose() override;
    /**
     * @brief 現在の区間を描画する
     * @param renderer 描画コマンドを記録するRenderer
     */
    void Render(Renderer& renderer) override;

private:
    /**
     * @brief 指定カットのステージを準備し、見どころまで無音で早送りする
     * @param index カット番号
     */
    void StartCut(int index);
    /**
     * @brief 自動操作を1フレーム適用してゲームを進める
     * @param frame 自動操作の位相に使うフレーム番号
     */
    void TickGameplay(int frame);

    std::unique_ptr<SideScrollingShooter> m_game;
    int m_frame = 0;
    int m_preRoll = 0;
    int m_cut = -1;
};
