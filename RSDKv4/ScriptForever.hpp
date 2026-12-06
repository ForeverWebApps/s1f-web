#ifndef SCRIPT_FOREVER_H
#define SCRIPT_FOREVER_H

// Script features added by the Sonic Forever 1.5.x engine (closed source) on top of the public
// TeamForever-v4-1.3 engine. Names come from the 1.5.2 release; behaviour is reconstructed from how
// the 1.5.2 scripts use them, the upstream RSDKv4 decompilation (REV03/Origins), or left as plain
// storage where the effect can't apply here (Discord, controller LEDs, update checks).
//
// Each list keeps an enum and its script-visible name table in sync. New entries go at the END.

// X(enum id, script name)
#define FOREVER_VARIABLES(X)                                                                                                                         \
    X(VAR_OBJECTXSCALE, "object.xscale")                                                                                                             \
    X(VAR_OBJECTYSCALE, "object.yscale")                                                                                                             \
    X(VAR_OBJECTKEYFLIP, "object.keyFlip")                                                                                                           \
    X(VAR_KEYDOWNUP, "keyDown.up")                                                                                                                   \
    X(VAR_KEYDOWNDOWN, "keyDown.down")                                                                                                               \
    X(VAR_KEYDOWNLEFT, "keyDown.left")                                                                                                               \
    X(VAR_KEYDOWNRIGHT, "keyDown.right")                                                                                                             \
    X(VAR_KEYDOWNBUTTONA, "keyDown.buttonA")                                                                                                         \
    X(VAR_KEYDOWNBUTTONB, "keyDown.buttonB")                                                                                                         \
    X(VAR_KEYDOWNBUTTONC, "keyDown.buttonC")                                                                                                         \
    X(VAR_KEYDOWNBUTTONX, "keyDown.buttonX")                                                                                                         \
    X(VAR_KEYDOWNBUTTONY, "keyDown.buttonY")                                                                                                         \
    X(VAR_KEYDOWNBUTTONZ, "keyDown.buttonZ")                                                                                                         \
    X(VAR_KEYDOWNBUTTONL, "keyDown.buttonL")                                                                                                         \
    X(VAR_KEYDOWNBUTTONR, "keyDown.buttonR")                                                                                                         \
    X(VAR_KEYDOWNSTART, "keyDown.start")                                                                                                             \
    X(VAR_KEYDOWNSELECT, "keyDown.select")                                                                                                           \
    X(VAR_KEYPRESSUP, "keyPress.up")                                                                                                                 \
    X(VAR_KEYPRESSDOWN, "keyPress.down")                                                                                                             \
    X(VAR_KEYPRESSLEFT, "keyPress.left")                                                                                                             \
    X(VAR_KEYPRESSRIGHT, "keyPress.right")                                                                                                           \
    X(VAR_KEYPRESSBUTTONA, "keyPress.buttonA")                                                                                                       \
    X(VAR_KEYPRESSBUTTONB, "keyPress.buttonB")                                                                                                       \
    X(VAR_KEYPRESSBUTTONC, "keyPress.buttonC")                                                                                                       \
    X(VAR_KEYPRESSBUTTONX, "keyPress.buttonX")                                                                                                       \
    X(VAR_KEYPRESSBUTTONY, "keyPress.buttonY")                                                                                                       \
    X(VAR_KEYPRESSBUTTONZ, "keyPress.buttonZ")                                                                                                       \
    X(VAR_KEYPRESSBUTTONL, "keyPress.buttonL")                                                                                                       \
    X(VAR_KEYPRESSBUTTONR, "keyPress.buttonR")                                                                                                       \
    X(VAR_KEYPRESSSTART, "keyPress.start")                                                                                                           \
    X(VAR_KEYPRESSSELECT, "keyPress.select")                                                                                                         \
    X(VAR_SCREENCURRENTID, "screen.currentID")                                                                                                       \
    X(VAR_CAMERAENABLED, "camera.enabled")                                                                                                           \
    X(VAR_CAMERATARGET, "camera.target")                                                                                                             \
    X(VAR_CAMERASTYLE, "camera.style")                                                                                                               \
    X(VAR_CAMERAXPOS, "camera.xpos")                                                                                                                 \
    X(VAR_CAMERAYPOS, "camera.ypos")                                                                                                                 \
    X(VAR_CAMERAADJUSTY, "camera.adjustY")                                                                                                           \
    X(VAR_TEMP8, "temp8")                                                                                                                            \
    X(VAR_TEMP9, "temp9")                                                                                                                            \
    X(VAR_TEMP10, "temp10")                                                                                                                          \
    X(VAR_OBJECTVALUE48, "object.value48")                                                                                                           \
    X(VAR_OBJECTVALUE49, "object.value49")                                                                                                           \
    X(VAR_OBJECTVALUE50, "object.value50")                                                                                                           \
    X(VAR_OBJECTVALUE51, "object.value51")                                                                                                           \
    X(VAR_OBJECTVALUE52, "object.value52")                                                                                                           \
    X(VAR_OBJECTVALUE53, "object.value53")                                                                                                           \
    X(VAR_OBJECTVALUE54, "object.value54")                                                                                                           \
    X(VAR_OBJECTVALUE55, "object.value55")                                                                                                           \
    X(VAR_OBJECTVALUE56, "object.value56")                                                                                                           \
    X(VAR_OBJECTVALUE57, "object.value57")                                                                                                           \
    X(VAR_OBJECTVALUE58, "object.value58")                                                                                                           \
    X(VAR_OBJECTVALUE59, "object.value59")                                                                                                           \
    X(VAR_OBJECTVALUE60, "object.value60")                                                                                                           \
    X(VAR_OBJECTVALUE61, "object.value61")                                                                                                           \
    X(VAR_OBJECTVALUE62, "object.value62")                                                                                                           \
    X(VAR_OBJECTVALUE63, "object.value63")                                                                                                           \
    X(VAR_TEMPSTR0, "tempStr0")                                                                                                                      \
    X(VAR_TEMPSTR1, "tempStr1")                                                                                                                      \
    X(VAR_TEMPSTR2, "tempStr2")                                                                                                                      \
    X(VAR_TEMPSTR3, "tempStr3")                                                                                                                      \
    X(VAR_TEMPSTR4, "tempStr4")                                                                                                                      \
    X(VAR_TEMPSTR5, "tempStr5")                                                                                                                      \
    X(VAR_TEMPSTR6, "tempStr6")                                                                                                                      \
    X(VAR_TEMPSTR7, "tempStr7")                                                                                                                      \
    X(VAR_TEMPSTR8, "tempStr8")                                                                                                                      \
    X(VAR_TEMPSTR9, "tempStr9")                                                                                                                      \
    X(VAR_TEMPSTR10, "tempStr10")                                                                                                                    \
    X(VAR_KEYPRESSED, "key.pressed")                                                                                                                 \
    X(VAR_KEYDOWN, "key.down")                                                                                                                       \
    X(VAR_CONTROLLERVIBRATIONENABLED, "controller.vibrationEnabled")                                                                                 \
    X(VAR_CONTROLLERPRESSED, "controller.pressed")                                                                                                   \
    X(VAR_CONTROLLERDOWN, "controller.down")                                                                                                         \
    X(VAR_CONTROLLERDEVICE, "controller.device")                                                                                                     \
    X(VAR_CONTROLLERWIRED, "controller.wired")                                                                                                       \
    X(VAR_CONTROLLERBATTERYLEVEL, "controller.batteryLevel")                                                                                         \
    X(VAR_MOUSEMOVED, "mouse.moved")                                                                                                                 \
    X(VAR_MOUSEHIDE, "mouse.hide")                                                                                                                   \
    X(VAR_MOUSE1PRESSED, "mouse1.pressed")                                                                                                           \
    X(VAR_MOUSE2PRESSED, "mouse2.pressed")                                                                                                           \
    X(VAR_ENGINEVOICEVOLUME, "engine.voiceVolume")                                                                                                   \
    X(VAR_SFXGLOBALCOUNT, "sfx.globalCount")                                                                                                         \
    X(VAR_SFXSTAGECOUNT, "sfx.stageCount")                                                                                                           \
    X(VAR_SCREENTINTTABLE, "screen.tintTable")                                                                                                       \
    X(VAR_CAMERADIRECTION, "camera.direction")                                                                                                       \
    X(VAR_CAMERADRAWLAYER0DIRECTION, "camera.drawLayer0Direction")                                                                                   \
    X(VAR_CAMERADRAWLAYER1DIRECTION, "camera.drawLayer1Direction")                                                                                   \
    X(VAR_CAMERADRAWLAYER2DIRECTION, "camera.drawLayer2Direction")                                                                                   \
    X(VAR_CAMERADRAWLAYER3DIRECTION, "camera.drawLayer3Direction")                                                                                   \
    X(VAR_CAMERADRAWLAYER4DIRECTION, "camera.drawLayer4Direction")                                                                                   \
    X(VAR_CAMERADRAWLAYER5DIRECTION, "camera.drawLayer5Direction")                                                                                   \
    X(VAR_CAMERADRAWLAYER6DIRECTION, "camera.drawLayer6Direction")                                                                                   \
    X(VAR_CAMERADRAWLAYER7DIRECTION, "camera.drawLayer7Direction")                                                                                   \
    X(VAR_SYSTEMTIMEYEAR, "system.timeYear")                                                                                                         \
    X(VAR_SYSTEMTIMEMONTH, "system.timeMonth")                                                                                                       \
    X(VAR_SYSTEMTIMEDAY, "system.timeDay")                                                                                                           \
    X(VAR_SYSTEMTIMEHOUR, "system.timeHour")                                                                                                         \
    X(VAR_SYSTEMTIMEMINUTE, "system.timeMinute")                                                                                                     \
    X(VAR_SYSTEMTIMESECOND, "system.timeSecond")                                                                                                     \
    X(VAR_SYSTEMTIMEDAYOFWEEK, "system.timeDayOfWeek")                                                                                               \
    X(VAR_GAMECHECKFORUPDATES, "game.checkForUpdates")                                                                                               \
    X(VAR_DISCORDENABLERPC, "discord.enableRPC")                                                                                                     \
    X(VAR_OPTIONSDEVMENUFLAG, "options.devMenuFlag")                                                                                                 \
    X(VAR_OPTIONSENGINEDEBUGMODE, "options.engineDebugMode")                                                                                         \
    X(VAR_ENGINEGAMETYPE, "engine.gameType")                                                                                                         \
    X(VAR_ENGINEENTITYCOUNT, "engine.entityCount")                                                                                                   \
    X(VAR_PLAYTIMEDAYS, "playtime.days")                                                                                                             \
    X(VAR_PLAYTIMEHOURS, "playtime.hours")                                                                                                           \
    X(VAR_PLAYTIMEMINUTES, "playtime.minutes")                                                                                                       \
    X(VAR_PLAYTIMESECONDS, "playtime.seconds")                                                                                                       \
    X(VAR_GAMENETWORKPING, "game.networkPing")                                                                                                       \
    X(VAR_ENGINEWINDOWFOCUSED, "engine.windowFocused")                                                                                               \
    X(VAR_MENU3SELECTION, "menu3.selection")                                                                                                         \
    X(VAR_MENU4SELECTION, "menu4.selection")                                                                                                         \
    X(VAR_MENU5SELECTION, "menu5.selection")                                                                                                         \
    X(VAR_MENU6SELECTION, "menu6.selection")                                                                                                         \
    X(VAR_MENU7SELECTION, "menu7.selection")                                                                                                         \
    X(VAR_MENU8SELECTION, "menu8.selection")                                                                                                         \
    X(VAR_TEMPSTRUSERNAME, "tempStrUsername")                                                                                                        \
    X(VAR_ENGINEUSERNAMELENGTH, "engine.usernameLength")                                                                                             \
    X(VAR_GAMEDLCOVERRIDE, "game.DLCOverride")

