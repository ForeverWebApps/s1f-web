// Forever 1.5.x script variables/functions on top of the public engine. See ScriptForever.hpp.
#include "RetroEngine.hpp"
#include <ctime>

int cameraDirection       = 0;
int drawLayerDirection[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
int voiceVolume           = 100;

// Variables with no engine-side effect here (Discord, controllers' LEDs/battery, update checks, ...)
// keep whatever the scripts store in them, so reads after writes behave sensibly.
static int foreverVarStore[VAR_MAX_CNT];

// keyPress[n]/keyDown[n]: slot 0 means "any controller" and 1 is player 1. There is one input source
// here (keyboard, gamepad and the touch d-pad are merged), so both map to it; other slots read as 0.
static inline bool IsPlayerOneSlot(int inputSlot) { return inputSlot <= 1; }

static bool *InputField(InputData *data, int varID, int firstVar)
{
    switch (varID - firstVar) {
        case 0: return &data->up;
        case 1: return &data->down;
        case 2: return &data->left;
        case 3: return &data->right;
        case 4: return &data->A;
        case 5: return &data->B;
        case 6: return &data->C;
        case 7: return &data->X;
        case 8: return &data->Y;
        case 9: return &data->Z;
        case 10: return &data->L;
        case 11: return &data->R;
        case 12: return &data->start;
        case 13: return &data->select;
        default: return NULL;
    }
}

static int SystemTimeField(int varID)
{
    time_t now   = time(NULL);
    struct tm *t = localtime(&now);
    if (!t)
        return 0;
    switch (varID) {
        case VAR_SYSTEMTIMEYEAR: return t->tm_year + 1900;
        case VAR_SYSTEMTIMEMONTH: return t->tm_mon + 1;
        case VAR_SYSTEMTIMEDAY: return t->tm_mday;
        case VAR_SYSTEMTIMEHOUR: return t->tm_hour;
        case VAR_SYSTEMTIMEMINUTE: return t->tm_min;
        case VAR_SYSTEMTIMESECOND: return t->tm_sec;
        case VAR_SYSTEMTIMEDAYOFWEEK: return t->tm_wday;
        default: return 0;
    }
}

int GetForeverVariable(int varID, int arrayVal, int inputSlot)
{
    if (varID >= VAR_KEYDOWNUP && varID <= VAR_KEYDOWNSELECT)
        return IsPlayerOneSlot(inputSlot) ? *InputField(&inputDown, varID, VAR_KEYDOWNUP) : 0;
    if (varID >= VAR_KEYPRESSUP && varID <= VAR_KEYPRESSSELECT)
        return IsPlayerOneSlot(inputSlot) ? *InputField(&inputPress, varID, VAR_KEYPRESSUP) : 0;
    if (varID >= VAR_OBJECTVALUE48 && varID <= VAR_OBJECTVALUE63)
        return objectEntityList[arrayVal].values[48 + (varID - VAR_OBJECTVALUE48)];
    if (varID >= VAR_CAMERADRAWLAYER0DIRECTION && varID <= VAR_CAMERADRAWLAYER7DIRECTION)
        return drawLayerDirection[varID - VAR_CAMERADRAWLAYER0DIRECTION];
    if (varID >= VAR_SYSTEMTIMEYEAR && varID <= VAR_SYSTEMTIMEDAYOFWEEK)
        return SystemTimeField(varID);

    switch (varID) {
        case VAR_OBJECTXSCALE: return objectEntityList[arrayVal].xscale;
        case VAR_OBJECTYSCALE: return objectEntityList[arrayVal].yscale;
        case VAR_OBJECTKEYFLIP: return objectEntityList[arrayVal].keyFlip;

        // One screen/camera on this engine (upstream RSDKv4 REV03 does the same)
        case VAR_SCREENCURRENTID: return 0;
        case VAR_CAMERAENABLED: return arrayVal == 0 ? cameraEnabled : 0;
        case VAR_CAMERATARGET: return arrayVal == 0 ? cameraTarget : 0;
        case VAR_CAMERASTYLE: return arrayVal == 0 ? cameraStyle : 0;
        case VAR_CAMERAXPOS: return arrayVal == 0 ? cameraXPos : 0;
        case VAR_CAMERAYPOS: return arrayVal == 0 ? cameraYPos : 0;
        case VAR_CAMERAADJUSTY: return arrayVal == 0 ? cameraAdjustY : 0;
        case VAR_CAMERADIRECTION: return cameraDirection;

        case VAR_TEMP8: return scriptEng.temp[8];
        case VAR_TEMP9: return scriptEng.temp[9];
        case VAR_TEMP10: return scriptEng.temp[10];

        case VAR_MENU3SELECTION:
        case VAR_MENU4SELECTION:
        case VAR_MENU5SELECTION:
        case VAR_MENU6SELECTION:
        case VAR_MENU7SELECTION:
        case VAR_MENU8SELECTION: return gameMenu[2 + (varID - VAR_MENU3SELECTION)].selection1;

        case VAR_ENGINEVOICEVOLUME: return voiceVolume;
        case VAR_OPTIONSDEVMENUFLAG: return Engine.devMenu;
        case VAR_OPTIONSENGINEDEBUGMODE: return engineDebugMode;
        case VAR_ENGINEGAMETYPE: return 0; // 0 = standalone release (1 would be the Sonic Origins data)
        case VAR_ENGINEENTITYCOUNT: return ENTITY_COUNT;
        case VAR_ENGINEWINDOWFOCUSED: return Engine.hasFocus;
        case VAR_GAMECHECKFORUPDATES: return 0;
        case VAR_DISCORDENABLERPC: return 0;

        default: return (varID >= 0 && varID < VAR_MAX_CNT) ? foreverVarStore[varID] : 0;
    }
}

void SetForeverVariable(int varID, int arrayVal, int inputSlot, int value)
{
    if (varID >= VAR_KEYDOWNUP && varID <= VAR_KEYDOWNSELECT) {
        if (IsPlayerOneSlot(inputSlot))
            *InputField(&inputDown, varID, VAR_KEYDOWNUP) = value != 0;
        return;
    }
    if (varID >= VAR_KEYPRESSUP && varID <= VAR_KEYPRESSSELECT) {
        if (IsPlayerOneSlot(inputSlot))
            *InputField(&inputPress, varID, VAR_KEYPRESSUP) = value != 0;
        return;
    }
    if (varID >= VAR_OBJECTVALUE48 && varID <= VAR_OBJECTVALUE63) {
        objectEntityList[arrayVal].values[48 + (varID - VAR_OBJECTVALUE48)] = value;
        return;
    }
    if (varID >= VAR_CAMERADRAWLAYER0DIRECTION && varID <= VAR_CAMERADRAWLAYER7DIRECTION) {
        drawLayerDirection[varID - VAR_CAMERADRAWLAYER0DIRECTION] = value & 3;
        return;
    }

    switch (varID) {
        case VAR_OBJECTXSCALE: objectEntityList[arrayVal].xscale = value; break;
        case VAR_OBJECTYSCALE: objectEntityList[arrayVal].yscale = value; break;
        case VAR_OBJECTKEYFLIP: objectEntityList[arrayVal].keyFlip = value & 3; break;

        case VAR_CAMERAENABLED:
            if (arrayVal == 0)
                cameraEnabled = value;
            break;
        case VAR_CAMERATARGET:
            if (arrayVal == 0)
                cameraTarget = value;
            break;
        case VAR_CAMERASTYLE:
            if (arrayVal == 0)
                cameraStyle = value;
            break;
        case VAR_CAMERAXPOS:
            if (arrayVal == 0)
                cameraXPos = value;
            break;
        case VAR_CAMERAYPOS:
            if (arrayVal == 0)
                cameraYPos = value;
            break;
        case VAR_CAMERAADJUSTY:
            if (arrayVal == 0)
                cameraAdjustY = value;
            break;
        case VAR_CAMERADIRECTION: cameraDirection = value & 3; break;

        case VAR_TEMP8: scriptEng.temp[8] = value; break;
        case VAR_TEMP9: scriptEng.temp[9] = value; break;
        case VAR_TEMP10: scriptEng.temp[10] = value; break;

        case VAR_MENU3SELECTION:
        case VAR_MENU4SELECTION:
        case VAR_MENU5SELECTION:
        case VAR_MENU6SELECTION:
        case VAR_MENU7SELECTION:
        case VAR_MENU8SELECTION: gameMenu[2 + (varID - VAR_MENU3SELECTION)].selection1 = value; break;

        case VAR_ENGINEVOICEVOLUME: voiceVolume = value < 0 ? 0 : (value > 100 ? 100 : value); break;
        case VAR_OPTIONSDEVMENUFLAG: Engine.devMenu = value != 0; break;
        case VAR_OPTIONSENGINEDEBUGMODE: engineDebugMode = value != 0; break;

        // read-only
        case VAR_SCREENCURRENTID:
        case VAR_ENGINEGAMETYPE:
        case VAR_ENGINEENTITYCOUNT:
        case VAR_ENGINEWINDOWFOCUSED: break;

        default:
            if (varID >= 0 && varID < VAR_MAX_CNT)
                foreverVarStore[varID] = value;
            break;
    }
}

bool ProcessForeverFunction(int opcode, int *operands)
{
    switch (opcode) {
        // Discord rich presence, controller LEDs and input-slot assignment don't exist in this build.
        // tempStr* strings only feed rich presence, so IntToStr has nothing to produce either.
        case FUNC_ASSIGNINPUTSLOTTODEVICE:
        case FUNC_SETPRESENCEDETAILS:
        case FUNC_SETPRESENCESTATE:
        case FUNC_SETPRESENCELARGEIMAGE:
        case FUNC_SETPRESENCESMALLIMAGE:
        case FUNC_SETPRESENCESMALLTEXT:
        case FUNC_UPDATEPRESENCE:
        case FUNC_CLEARPRESENCETYPE:
        case FUNC_SETCONTROLLERLEDCOLOUR:
        case FUNC_INTTOSTR: return true;

        // Spindash charge: 100 = normal pitch, 200 = one octave up
        case FUNC_SETSFXPITCH: SetSfxPitch(operands[0], operands[1]); return true;

        case FUNC_SETCLASSICFADEOUT: SetFade(2, operands[0], operands[1], operands[2], operands[3]); return true;
        case FUNC_SETCLASSICFADEIN: SetFade(3, operands[0], operands[1], operands[2], operands[3]); return true;
        case FUNC_DRAWCLASSICFADEOUT:
            DrawClassicFadeOrdered(operands[0], operands[1], operands[2], operands[3], operands[4], operands[5], operands[6], operands[7], false);
            return true;
        case FUNC_DRAWCLASSICFADEIN:
            DrawClassicFadeOrdered(operands[0], operands[1], operands[2], operands[3], operands[4], operands[5], operands[6], operands[7], true);
            return true;

        default: return false;
    }
}

// ---------------------------------------------------------------------------------------------
// Mirror mode. The world (draw layers 0-5 and tile layers) is flipped by camera.direction, and
// layer 6 (HUD) by camera.direction XOR camera.drawLayer6Direction, so with both set to FLIP_X the
// level is mirrored and the HUD stays readable. Layers are drawn in order into one framebuffer, so
// the flip is applied to what's already drawn whenever the wanted orientation changes.

static int mirrorPending    = -1; // orientation of what's in the framebuffer so far; -1 = not started
static bool mirrorLayerDone = false;

static void FlipFrameBuffer(int flip)
{
#if RETRO_SOFTWARE_RENDER
    if (!flip || !Engine.frameBuffer)
        return;
    ushort *fb = Engine.frameBuffer;
    if (flip & FLIP_X) {
        for (int y = 0; y < SCREEN_YSIZE; ++y) {
            ushort *row = &fb[y * GFX_LINESIZE];
            for (int l = 0, r = SCREEN_XSIZE - 1; l < r; ++l, --r) {
                ushort t = row[l];
                row[l]   = row[r];
                row[r]   = t;
            }
        }
    }
    if (flip & FLIP_Y) {
        for (int top = 0, bot = SCREEN_YSIZE - 1; top < bot; ++top, --bot) {
            ushort *a = &fb[top * GFX_LINESIZE];
            ushort *b = &fb[bot * GFX_LINESIZE];
            for (int x = 0; x < SCREEN_XSIZE; ++x) {
                ushort t = a[x];
                a[x]     = b[x];
                b[x]     = t;
            }
        }
    }
#endif
}

void ApplyMirrorForLayer(int layer)
{
    if (layer != 6)
        return;
    int world = cameraDirection;
    int hud   = cameraDirection ^ drawLayerDirection[6];
    FlipFrameBuffer(world ^ hud);
    mirrorPending   = hud;
    mirrorLayerDone = true;
}

void FinishMirrorFrame()
{
    FlipFrameBuffer(mirrorLayerDone ? mirrorPending : cameraDirection);
    mirrorPending   = -1;
    mirrorLayerDone = false;
}
