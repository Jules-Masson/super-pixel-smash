/*
    Copyright (c) Arnaud BANNIER and Nicolas BODIN.
    Licensed under the MIT License.
    See LICENSE.md in the project root for license information.
*/

#include "ui_finish_page.h"
#include "scene_manager/stage_manager.h"
#include "ui/custom_default/ui_default_cursor.h"
#include <string>

UIFinishMenu::UIFinishMenu(Scene* scene)
    : UIObject(scene)
{
    SetName("Finish menu");
    SetParent(m_scene->GetCanvas());

    InputManager* inputManager = m_scene->GetInputManager();
    ApplicationInput* applicationInput = ApplicationInput::GetFromManager(inputManager);

    AssetManager* assets = scene->GetAssetManager();
    SpriteSheet* spriteSheet = nullptr;
    SpriteGroup* spriteGroup = nullptr;
    TTF_Font* font = nullptr;

    m_group = new UISelectableGroup(m_scene);
    m_group->SetParent(this);
    m_group->AddInput(&(applicationInput->uiInputs[0]));
    m_group->SetInteractable(true);

    //--------------------------------------------------------------------------
    // Title text

    font = assets->GetFont(FONT_LARGE);
    m_titleText = new UIText(scene, "FINISH", font, Colors::Gold);
    m_titleText->SetName("UI Finish title");
    m_titleText->SetAnchor(Anchor::CENTER);

    //player text

    font = assets->GetFont(FONT_LARGE);
    m_p1Text = new UIText(scene, "Player 1", font, Colors::Blue);
    m_p1Text->SetName("UI Finish title");
    m_p1Text->SetAnchor(Anchor::EAST);

    //player text 2

    font = assets->GetFont(FONT_LARGE);
    m_p2Text = new UIText(scene, "Player 2", font, Colors::Red);
    m_p2Text->SetName("UI Finish title");
    m_p2Text->SetAnchor(Anchor::EAST);

    PlayerStats stats;
    //damage donné1

    font = assets->GetFont(FONT_LARGE);
    m_p1dgText = new UIText(scene, "Damage given :", font, Colors::White);
    m_p1dgText->SetName("UI Finish title");
    m_p1dgText->SetAnchor(Anchor::EAST);



    //damage pris1
    font = assets->GetFont(FONT_LARGE);
    m_p1dtText = new UIText(scene, "Damage taken :", font, Colors::White);
    m_p1dtText->SetName("UI Finish title");
    m_p1dtText->SetAnchor(Anchor::EAST);




    //précision1

    font = assets->GetFont(FONT_LARGE);
    m_p1pText = new UIText(scene, "KDA :", font, Colors::White);
    m_p1pText->SetName("UI Finish title");
    m_p1pText->SetAnchor(Anchor::EAST);

    //nombre de fois expusler1

    font = assets->GetFont(FONT_LARGE);
    m_p1eText = new UIText(scene, "Expuslsion :", font, Colors::White);
    m_p1eText->SetName("UI Finish title");
    m_p1eText->SetAnchor(Anchor::EAST);

    //damage donné2

    font = assets->GetFont(FONT_LARGE);
    m_p2dgText = new UIText(scene, "Damage given :", font, Colors::White);
    m_p2dgText->SetName("UI Finish title");
    m_p2dgText->SetAnchor(Anchor::EAST);

    //damage pris2

    font = assets->GetFont(FONT_LARGE);
    m_p2dtText = new UIText(scene, "Damage taken :", font, Colors::White);
    m_p2dtText->SetName("UI Finish title");
    m_p2dtText->SetAnchor(Anchor::EAST);

    //précision2

    font = assets->GetFont(FONT_LARGE);
    m_p2pText = new UIText(scene, "KDA :", font, Colors::White);
    m_p2pText->SetName("UI Finish title");
    m_p2pText->SetAnchor(Anchor::EAST);

    //nombre de fois expusler2

    font = assets->GetFont(FONT_LARGE);
    m_p2eText = new UIText(scene, "Expulsion :", font, Colors::White);
    m_p2eText->SetName("UI Finish title");
    m_p2eText->SetAnchor(Anchor::EAST);

  
    //damage donné1

    font = assets->GetFont(FONT_NORMAL);
    m_p1dggText = new UIText(scene, std::to_string(g_gameCommon.playerStats[0].damageGiven), font, Colors::White);
    m_p1dggText->SetName("UI Finish title");
    m_p1dggText->SetAnchor(Anchor::WEST);



    //damage pris1
    font = assets->GetFont(FONT_NORMAL);
    m_p1dttText = new UIText(scene, std::to_string(g_gameCommon.playerStats[0].damageTaken), font, Colors::White);
    m_p1dttText->SetName("UI Finish title");
    m_p1dttText->SetAnchor(Anchor::WEST);


    //précision1

    int KO = g_gameCommon.playerStats[0].koCount;
    int KO1 = g_gameCommon.playerStats[1].koCount;
    font = assets->GetFont(FONT_NORMAL);
    m_p1ppText = new UIText(scene, std::to_string(KO), font, Colors::White);
    m_p1ppText->SetName("UI Finish title");
    m_p1ppText->SetAnchor(Anchor::WEST);

    //nombre de fois expusler1

    font = assets->GetFont(FONT_NORMAL);
    m_p1eeText = new UIText(scene, std::to_string(g_gameCommon.playerStats[0].fallCount), font, Colors::White);
    m_p1eeText->SetName("UI Finish title");
    m_p1eeText->SetAnchor(Anchor::WEST);

    //damage donné2

    font = assets->GetFont(FONT_NORMAL);
    m_p2dggText = new UIText(scene, std::to_string(g_gameCommon.playerStats[1].damageGiven), font, Colors::White);
    m_p2dggText->SetName("UI Finish title");
    m_p2dggText->SetAnchor(Anchor::WEST);

    //damage pris2

    font = assets->GetFont(FONT_NORMAL);
    m_p2dttText = new UIText(scene, std::to_string(g_gameCommon.playerStats[1].damageTaken), font, Colors::White);
    m_p2dttText->SetName("UI Finish title");
    m_p2dttText->SetAnchor(Anchor::WEST);

    //précision2

    font = assets->GetFont(FONT_NORMAL);
    m_p2ppText = new UIText(scene, std::to_string(KO1), font, Colors::White);
    m_p2ppText->SetName("UI Finish title");
    m_p2ppText->SetAnchor(Anchor::WEST);

    //nombre de fois expusler2

    font = assets->GetFont(FONT_NORMAL);
    m_p2eeText = new UIText(scene, std::to_string(g_gameCommon.playerStats[1].fallCount), font, Colors::White);
    m_p2eeText->SetName("UI Finish title");
    m_p2eeText->SetAnchor(Anchor::WEST);



    //--------------------------------------------------------------------------
    // Fill

    m_pauseFill = new UIFillRect(scene, Colors::DarkBlue);
    m_pauseFill->SetParent(this);
    m_pauseFill->SetLayer(LAYER_UI_BACKGROUND);
    m_pauseFill->SetOpacity(1.f);


    //--------------------------------------------------------------------------
    // Buttons

    //m_rejouerButton = new UIDefaultButton(scene, "Rejouer");
    //m_rejouerButton->AddSelectableListener(this);
    //m_rejouerButton->SetSoundOnClick(SFX_UI_UNPAUSE);

    m_mainMenuButton = new UIDefaultButton(scene, "Menu");
    m_mainMenuButton->AddSelectableListener(this);

    //--------------------------------------------------------------------------
    // Cursor

    UIDefaultCursor* cursor = new UIDefaultCursor(scene);
    m_group->SetCursor(cursor);

    //--------------------------------------------------------------------------
    // Grid layout

    UIGridLayout* vLayout = new UIGridLayout(m_scene, 2, 1);
    vLayout->SetParent(this);
    vLayout->SetAnchor(Anchor::CENTER);
    vLayout->SetSpacing(300.f);
    vLayout->SetRowSize(22.f);
    vLayout->SetColumnSize(200.f);

    vLayout->AddObject(m_titleText, 0, 0);
    //vLayout->AddObject(m_rejouerButton, 2, 0);
    vLayout->AddObject(m_mainMenuButton,1, 0);


    //grill player stat
    
    UIGridLayout* hLayout = new UIGridLayout(m_scene, 10, 2);
    hLayout->SetParent(this);
    hLayout->SetAnchor(Anchor::EAST);
    hLayout->SetSpacing(10.f);
    hLayout->SetRowSize(22.f);
    hLayout->SetColumnSize(150.f);

    UIGridLayout* iLayout = new UIGridLayout(m_scene, 10, 2);
    iLayout->SetParent(this);
    iLayout->SetAnchor(Anchor::WEST);
    iLayout->SetSpacing(10.f);
    iLayout->SetRowSize(22.f);
    iLayout->SetColumnSize(200.f);


    iLayout->AddObject(m_p1Text, 7, 0);
    hLayout->AddObject(m_p2Text, 7, 0);
    iLayout->AddObject(m_p1dgText, 2, 0);
    hLayout->AddObject(m_p2dgText, 2, 0);
    iLayout->AddObject(m_p1dtText, 3, 0);
    hLayout->AddObject(m_p2dtText, 3, 0);
    iLayout->AddObject(m_p1pText, 5, 0);
    hLayout->AddObject(m_p2pText, 5, 0);
    iLayout->AddObject(m_p1eText, 4, 0);
    hLayout->AddObject(m_p2eText, 4, 0);

    iLayout->AddObject(m_p1dggText, 2, 1);
    hLayout->AddObject(m_p2dggText, 2, 1);
    iLayout->AddObject(m_p1dttText, 3, 1);
    hLayout->AddObject(m_p2dttText, 3, 1);
    iLayout->AddObject(m_p1ppText, 5, 1);
    hLayout->AddObject(m_p2ppText, 5, 1);
    iLayout->AddObject(m_p1eeText, 4, 1);
    hLayout->AddObject(m_p2eeText, 4, 1);

    vLayout->Update();
    hLayout->Update();
    iLayout->Update();
    //vLayout->AddObject(m_rejouerButton, 2, 0);

    //--------------------------------------------------------------------------
    // Fade In/Out

    InitFadeAnim();

    //--------------------------------------------------------------------------
    // Navigation

    //m_group->AddSelectable(m_rejouerButton);
    m_group->AddSelectable(m_mainMenuButton);
    m_group->ComputeAutoNavigation();

    m_group->SetSelected(m_mainMenuButton);
    m_group->SetCursorOnSelected();
}