// X(enum id, script name, operand count). Only functions the Sonic 1 Forever 1.5.2 scripts call are
// listed: an unused one would need a guessed operand count, and a wrong count breaks compilation.
#define FOREVER_FUNCTIONS(X)                                                                                                                         \
    X(FUNC_ASSIGNINPUTSLOTTODEVICE, "AssignInputSlotToDevice", 2)                                                                                    \
    X(FUNC_SETPRESENCEDETAILS, "SetPresenceDetails", 1)                                                                                              \
    X(FUNC_SETPRESENCESTATE, "SetPresenceState", 1)                                                                                                  \
    X(FUNC_SETPRESENCELARGEIMAGE, "SetPresenceLargeImage", 2)                                                                                        \
    X(FUNC_SETPRESENCESMALLIMAGE, "SetPresenceSmallImage", 2)                                                                                        \
    X(FUNC_SETPRESENCESMALLTEXT, "SetPresenceSmallText", 1)                                                                                          \
    X(FUNC_UPDATEPRESENCE, "UpdatePresence", 0)                                                                                                      \
    X(FUNC_CLEARPRESENCETYPE, "ClearPresenceType", 1)                                                                                                \
    X(FUNC_SETCONTROLLERLEDCOLOUR, "SetControllerLEDColour", 4)                                                                                      \
    X(FUNC_SETSFXPITCH, "SetSfxPitch", 2)                                                                                                            \
    X(FUNC_INTTOSTR, "IntToStr", 3)                                                                                                                  \
    X(FUNC_SETCLASSICFADEOUT, "SetClassicFadeOut", 4)                                                                                                \
    X(FUNC_SETCLASSICFADEIN, "SetClassicFadeIn", 4)                                                                                                  \
    X(FUNC_DRAWCLASSICFADEOUT, "DrawClassicFadeOut", 8)                                                                                              \
    X(FUNC_DRAWCLASSICFADEIN, "DrawClassicFadeIn", 8)

