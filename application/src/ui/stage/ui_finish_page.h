/*
    Copyright (c) Arnaud BANNIER and Nicolas BODIN.
    Licensed under the MIT License.
    See LICENSE.md in the project root for license information.
*/

#pragma once

#include "common/game_settings.h"
#include "common/game_common.h"
#include "ui/custom_default/ui_default_button.h"

class UIFinishMenu : public UIObject, public UISelectableListener
{
public:
    UIFinishMenu(Scene* scene);
    virtual void OnClick(UISelectable* which) override;

protected:
    virtual void OnPlayFadeIn() override;
    virtual void OnPlayFadeOut() override;
    virtual void OnFadeOutEnd(UIObject* which) override;

private:
    UIText* m_titleText;
    UIText* m_p1Text;
    UIText* m_p2Text;
    UIText* m_p1dgText;
    UIText* m_p1dtText;
    UIText* m_p1pText;
    UIText* m_p1eText;
    UIText* m_p2dgText;
    UIText* m_p2dtText;
    UIText* m_p2pText;
    UIText* m_p2eText;
    UIText* m_p1dggText;
    UIText* m_p1dttText;
    UIText* m_p1ppText;
    UIText* m_p1eeText;
    UIText* m_p2dggText;
    UIText* m_p2dttText;
    UIText* m_p2ppText;
    UIText* m_p2eeText;
    UIFillRect* m_pauseFill;
    UISelectableGroup* m_group;

    UIDefaultButton* m_rejouerButton;
    UIDefaultButton* m_mainMenuButton;

    void InitFadeAnim();
};