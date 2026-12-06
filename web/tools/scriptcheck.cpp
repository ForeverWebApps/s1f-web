// Compiles every stage's scripts with the engine's own compiler and lists every unknown
// opcode/operand, instead of stopping at the first one like the game does.
// Build + run: web/tools/scriptcheck.sh <game folder with Data/ and Scripts/>
#include "RetroEngine.hpp"
#include <unistd.h>

int main(int argc, char *argv[])
{
    if (argc < 2 || chdir(argv[1]) != 0) {
        printf("usage: scriptcheck <game folder>\n");
        return 1;
    }

    scriptCheckMode = true;
    InitUserdata();
    // The game folder is the current directory here, not BASE_PATH
    StrCopy(gamePath, "./");
#if RETRO_USE_MOD_LOADER
    StrCopy(modsPath, "./");
    InitMods(); // e.g. Sonic 2 Absolute ships as mods/ on top of the base game's Data.rsdk.xmf
#endif
    forceUseScripts      = true;
    Engine.usingDataFile = false;
    // Packed base-game data, if present (loose Data/ folders are used otherwise)
    const char *packs[] = { "Data.rsdk", "Data.rsdk.xmf" };
    for (int p = 0; p < 2; ++p) {
        FILE *f = fopen(packs[p], "rb");
        if (f) {
            fclose(f);
            CheckRSDKFile(packs[p]);
            printf("PACK\t%s\n", packs[p]);
        }
    }

    if (!Engine.LoadGameConfig("Data/Game/GameConfig.bin")) {
        printf("Could not load Data/Game/GameConfig.bin\n");
        return 1;
    }

    for (int list = 0; list < STAGELIST_MAX; ++list) {
        for (int pos = 0; pos < stageListCount[list]; ++pos) {
            printf("STAGE\t%s\t%s\n", stageListNames[list], stageList[list][pos].folder);
            fflush(stdout);
            currentStageFolder[0] = 0; // force a full reload
            activeStageList       = list;
            stageListPosition     = pos;
            Engine.gameMode       = ENGINE_MAINGAME;
            LoadStageFiles();
            if (Engine.gameMode == ENGINE_SCRIPTERROR) {
                printf("FATAL\t");
                for (int r = 0; r < gameMenu[0].rowCount; ++r) {
                    for (int c = 0; c < gameMenu[0].entrySize[r]; ++c) putchar((char)gameMenu[0].textData[gameMenu[0].entryStart[r] + c]);
                    putchar(' ');
                }
                putchar('\n');
            }
        }
    }
    printf("DONE\n");
    return 0;
}