// Script variable / opcode IDs (index into variableNames[] / functions[] in Script.cpp)
enum ScrVar {
    VAR_TEMP0,
    VAR_TEMP1,
    VAR_TEMP2,
    VAR_TEMP3,
    VAR_TEMP4,
    VAR_TEMP5,
    VAR_TEMP6,
    VAR_TEMP7,
    VAR_CHECKRESULT,
    VAR_ARRAYPOS0,
    VAR_ARRAYPOS1,
    VAR_ARRAYPOS2,
    VAR_ARRAYPOS3,
    VAR_ARRAYPOS4,
    VAR_ARRAYPOS5,
    VAR_ARRAYPOS6,
    VAR_ARRAYPOS7,
    VAR_GLOBAL,
    VAR_LOCAL,
    VAR_OBJECTENTITYPOS,
    VAR_OBJECTGROUPID,
    VAR_OBJECTTYPE,
    VAR_OBJECTPROPERTYVALUE,
    VAR_OBJECTXPOS,
    VAR_OBJECTYPOS,
    VAR_OBJECTIXPOS,
    VAR_OBJECTIYPOS,
    VAR_OBJECTXVEL,
    VAR_OBJECTYVEL,
    VAR_OBJECTSPEED,
    VAR_OBJECTSTATE,
    VAR_OBJECTROTATION,
    VAR_OBJECTSCALE,
    VAR_OBJECTPRIORITY,
    VAR_OBJECTDRAWORDER,
    VAR_OBJECTDIRECTION,
    VAR_OBJECTINKEFFECT,
    VAR_OBJECTALPHA,
    VAR_OBJECTFRAME,
    VAR_OBJECTANIMATION,
    VAR_OBJECTPREVANIMATION,
    VAR_OBJECTANIMATIONSPEED,
    VAR_OBJECTANIMATIONTIMER,
    VAR_OBJECTANGLE,
    VAR_OBJECTLOOKPOSX,
    VAR_OBJECTLOOKPOSY,
    VAR_OBJECTCOLLISIONMODE,
    VAR_OBJECTCOLLISIONPLANE,
    VAR_OBJECTCONTROLMODE,
    VAR_OBJECTCONTROLLOCK,
    VAR_OBJECTPUSHING,
    VAR_OBJECTVISIBLE,
    VAR_OBJECTTILECOLLISIONS,
    VAR_OBJECTINTERACTION,
    VAR_OBJECTGRAVITY,
    VAR_OBJECTUP,
    VAR_OBJECTDOWN,
    VAR_OBJECTLEFT,
    VAR_OBJECTRIGHT,
    VAR_OBJECTJUMPPRESS,
    VAR_OBJECTJUMPHOLD,
    VAR_OBJECTSCROLLTRACKING,
    VAR_OBJECTFLOORSENSORL,
    VAR_OBJECTFLOORSENSORC,
    VAR_OBJECTFLOORSENSORR,
#if !RETRO_REV00
    VAR_OBJECTFLOORSENSORLC,
    VAR_OBJECTFLOORSENSORRC,
#endif
    VAR_OBJECTCOLLISIONLEFT,
    VAR_OBJECTCOLLISIONTOP,
    VAR_OBJECTCOLLISIONRIGHT,
    VAR_OBJECTCOLLISIONBOTTOM,
    VAR_OBJECTOUTOFBOUNDS,
    VAR_OBJECTSPRITESHEET,
    VAR_OBJECTVALUE0,
    VAR_OBJECTVALUE1,
    VAR_OBJECTVALUE2,
    VAR_OBJECTVALUE3,
    VAR_OBJECTVALUE4,
    VAR_OBJECTVALUE5,
    VAR_OBJECTVALUE6,
    VAR_OBJECTVALUE7,
    VAR_OBJECTVALUE8,
    VAR_OBJECTVALUE9,
    VAR_OBJECTVALUE10,
    VAR_OBJECTVALUE11,
    VAR_OBJECTVALUE12,
    VAR_OBJECTVALUE13,
    VAR_OBJECTVALUE14,
    VAR_OBJECTVALUE15,
    VAR_OBJECTVALUE16,
    VAR_OBJECTVALUE17,
    VAR_OBJECTVALUE18,
    VAR_OBJECTVALUE19,
    VAR_OBJECTVALUE20,
    VAR_OBJECTVALUE21,
    VAR_OBJECTVALUE22,
    VAR_OBJECTVALUE23,
    VAR_OBJECTVALUE24,
    VAR_OBJECTVALUE25,
    VAR_OBJECTVALUE26,
    VAR_OBJECTVALUE27,
    VAR_OBJECTVALUE28,
    VAR_OBJECTVALUE29,
    VAR_OBJECTVALUE30,
    VAR_OBJECTVALUE31,
    VAR_OBJECTVALUE32,
    VAR_OBJECTVALUE33,
    VAR_OBJECTVALUE34,
    VAR_OBJECTVALUE35,
    VAR_OBJECTVALUE36,
    VAR_OBJECTVALUE37,
    VAR_OBJECTVALUE38,
    VAR_OBJECTVALUE39,
    VAR_OBJECTVALUE40,
    VAR_OBJECTVALUE41,
    VAR_OBJECTVALUE42,
    VAR_OBJECTVALUE43,
    VAR_OBJECTVALUE44,
    VAR_OBJECTVALUE45,
    VAR_OBJECTVALUE46,
    VAR_OBJECTVALUE47,
    VAR_STAGESTATE,
    VAR_STAGEACTIVELIST,
    VAR_STAGELISTPOS,
    VAR_STAGETIMEENABLED,
    VAR_STAGEMILLISECONDS,
    VAR_STAGESECONDS,
    VAR_STAGEMINUTES,
    VAR_STAGEACTNUM,
    VAR_STAGEPAUSEENABLED,
    VAR_STAGELISTSIZE,
    VAR_STAGENEWXBOUNDARY1,
    VAR_STAGENEWXBOUNDARY2,
    VAR_STAGENEWYBOUNDARY1,
    VAR_STAGENEWYBOUNDARY2,
    VAR_STAGECURXBOUNDARY1,
    VAR_STAGECURXBOUNDARY2,
    VAR_STAGECURYBOUNDARY1,
    VAR_STAGECURYBOUNDARY2,
    VAR_STAGEDEFORMATIONDATA0,
    VAR_STAGEDEFORMATIONDATA1,
    VAR_STAGEDEFORMATIONDATA2,
    VAR_STAGEDEFORMATIONDATA3,
    VAR_STAGEWATERLEVEL,
    VAR_STAGEACTIVELAYER,
    VAR_STAGEMIDPOINT,
    VAR_STAGEPLAYERLISTPOS,
    VAR_STAGEDEBUGMODE,
    VAR_STAGEENTITYPOS,
    VAR_SCREENCAMERAENABLED,
    VAR_SCREENCAMERATARGET,
    VAR_SCREENCAMERASTYLE,
    VAR_SCREENCAMERAX,
    VAR_SCREENCAMERAY,
    VAR_SCREENDRAWLISTSIZE,
    VAR_SCREENXCENTER,
    VAR_SCREENYCENTER,
    VAR_SCREENXSIZE,
    VAR_SCREENYSIZE,
    VAR_SCREENXOFFSET,
    VAR_SCREENYOFFSET,
    VAR_SCREENSHAKEX,
    VAR_SCREENSHAKEY,
    VAR_SCREENADJUSTCAMERAY,
    VAR_TOUCHSCREENDOWN,
    VAR_TOUCHSCREENXPOS,
    VAR_TOUCHSCREENYPOS,
    VAR_MUSICVOLUME,
    VAR_MUSICCURRENTTRACK,
    VAR_MUSICPOSITION,
    VAR_INPUTDOWNUP,
    VAR_INPUTDOWNDOWN,
    VAR_INPUTDOWNLEFT,
    VAR_INPUTDOWNRIGHT,
    VAR_INPUTDOWNBUTTONA,
    VAR_INPUTDOWNBUTTONB,
    VAR_INPUTDOWNBUTTONC,
    VAR_INPUTDOWNBUTTONX,
    VAR_INPUTDOWNBUTTONY,
    VAR_INPUTDOWNBUTTONZ,
    VAR_INPUTDOWNBUTTONL,
    VAR_INPUTDOWNBUTTONR,
    VAR_INPUTDOWNSTART,
    VAR_INPUTDOWNSELECT,
    VAR_INPUTPRESSUP,
    VAR_INPUTPRESSDOWN,
    VAR_INPUTPRESSLEFT,
    VAR_INPUTPRESSRIGHT,
    VAR_INPUTPRESSBUTTONA,
    VAR_INPUTPRESSBUTTONB,
    VAR_INPUTPRESSBUTTONC,
    VAR_INPUTPRESSBUTTONX,
    VAR_INPUTPRESSBUTTONY,
    VAR_INPUTPRESSBUTTONZ,
    VAR_INPUTPRESSBUTTONL,
    VAR_INPUTPRESSBUTTONR,
    VAR_INPUTPRESSSTART,
    VAR_INPUTPRESSSELECT,
    VAR_MENU1SELECTION,
    VAR_MENU2SELECTION,
    VAR_TILELAYERXSIZE,
    VAR_TILELAYERYSIZE,
    VAR_TILELAYERTYPE,
    VAR_TILELAYERANGLE,
    VAR_TILELAYERXPOS,
    VAR_TILELAYERYPOS,
    VAR_TILELAYERZPOS,
    VAR_TILELAYERPARALLAXFACTOR,
    VAR_TILELAYERSCROLLSPEED,
    VAR_TILELAYERSCROLLPOS,
    VAR_TILELAYERDEFORMATIONOFFSET,
    VAR_TILELAYERDEFORMATIONOFFSETW,
    VAR_HPARALLAXPARALLAXFACTOR,
    VAR_HPARALLAXSCROLLSPEED,
    VAR_HPARALLAXSCROLLPOS,
    VAR_VPARALLAXPARALLAXFACTOR,
    VAR_VPARALLAXSCROLLSPEED,
    VAR_VPARALLAXSCROLLPOS,
    VAR_SCENE3DVERTEXCOUNT,
    VAR_SCENE3DFACECOUNT,
    VAR_SCENE3DPROJECTIONX,
    VAR_SCENE3DPROJECTIONY,
#if !RETRO_REV00
    VAR_SCENE3DFOGCOLOR,
    VAR_SCENE3DFOGSTRENGTH,
#endif
    VAR_VERTEXBUFFERX,
    VAR_VERTEXBUFFERY,
    VAR_VERTEXBUFFERZ,
    VAR_VERTEXBUFFERU,
    VAR_VERTEXBUFFERV,
    VAR_FACEBUFFERA,
    VAR_FACEBUFFERB,
    VAR_FACEBUFFERC,
    VAR_FACEBUFFERD,
    VAR_FACEBUFFERFLAG,
    VAR_FACEBUFFERCOLOR,
    VAR_SAVERAM,
    VAR_ENGINESTATE,
#if RETRO_REV00
    VAR_ENGINEMESSAGE,
#endif
    VAR_ENGINELANGUAGE,
    VAR_ENGINEONLINEACTIVE,
    VAR_ENGINESFXVOLUME,
    VAR_ENGINEBGMVOLUME,
    VAR_ENGINEPLATFORMID, // v3-style device type aka Windows/Mac/Android/etc
    VAR_ENGINETRIALMODE,
    VAR_ENGINEDEVICETYPE,
#if RETRO_USE_HAPTICS
    VAR_HAPTICSENABLED,
#endif
#define FOREVER_VAR_ENUM(id, name) id,
    FOREVER_VARIABLES(FOREVER_VAR_ENUM)
#undef FOREVER_VAR_ENUM
    VAR_MAX_CNT
};

