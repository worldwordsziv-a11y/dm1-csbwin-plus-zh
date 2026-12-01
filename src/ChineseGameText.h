#ifndef CHINESE_GAME_TEXT_H
#define CHINESE_GAME_TEXT_H

enum ChineseGameText {
    ScrollText, WallText, EntranceTitle, EntranceEnter, EntranceResume,
    ChampionRevive, ChampionReincarnate, ChampionCancel, AttackPass, PauseNotice,
    UtilityHeading, UtilitySlot1, UtilitySlot2, UtilitySlot3, UtilitySlot4,
    EditorLoad, EditorSave, EditorAdventure, EditorRevert, EditorUndo, EditorQuit,
    EditorName1, EditorName2, EditorName3, EditorName4, EditorTitle,
    EditorSkill1, EditorSkill2, EditorSkill3, EditorSkill4,
    EditorHealth, EditorStamina, EditorMana, ChineseGameTextCount
};

bool PortraitEditorTextVisible();
bool UI_SetChineseGameText(ChineseGameText id, int x, int y, int width, int height,
                          const char *text, float size, unsigned rgb,
                          const unsigned char *bitmap, int stride, int bx, int by);
void UI_ClearChineseGameText(ChineseGameText id);
void UI_CaptureChineseGameText(const unsigned char *screen);

#endif