void UIFinishMenu::OnClick(UISelectable* which)
{
    StageManager* stageManager = StageManager::GetFromScene(m_scene);
    if (stageManager == nullptr) return;

    if (which == m_mainMenuButton)
    {
        stageManager->QuitScene();
    }
}

void UIFinishMenu::OnPlayFadeIn()
{
    PlayFadeInAlone();

    UIObject* objects[] = {
        m_titleText, m_mainMenuButton,
        m_group->GetCursor(), m_pauseFill
    };
    for (UIObject* object : objects)
    {
        object->PlayFadeIn();
    }
}

void UIFinishMenu::OnPlayFadeOut()
{
    PlayFadeOutAlone();

    UIObject* objects[] = {
        m_titleText, m_mainMenuButton,
        m_group->GetCursor(), m_pauseFill
    };
    for (UIObject* object : objects)
    {
        object->PlayFadeOut();
    }
}

void UIFinishMenu::OnFadeOutEnd(UIObject* which)
{
    if (which == this)
    {
        StageManager* stageManager = StageManager::GetFromScene(m_scene);

    }
}

void UIFinishMenu::InitFadeAnim()
{
    UIFadeDef fadeDef;
    fadeDef.Reset(0.5f);

    SetFadeInAnimation(fadeDef);
    SetFadeOutAnimation(fadeDef);
    SetFadeChildren(false);

    fadeDef.Reset(0.5f);
    fadeDef.fadeOpacity = true;
    fadeDef.shift = b2Vec2(0.f, 10.f);

    m_titleText->SetFadeInAnimation(fadeDef);
    m_mainMenuButton->SetFadeInAnimation(fadeDef);
    m_group->GetCursor()->SetFadeInAnimation(fadeDef);

    fadeDef.Reset(0.5f);
    fadeDef.fadeOpacity = true;
    fadeDef.shift = b2Vec2(0.f, -10.f);

    m_titleText->SetFadeOutAnimation(fadeDef);
    m_mainMenuButton->SetFadeOutAnimation(fadeDef);
    m_group->GetCursor()->SetFadeOutAnimation(fadeDef);

    fadeDef.Reset(0.5f);
    fadeDef.fadeOpacity = true;
    m_pauseFill->SetFadeInAnimation(fadeDef);
    m_pauseFill->SetFadeOutAnimation(fadeDef);
}
