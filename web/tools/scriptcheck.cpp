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
    forceUseScripts      = true;
    Engine.usingDataFile = false;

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