enum ScrFunc {
    FUNC_END,
    FUNC_EQUAL,
    FUNC_ADD,
    FUNC_SUB,
    FUNC_INC,
    FUNC_DEC,
    FUNC_MUL,
    FUNC_DIV,
    FUNC_SHR,
    FUNC_SHL,
    FUNC_AND,
    FUNC_OR,
    FUNC_XOR,
    FUNC_MOD,
    FUNC_FLIPSIGN,
    FUNC_CHECKEQUAL,
    FUNC_CHECKGREATER,
    FUNC_CHECKLOWER,
    FUNC_CHECKNOTEQUAL,
    FUNC_IFEQUAL,
    FUNC_IFGREATER,
    FUNC_IFGREATEROREQUAL,
    FUNC_IFLOWER,
    FUNC_IFLOWEROREQUAL,
    FUNC_IFNOTEQUAL,
    FUNC_ELSE,
    FUNC_ENDIF,
    FUNC_WEQUAL,
    FUNC_WGREATER,
    FUNC_WGREATEROREQUAL,
    FUNC_WLOWER,
    FUNC_WLOWEROREQUAL,
    FUNC_WNOTEQUAL,
    FUNC_LOOP,
    FUNC_FOREACHACTIVE,
    FUNC_FOREACHALL,
    FUNC_NEXT,
    FUNC_SWITCH,
    FUNC_BREAK,
    FUNC_ENDSWITCH,
    FUNC_RAND,
    FUNC_SIN,
    FUNC_COS,
    FUNC_SIN256,
    FUNC_COS256,
    FUNC_ATAN2,
    FUNC_INTERPOLATE,
    FUNC_INTERPOLATEXY,
    FUNC_LOADSPRITESHEET,
    FUNC_REMOVESPRITESHEET,
    FUNC_DRAWSPRITE,
    FUNC_DRAWSPRITEXY,
    FUNC_DRAWSPRITESCREENXY,
    FUNC_DRAWTINTRECT,
    FUNC_DRAWNUMBERS,
    FUNC_DRAWACTNAME,
    FUNC_DRAWMENU,
    FUNC_SPRITEFRAME,
    FUNC_EDITFRAME,
    FUNC_LOADPALETTE,
    FUNC_ROTATEPALETTE,
    FUNC_SETSCREENFADE,
    FUNC_SETCLASSICFADE,
    FUNC_SETACTIVEPALETTE,
    FUNC_SETPALETTEFADE,
    FUNC_SETPALETTEENTRY,
    FUNC_GETPALETTEENTRY,
    FUNC_COPYPALETTE,
    FUNC_CLEARSCREEN,
    FUNC_DRAWSPRITEFX,
    FUNC_DRAWSPRITESCREENFX,
    FUNC_LOADANIMATION,
    FUNC_SETUPMENU,
    FUNC_ADDMENUENTRY,
    FUNC_EDITMENUENTRY,
    FUNC_LOADSTAGE,
    FUNC_DRAWRECT,
    FUNC_CLASSICTINT,
    FUNC_RESETOBJECTENTITY,
    FUNC_BOXCOLLISIONTEST,
    FUNC_CREATETEMPOBJECT,
    FUNC_PROCESSOBJECTMOVEMENT,
    FUNC_PROCESSOBJECTCONTROL,
    FUNC_PROCESSANIMATION,
    FUNC_DRAWOBJECTANIMATION,
    FUNC_SETMUSICTRACK,
    FUNC_PLAYMUSIC,
    FUNC_STOPMUSIC,
    FUNC_PAUSEMUSIC,
    FUNC_RESUMEMUSIC,
    FUNC_SWAPMUSICTRACK,
    FUNC_PLAYSFX,
    FUNC_STOPSFX,
    FUNC_SETSFXATTRIBUTES,
    FUNC_OBJECTTILECOLLISION,
    FUNC_OBJECTTILEGRIP,
    FUNC_LOADVIDEO,
    FUNC_NEXTVIDEOFRAME,
    FUNC_NOT,
    FUNC_DRAW3DSCENE,
    FUNC_SETIDENTITYMATRIX,
    FUNC_MATRIXMULTIPLY,
    FUNC_MATRIXTRANSLATEXYZ,
    FUNC_MATRIXSCALEXYZ,
    FUNC_MATRIXROTATEX,
    FUNC_MATRIXROTATEY,
    FUNC_MATRIXROTATEZ,
    FUNC_MATRIXROTATEXYZ,
#if !RETRO_REV00
    FUNC_MATRIXINVERSE,
#endif
    FUNC_TRANSFORMVERTICES,
    FUNC_CALLFUNCTION,
    FUNC_RETURN,
    FUNC_SETLAYERDEFORMATION,
    FUNC_CHECKTOUCHRECT,
    FUNC_GETTILELAYERENTRY,
    FUNC_SETTILELAYERENTRY,
    FUNC_GETBIT,
    FUNC_SETBIT,
    FUNC_CLEARDRAWLIST,
    FUNC_ADDDRAWLISTENTITYREF,
    FUNC_GETDRAWLISTENTITYREF,
    FUNC_SETDRAWLISTENTITYREF,
    FUNC_GET16X16TILEINFO,
    FUNC_SET16X16TILEINFO,
    FUNC_COPY16X16TILE,
    FUNC_GETANIMATIONBYNAME,
    FUNC_READSAVERAM,
    FUNC_WRITESAVERAM,
#if RETRO_REV00 || RETRO_REV01
    FUNC_LOADTEXTFONT,
#endif
    FUNC_LOADTEXTFILE,
    FUNC_GETTEXTINFO,
#if RETRO_REV00 || RETRO_REV01
    FUNC_DRAWTEXT,
#endif
    FUNC_GETVERSIONNUMBER,
    FUNC_GETTABLEVALUE,
    FUNC_SETTABLEVALUE,
    FUNC_CHECKCURRENTSTAGEFOLDER,
    FUNC_ABS,
    FUNC_CALLNATIVEFUNCTION,
    FUNC_CALLNATIVEFUNCTION2,
    FUNC_CALLNATIVEFUNCTION4,
    FUNC_SETOBJECTRANGE,
#if !RETRO_REV00 && !RETRO_REV01
    FUNC_GETOBJECTVALUE,
    FUNC_SETOBJECTVALUE,
    FUNC_COPYOBJECT,
#endif
    FUNC_PRINT,
#define FOREVER_FUNC_ENUM(id, name, count) id,
    FOREVER_FUNCTIONS(FOREVER_FUNC_ENUM)
#undef FOREVER_FUNC_ENUM
    FUNC_MAX_CNT
};

// Mirror mode: FLIP_X/FLIP_Y bits for the whole camera and per draw layer (XORed with the camera)
extern int cameraDirection;
extern int drawLayerDirection[8];
extern int voiceVolume;

// inputSlot: the array index the script used (keyPress[1] -> 1); 1 when none was given
int GetForeverVariable(int varID, int arrayVal, int inputSlot);
void SetForeverVariable(int varID, int arrayVal, int inputSlot, int value);
// Returns true when the operands must NOT be written back (opcodeSize = 0 in the interpreter)
bool ProcessForeverFunction(int opcode, int *operands);

// Called by the renderer between draw layers / at the end of a frame (see Drawing.cpp)
void ApplyMirrorForLayer(int layer);
void FinishMirrorFrame();

#endif
